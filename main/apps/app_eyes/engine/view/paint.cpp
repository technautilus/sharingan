/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "paint.h"
#include "fast_math.h"
#include "round_pen.h"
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

// A pixel of which so much is painted, of Sub.
inline uint16_t Paint::partly(uint16_t pixel, const Tint& tint, int has)
{
    const auto some = [has](int part) { return 256 - ((256 - part) * has >> 6); };
    return painted(pixel, some(tint.red), some(tint.green), some(tint.blue));
}

// The skin in its full tone becomes the paint, to the bit.
Paint::Tint Paint::tint(const Rgb& paint, const Rgb& skin)
{
    const auto part = [](int paint, int skin) {
        return skin > 0 ? std::min((256 * paint + skin - 1) / skin, 256) : 256;
    };
    return {part(paint.r >> 3, skin.r >> 3), part(paint.g >> 2, skin.g >> 2), part(paint.b >> 3, skin.b >> 3)};
}

void Paint::set(const Lids& lids, const Skin& skin)
{
    const bool another = wear(lids);
    _shown             = skin.step() > 0 && (styles::has_shade(*_style) || styles::has_fold(*_style));
    if (another) _shaped = false;  // Lids without a line may stand where those of the last style stood.
    if (!_shown) return;
    _shaded = tint(_style->lid_shade, _style->skin), _folded = tint(_style->lid_line, _style->skin);
    for (int place = 0; place < 4; ++place)
        _tones[place] = painted(skin.full(place), _shaded.red, _shaded.green, _shaded.blue);
    if (_shaped && _lids == &lids && _made == lids.made()) return;
    _shaped = true, _lids = &lids, _made = lids.made(), ++_turn;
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
    _shade = {}, _shade_rows = {};
    if (!styles::has_shade(*_style)) return;
    const Style& s     = *_style;
    const float radius = Radius * pattern_size() * (1.0f + lids.larger()), unit = radius * Sub;
    const float inner = Radius + s.shape.inner_x * radius, outer = Radius + s.shape.outer_x * radius;
    const float length = 1.0f / (outer - inner);
    const auto put     = [&](int place, float top, float bottom) { _shade[place] = {steps(top), steps(bottom), 0, 0}; };
    if constexpr (styles::Rounded) {
        // Around an opening without corners the shade goes round the ends too, as the line does: along the edge of
        // that, and beyond the corners as far as the style says, or as far as the line.
        if (styles::is_round(s)) {
            const auto& ends               = lids.ends();
            const float in                 = std::max(s.shade_in * radius - (inner - ends[0].x), 0.0f),
                        out                = std::max(s.shade_out * radius - (ends[1].x - outer), 0.0f);
            const RoundPen::Width width[2] = {
                {s.upper_shade_in * radius, s.upper_shade * radius, s.upper_shade_out * radius, {in, out}},
                {s.lower_shade_in * radius, s.lower_shade * radius, s.lower_shade_out * radius, {in, out}}};
            for (int i = 0; i < Places; ++i) {
                const float row = ends[2.0f * i * Piece > ends[0].x + ends[1].x].y * Sub;
                put(i, row, row);
            }
            RoundPen::go(
                ends, width, [&](int x) { return lids.rim(x); },
                [&](bool below, int x, float y) {
                    if (x < 0 || x % Piece != 0 || x / Piece >= Places) return;
                    Place& its = _shade[x / Piece];
                    if (below)
                        its.bottom = std::max(its.bottom, steps(y * Sub));
                    else
                        its.top = std::min(its.top, steps(y * Sub));
                });
            find(_shade, _shade_rows);
            return;
        }
    }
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
    find(_shade, _shade_rows);
}

void Paint::fold(const Lids& lids)
{
    _fold = {}, _fold_rows = {};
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
    find(_fold, _fold_rows);
}

// How steep each piece is, and the columns of every piece of rows.
void Paint::find(Stroke& stroke, Reach& reach)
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
        const int high = soft(here.up), low = soft(here.down);
        const int from = std::max(row(std::min(here.top, next.top) - high), 0),
                  to   = std::min(row(std::max(here.bottom, next.bottom) + low) + 1, ScreenSize);
        // The edges go straight through a piece: what holds at both of its ends holds between them.
        reach[i] = {int16_t(from),
                    int16_t(row(std::max(here.top, next.top) + high)),
                    int16_t(row(std::min(here.bottom, next.bottom) - low + 1)),
                    int16_t(to),
                    int16_t(high),
                    int16_t(low)};
        for (int band = from / BandRows; from < to && band <= (to - 1) / BandRows; ++band) {
            Run& run = _runs[band];
            run.from = std::min(run.from, int16_t(i * Piece));
            run.to   = std::max(run.to, int16_t(std::min((i + 1) * Piece, ScreenSize)));
        }
    }
}

// Rows in which an edge of the stroke or of the line runs, column by column, in one piece.
void Paint::edge(const Place* places, const Rows& rows, const Tint& tint, const Lids* around, int from, int to, int top,
                 int end, int width, uint16_t* pixels)
{
    const Place &here = places[0], &beyond = places[1];
    const int up = here.up, down = here.down, high = rows.high, low = rows.low;
    for (int x = from; x < to; ++x) {
        const int part  = 2 * (x % Piece) + 1;
        const int above = here.top + (beyond.top - here.top) * part / (2 * Piece),
                  below = here.bottom + (beyond.bottom - here.bottom) * part / (2 * Piece);
        int y           = std::max(row(above - high + 1), top);
        const int until = std::min(row(below + low), end);
        if (y >= until) continue;
        // All of a pixel is painted from the one row on and before the other.
        const int full_from = row(above + high), full_to = row(below - low + 1);
        // A pixel at the edge of the line is painted as a whole: its line is dark, and what it has of the skin has to
        // be as dark as the skin beside it.
        int eye_from = until, eye_to = until;
        if (around) {
            const LidLine::Edges rim = around->rim(x);
            if (rim.lower > rim.upper && rim.up > 0 && rim.down > 0)
                eye_from = row(rim.upper + soft(rim.up)), eye_to = row(rim.lower - soft(rim.down) + 1);
            if (eye_from >= eye_to) eye_from = eye_to = until;
        }
        uint16_t* pixel = pixels + (y - top) * width + x;
        for (; y < until; ++y, pixel += width) {
            if (y >= eye_from && y < eye_to) {
                pixel += (eye_to - y) * width, y = eye_to;
                if (y >= until) break;
            }
            if (y >= full_from && y < full_to) {
                *pixel = painted(*pixel, tint.red, tint.green, tint.blue);
                continue;
            }
            const int middle = y * Sub + Sub / 2;
            const int has    = inside((middle - above) * up) + inside((below - middle) * down) - Sub;
            if (has <= 0) continue;
            *pixel = partly(*pixel, tint, has);
        }
    }
}

// One edge of the stroke or of the line in one piece, where no other edge is near: it goes straight, and on one side of
// it there is nothing but skin, all of it painted. A pixel at an edge of the stroke gets the part that it has of it,
// and one at the line is painted as a whole.
void Paint::side(const Side& edge, const Tint& tint, const Even& even, int from, int to, int top, int end, int width,
                 uint16_t* pixels)
{
    const bool toned = from >= even.from && to <= even.to;
    const int across = edge.below ? edge.across : -edge.across;
    int way          = edge.rise * (2 * (from % Piece) + 1);
    for (int x = from; x < to; ++x, way += 2 * edge.rise) {
        const int middle = edge.start + way / (2 * Piece);
        const int begins = std::clamp(row(middle - edge.soft + 1), top, end),
                  ends   = std::clamp(row(middle + edge.soft), top, end);
        int y            = edge.below ? ends : top;
        const int until  = edge.below ? end : begins;
        uint16_t* pixel  = pixels + (y - top) * width + x;
        if (toned) {
            for (; y < until; ++y, pixel += width) *pixel = even.tones[2 * (y & 1) + (x & 1)];
        } else {
            for (; y < until; ++y, pixel += width) *pixel = painted(*pixel, tint.red, tint.green, tint.blue);
        }
        pixel = pixels + (begins - top) * width + x;
        if (edge.whole) {
            for (y = begins; y < ends; ++y, pixel += width) *pixel = painted(*pixel, tint.red, tint.green, tint.blue);
            continue;
        }
        int inner = (begins * Sub + Sub / 2 - middle) * across;
        for (y = begins; y < ends; ++y, pixel += width, inner += Sub * across)
            *pixel = partly(*pixel, tint, inside(inner));
    }
}

// Rows in which all of these columns are painted, and nothing but skin. In its full tone it becomes two colours in
// turns.
void Paint::area(const Tint& tint, const Even& even, int from, int to, int top, int end, int width, uint16_t* pixels)
{
    const int even_from = std::clamp(even.from, from, to), even_to = std::clamp(even.to, even_from, to);
    for (int y = top; y < end; ++y, pixels += width) {
        const auto each = [&](int x, int to) {
            for (; x < to; ++x) pixels[x] = painted(pixels[x], tint.red, tint.green, tint.blue);
        };
        each(from, even_from), each(even_to, to);
        const uint16_t* const tones = even.tones + 2 * (y & 1);
        int x                       = even_from;
        if (x < even_to && (reinterpret_cast<uintptr_t>(pixels + x) & 2)) pixels[x] = tones[x & 1], ++x;
        const uint32_t both = tones[x & 1] | uint32_t(tones[~x & 1]) << 16;
        for (; x + 2 <= even_to; x += 2) __builtin_memcpy(__builtin_assume_aligned(pixels + x, 4), &both, sizeof(both));
        if (x < even_to) pixels[x] = tones[x & 1];
    }
}

// `pixels` is where the first of these rows would have the column 0.
void Paint::lay(const Stroke& stroke, const Reach& reach, const Tint& tint, const Lids* around, const Skin& skin,
                const Even& even, int from, int to, int top, int end, int width, uint16_t* pixels)
{
    // The first column of a run of pieces that are painted from the first of these rows to the last one.
    int begun = -1;
    for (int next; from < to; from = next) {
        const int piece        = from / Piece;
        const Rows& rows       = reach[piece];
        const Skin::Near& near = skin.near(piece);
        next                   = std::min((piece + 1) * Piece, to);
        if (rows.full_from <= top && end <= rows.full_to && (!around || end <= near.from || top >= near.to)) {
            if (begun < 0) begun = from;
            continue;
        }
        if (begun >= 0) area(tint, even, begun, from, top, end, width, pixels), begun = -1;
        const int first = std::max<int>(rows.from, top), last = std::min<int>(rows.to, end);
        const bool eye = around && near.eye_from < near.eye_to;
        if (first >= last || (eye && first >= near.eye_from && last <= near.eye_to)) continue;
        const auto part = [&](int y, int until, auto&& paint) {
            y = std::max(y, first), until = std::min(until, last);
            if (y < until) paint(y, until, pixels + (y - top) * width);
        };
        // By its place: a copy of it would be a call of memcpy on the watch.
        const auto at = [&](const Side* edge) {
            return [&, edge](int y, int until, uint16_t* pixels) {
                side(*edge, tint, even, from, next, y, until, width, pixels);
            };
        };
        const auto filled = [&](int y, int until, uint16_t* pixels) {
            area(tint, even, from, next, y, until, width, pixels);
        };
        const auto columns = [&](int y, int until, uint16_t* pixels) {
            edge(&stroke[piece], rows, tint, around, from, next, y, until, width, pixels);
        };
        const Place &here = stroke[piece], &beyond = stroke[piece + 1];
        const Side upper = {here.top, beyond.top - here.top, here.up, rows.high, true, false},
                   lower = {here.bottom, beyond.bottom - here.bottom, here.down, rows.low, false, false};
        if (!around) {
            // The stroke alone. Where it is narrow, both of its edges run in the same rows.
            if (rows.full_from > rows.full_to) {
                part(first, last, columns);
                continue;
            }
            part(first, rows.full_from, at(&upper)), part(rows.full_from, rows.full_to, filled);
            part(rows.full_to, last, at(&lower));
            continue;
        }
        // From the top: its upper edge, the skin, the line of the upper lid, the eye, that of the lower one, the skin,
        // and its lower edge.
        if (eye && rows.full_from <= near.from && near.to <= rows.full_to) {
            const auto line = [&](bool below) {
                return [&, below](int y, int until, uint16_t* pixels) {
                    const LidLine::Slant edge = around->slant(from, below);
                    // Without a line there, or where it runs into a point, the columns are asked.
                    if (edge.gap <= 0 || edge.across <= 0) return columns(y, until, pixels);
                    side({edge.start, edge.rise, edge.across, soft(edge.across), below, true}, tint, even, from, next,
                         y, until, width, pixels);
                };
            };
            if (first < near.eye_from) {
                part(first, rows.full_from, at(&upper)), part(rows.full_from, near.from, filled);
                part(near.from, near.eye_from, line(false));
            }
            if (last > near.eye_to) {
                part(near.eye_to, near.to, line(true)), part(near.to, rows.full_to, filled);
                part(rows.full_to, last, at(&lower));
            }
            continue;
        }
        part(first, eye ? near.eye_from : last, columns);
        if (eye) part(near.eye_to, last, columns);
    }
    if (begun >= 0) area(tint, even, begun, to, top, end, width, pixels);
}

void Paint::draw(const Lids& lids, const Skin& skin, bool halo, int top, int rows, int left, int width,
                 uint16_t* pixels) const
{
    if (!_shown) return;
    const Run& run = _runs[top / BandRows];
    const int from = std::max<int>(run.from, left), to = std::min<int>(run.to, left + width);
    if (from >= to) return;
    // Where the skin has nothing but its full tone in all of these rows, and no halo lies on it.
    const int full  = halo ? 0 : skin.full(top, top + rows);
    const Even even = {ScreenSize / 2 - full, ScreenSize / 2 + full, _tones.data()};
    lay(_shade, _shade_rows, _shaded, &lids, skin, even, from, to, top, top + rows, width, pixels - left);
    // It may lie on the shade.
    lay(_fold, _fold_rows, _folded, nullptr, skin, {0, 0, _tones.data()}, from, to, top, top + rows, width,
        pixels - left);
}

}  // namespace eyes
