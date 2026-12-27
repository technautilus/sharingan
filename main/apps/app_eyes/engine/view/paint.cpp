/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "paint.h"
#include "fast_math.h"
#include <cmath>

namespace eyes {

namespace {

constexpr int Sub = Lids::Sub;

// The first row whose middle lies so many steps from the top or further down.
inline int row(int steps)
{
    static_assert(Sub == 1 << 6);
    return (steps + Sub / 2 - 1) >> 6;
}
// Half a pixel across an edge, in steps along the column: there it is no longer soft.
inline int soft(int across)
{
    return (Sub / 2 * Sub + across - 1) / across;
}
// How much of a pixel lies inside an edge that is so far from its middle: steps, times how much of each is one across.
inline int inside(int steps)
{
    return std::clamp(steps / Sub + Sub / 2, 0, Sub);
}

// What the line along the lids says of a place, from a first column of a piece. Beyond its points these are the lids.
struct Rim {
    float upper, lower;
    bool open() const
    {
        return lower > upper;
    }
    float middle() const
    {
        return 0.5f * (upper + lower);
    }
};
Rim rim(const Lids& lids, int place)
{
    constexpr int Last         = (ScreenSize - 1) / LidLine::Piece;
    const int column           = std::min(place, Last) * LidLine::Piece;
    const LidLine::Slant upper = lids.slant(column, false), lower = lids.slant(column, true);
    const bool end = place > Last;
    return {float(upper.start + (end ? upper.rise : 0)), float(lower.start + (end ? lower.rise : 0))};
}

// The width at a part of the way from the inner corner to the outer one, as that of the line.
float width(float in, float middle, float out, float part)
{
    const float side = 2.0f * part - 1.0f;
    return middle + ((side < 0.0f ? in : out) - middle) * side * side;
}

int16_t steps(float at)
{
    constexpr float Least = -8.0f * Sub, Most = (ScreenSize + 8.0f) * Sub;
    return int16_t(std::clamp(at, Least, Most));
}

// A pixel in the byte order of the panel with such parts of its colours, each of 256.
inline uint16_t painted(uint16_t pixel, int red, int green, int blue)
{
    const int c = __builtin_bswap16(pixel);
    return __builtin_bswap16(
        uint16_t(((c >> 11) * red >> 8) << 11 | ((c >> 5 & 63) * green >> 8) << 5 | ((c & 31) * blue >> 8)));
}

}  // namespace

// The skin in its full tone becomes the paint, to the bit.
Paint::Tint Paint::tint(const Rgb& paint, const Rgb& skin)
{
    const auto part = [](int paint, int skin) {
        return skin > 0 ? std::min((256 * paint + skin - 1) / skin, 256) : 256;
    };
    return {part(paint.r >> 3, skin.r >> 3), part(paint.g >> 2, skin.g >> 2), part(paint.b >> 3, skin.b >> 3)};
}

void Paint::set(const Lids& lids, int tone)
{
    const bool another = wear(lids);
    _shown             = tone > 0 && (styles::has_shade(*_style) || styles::has_fold(*_style));
    if (another) _shaped = false;  // Lids without a line may stand where those of the last style stood.
    if (!_shown || (_shaped && _lids == &lids && _made == lids.made())) return;
    _shaped = true, _lids = &lids, _made = lids.made();
    _shaded = tint(_style->lid_shade, _style->skin), _folded = tint(_style->lid_line, _style->skin);
    _runs.fill({int16_t(ScreenSize), 0});
    shade(lids), fold(lids);
}

bool Paint::in(int top, int rows) const
{
    if (!_shown) return false;
    for (int band = top / BandRows; band <= (top + rows - 1) / BandRows; ++band)
        if (_runs[band].from < _runs[band].to) return true;
    return false;
}

void Paint::shade(const Lids& lids)
{
    _shade = {};
    if (!styles::has_shade(*_style)) return;
    const Style& s     = *_style;
    const float radius = Radius * pattern_size() * (1.0f + lids.larger()), unit = radius * Sub;
    const float inner = Radius + s.shape.inner_x * radius, outer = Radius + s.shape.outer_x * radius;
    const float length = 1.0f / (outer - inner);
    const auto put     = [&](int place, float top, float bottom) { _shade[place] = {steps(top), steps(bottom), 0, 0}; };
    for (int i = 0; i < Places; ++i) {
        const float x = float(i * Piece);
        if (x < inner || x > outer) continue;
        const float part = (x - inner) * length;
        const Rim at     = rim(lids, i);
        // Where the lids have met and have no line, the shade lies around the middle of both.
        const float upper = at.open() ? at.upper : at.middle(), lower = at.open() ? at.lower : upper;
        put(i, upper - width(s.upper_shade_in, s.upper_shade, s.upper_shade_out, part) * unit,
            lower + width(s.lower_shade_in, s.lower_shade, s.lower_shade_out, part) * unit);
    }
    // Beyond a corner both edges go on from where they are, first as they run there, and close to a round end.
    const auto beyond = [&](int from, int way, float corner, float reach) {
        const Place last = _shade[from], before = _shade[from - 2 * way];
        const float far    = std::fabs(float(from * Piece) - corner) + std::max(reach * radius, 1.0f);
        const float middle = 0.5f * (last.top + last.bottom), half = middle - last.top;
        // In steps for each column. An edge that is steeper than half a row for a column is that of a round corner.
        const auto run = [](int from, int to) {
            return std::clamp((to - from) * (0.5f / Piece), -0.5f * Sub, 0.5f * Sub);
        };
        const float up = run(before.top, last.top), down = run(before.bottom, last.bottom);
        for (int i = from + way; i >= 0 && i < Places; i += way) {
            const float beside = std::fabs(float((i - from) * Piece)), part = beside / far;
            if (reach <= 0.0f || part >= 1.0f) {
                put(i, middle, middle);  // Here it ends: else its edges would go on to the top of the screen.
                break;
            }
            const float high = half * quick_root(1.0f - part * part), on = beside * (1.0f - part) * (1.0f - part);
            const float top = middle - high + up * on;
            put(i, top, std::max(top, middle + high + down * on));
        }
    };
    const int first = std::max(int(std::ceil(inner / Piece)), 0), last = std::min(int(outer / Piece), Places - 1);
    if (last - first >= 2) beyond(first, -1, inner, s.shade_in), beyond(last, 1, outer, s.shade_out);
    find(_shade);
}

void Paint::fold(const Lids& lids)
{
    _fold = {};
    if (!styles::has_fold(*_style)) return;
    const Style& s     = *_style;
    const float radius = Radius * pattern_size() * (1.0f + lids.larger()), unit = radius * Sub;
    const float from = Radius + (s.shape.inner_x + s.fold_in) * radius,
                to   = Radius + (s.shape.outer_x - s.fold_out) * radius;
    if (from >= to) return;
    const float length = 2.0f / (to - from);
    for (int i = 0; i < Places; ++i) {
        const Rim at       = rim(lids, i);
        const float middle = (at.open() ? at.upper : at.middle()) - s.fold_away * unit;
        // It has its width for most of its way, and thins out at both ends.
        const float side = (i * Piece - from) * length - 1.0f, square = side * side;
        const float half = square < 1.0f ? 0.5f * s.fold * unit * (1.0f - square * square) : 0.0f;
        _fold[i]         = {steps(middle - half), steps(middle + half), 0, 0};
    }
    find(_fold);
}

// How steep each piece is, and the columns of every piece of rows.
void Paint::find(Stroke& stroke)
{
    const auto across = [](int rise) {
        const float slope = rise * (1.0f / (Piece * Sub));
        return uint8_t(std::max(int(Sub * inverse_root(1.0f + slope * slope)), 1));
    };
    for (int i = 0; i + 1 < Places; ++i) {
        Place& here       = stroke[i];
        const Place& next = stroke[i + 1];
        here.up = across(next.top - here.top), here.down = across(next.bottom - here.bottom);
        if (here.top >= here.bottom && next.top >= next.bottom) continue;
        const int from = std::max(row(std::min(here.top, next.top) - soft(here.up)), 0),
                  to   = std::min(row(std::max(here.bottom, next.bottom) + soft(here.down)) + 1, ScreenSize);
        for (int band = from / BandRows; from < to && band <= (to - 1) / BandRows; ++band) {
            Run& run = _runs[band];
            run.from = std::min(run.from, int16_t(i * Piece));
            run.to   = std::max(run.to, int16_t(std::min((i + 1) * Piece, ScreenSize)));
        }
    }
}

// In the columns from the one and before the other. What the eye and its line have of the rows between the edges is
// left alone, if these lids are given. `pixels` is where the first of these rows would have the column 0.
void Paint::lay(const Stroke& stroke, const Tint& tint, const Lids* around, int from, int to, int top, int end,
                int width, uint16_t* pixels)
{
    // Most pixels of a skin are alike.
    uint16_t last = 0, last_painted = 0;
    const auto full = [&](uint16_t pixel) {
        if (pixel != last) last = pixel, last_painted = painted(pixel, tint.red, tint.green, tint.blue);
        return last_painted;
    };
    for (int next; from < to; from = next) {
        const Place &here = stroke[from / Piece], &beyond = stroke[from / Piece + 1];
        next = std::min((from / Piece + 1) * Piece, to);
        if (here.top >= here.bottom && beyond.top >= beyond.bottom) continue;
        const int up = here.up, down = here.down, high = soft(up), low = soft(down);
        if (row(std::max(here.bottom, beyond.bottom) + low) <= top || row(std::min(here.top, beyond.top) - high) >= end)
            continue;
        for (int x = from; x < next; ++x) {
            const int part  = 2 * (x % Piece) + 1;
            const int above = here.top + (beyond.top - here.top) * part / (2 * Piece),
                      below = here.bottom + (beyond.bottom - here.bottom) * part / (2 * Piece);
            int y           = std::max(row(above - high + 1), top);
            const int until = std::min(row(below + low), end);
            if (y >= until) continue;
            // All of a pixel is painted from the one row on and before the other.
            const int full_from = row(above + high), full_to = row(below - low + 1);
            // A pixel at the edge of the line is painted as a whole: its line is dark, and what it has of the skin has
            // to be as dark as the skin beside it.
            int eye_from = until, eye_to = until;
            if (around) {
                const LidLine::Edges rim = around->rim(x);
                if (rim.lower > rim.upper && rim.up > 0 && rim.down > 0)
                    eye_from = row(rim.upper + soft(rim.up)), eye_to = row(rim.lower - soft(rim.down) + 1);
                if (eye_from >= eye_to) eye_from = eye_to = until;
            }
            for (; y < until; ++y) {
                if (y >= eye_from && y < eye_to) {
                    y = eye_to;
                    if (y >= until) break;
                }
                uint16_t& pixel = pixels[(y - top) * width + x];
                if (y >= full_from && y < full_to) {
                    pixel = full(pixel);
                    continue;
                }
                const int middle = y * Sub + Sub / 2;
                const int has    = inside((middle - above) * up) + inside((below - middle) * down) - Sub;
                if (has <= 0) continue;
                const auto some = [has](int part) { return 256 - ((256 - part) * has >> 6); };
                pixel           = painted(pixel, some(tint.red), some(tint.green), some(tint.blue));
            }
        }
    }
}

void Paint::draw(const Lids& lids, int top, int rows, int left, int width, uint16_t* pixels) const
{
    if (!_shown) return;
    const Run& run = _runs[top / BandRows];
    const int from = std::max<int>(run.from, left), to = std::min<int>(run.to, left + width);
    if (from >= to) return;
    lay(_shade, _shaded, &lids, from, to, top, top + rows, width, pixels - left);
    lay(_fold, _folded, nullptr, from, to, top, top + rows, width, pixels - left);
}

}  // namespace eyes
