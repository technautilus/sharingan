/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "skin.h"
#include "fast_math.h"
#include "fast_memory.h"
#include "panel.h"
#include <cmath>

namespace eyes {

namespace {

constexpr int Half  = ScreenSize / 2;
constexpr int Sub   = Lids::Sub;
constexpr int Piece = LidLine::Piece;

// A place on the screen from its middle, in halves of a pixel: so the middle of each pixel is a whole number.
constexpr int doubled(int place)
{
    return 2 * place + 1 - ScreenSize;
}
// Which row or column it is, counted from the middle of the screen to both sides.
constexpr int from_middle(int place)
{
    return place < Half ? Half - 1 - place : place - Half;
}

// An edge is soft for half a pixel across it: so many steps along the column.
constexpr std::array<uint16_t, Sub + 1> SoftSteps = [] {
    std::array<uint16_t, Sub + 1> steps{};
    for (int across = 1; across <= Sub; ++across) steps[across] = uint16_t((Sub / 2 * Sub + across - 1) / across);
    steps[0] = steps[1];
    return steps;
}();
// The first row whose middle lies so many steps from the top or further down.
FAST_INLINE int row(int steps)
{
    static_assert(Sub == 1 << 6);
    return (steps + Sub / 2 - 1) >> 6;
}
// Whether what the eye and its line have of a pixel is said by the outer edge alone. It is where that lies outside the
// lid at both ends of the piece: half a pixel across it, where it is no longer soft, lies outside the same of the lid
// all the way between, however steep each of them is.
FAST_INLINE bool alone(const LidLine::Slant& edge)
{
    return edge.gap >= 0;
}

}  // namespace

void Skin::set(const Lids& lids, float white)
{
    const bool another = wear(lids);
    if (another || !_shaped) shape();
    const bool goes  = white < _white;
    const int wanted = !styles::has_skin(*_style) || goes ? 0 : int(Steps * std::clamp(white, 0.0f, 1.0f) + 0.5f);
    _white           = white;
    // The tones of two styles have the same numbers: between them there is the night, for a picture at least. Where the
    // last picture had no skin, that was it.
    const int next = another && _step > 0 ? 0 : _changed ? _step : wanted;
    _changed       = next != _step;
    _step          = next;
    if (_changed && _step > 0) mix();
    if (_step == 0 || (_lids == &lids && _made == lids.made() && !another)) return;
    _lids = &lids, _made = lids.made();
    look(lids);
}

void Skin::shape()
{
    _shaped = true;
    // The lengths of the style count in radii of the iris: of the eye's own, if it has a size of its own.
    const float radius = styles::iris_radius(*_style);
    const float rim = Radius, end = std::min(_style->skin_end * radius, rim);
    const float full = std::min(_style->skin_full * radius, end);
    _even            = full >= rim;
    const auto fill  = [](std::array<uint8_t, ScreenSize / 2>& columns, float radius) {
        for (int row = 0; row < Half; ++row) {
            const float down = row + 0.5f, room = radius * radius - down * down;
            columns[row] = uint8_t(room > 0.0f ? std::min(int(std::sqrt(room) + 0.5f), Half) : 0);
        }
    };
    fill(_full, full), fill(_end, end);
    int high = 0;
    while (high < Half && _end[high] > 0) ++high;
    _first = Half - high, _last = Half + high;
    // In halves of a pixel, as doubled() counts.
    _from           = int(4.0f * full * full);
    const float way = 4.0f * _style->skin_end * _style->skin_end * radius * radius - _from;
    _scale          = uint32_t(float(Fades << 20) / std::max(way, 1.0f * Fades));
}

void Skin::mix()
{
    // It falls off slowly at both ends, so that neither is seen as an edge. The tones go evenly over the square of the
    // distance, and the light over the distance itself.
    const float full = std::sqrt(float(_from)), last = std::sqrt(_from + float(Fades << 20) / _scale);
    const Rgb& skin = _style->skin;
    for (int i = 0; i <= Fades; ++i) {
        const float way   = std::sqrt(_from + float(i << 20) / _scale);
        const float part  = i == 0 ? 0.0f : (way - full) / std::max(last - full, 1.0f);
        const float light = i == Fades ? 0.0f : (1.0f - part * part * (3.0f - 2.0f * part)) * _step * (256.0f / Steps);
        const auto tone   = [&](int colour) { return uint32_t(colour * light); };
        for (int place = 0; place < 4; ++place)
            _tones[place][i] = pack(tone(skin.r), tone(skin.g), tone(skin.b), Thresholds[place]);
    }
}

// The rows of a column in which an edge of the eye or of its line runs, and those in which all is the eye or its line:
// it is all skin before `from` and from `to` on, and there is none from `eye_from` on and before `eye_to`.
struct Skin::Rows {
    int from, eye_from, eye_to, to;
    LidLine::Edges rim;
    Lids::Edges eye;
    Lids::Across across;  // Of the edges of the eye.
};

void Skin::look(const Lids& lids)
{
    for (int piece = 0; piece < int(_near.size()); ++piece) {
        // The edges go straight through a piece: what holds at both of its ends holds between them.
        const int x = piece * Piece;
        if (lids.is_round(x)) {
            // But at a round end each column is one by itself.
            Near& near = _near[piece] = {ScreenSize, 0, ScreenSize, 0};
            for (int column = x; column < std::min(x + Piece, ScreenSize); ++column) {
                const Rows its = rows(lids, column);
                near.from      = int16_t(std::min<int>(near.from, its.from)),
                near.to        = int16_t(std::max<int>(near.to, its.to));
                near.eye_from  = int16_t(std::max<int>(near.eye_from, its.eye_from));
                near.eye_to    = int16_t(std::min<int>(near.eye_to, its.eye_to));
            }
            continue;
        }
        const LidLine::Edges one = lids.rim(x), other = lids.rim(std::min(x + Piece, ScreenSize) - 1);
        Near& near = _near[piece] = {ScreenSize, ScreenSize, 0, ScreenSize};
        if (one.lower <= one.upper && other.lower <= other.upper) continue;
        const int up = SoftRows[std::min(one.up, other.up)], down = SoftRows[std::min(one.down, other.down)];
        near.from = int16_t((std::min(one.upper, other.upper) >> 6) - up);
        near.to   = int16_t((std::max(one.lower, other.lower) >> 6) + down + 1);
        if (one.lower <= one.upper || other.lower <= other.upper) continue;
        near.eye_from = int16_t((std::max(one.upper, other.upper) >> 6) + up + 1);
        near.eye_to   = int16_t((std::min(one.lower, other.lower) >> 6) - down);
    }
}

void Skin::over(const Halo& halo)
{
    if (!_even || _step == 0 || halo._first >= halo._last) return;
    for (int place = 0; place < 4; ++place)
        for (int i = 0; i < int(_over[place].size()); ++i) _over[place][i] = sum(halo._tones[place][i], _tones[place][0]);
}

int Skin::full(int top, int end) const
{
    return std::min(_full[from_middle(top)], _full[from_middle(end - 1)]);
}

FAST_CODE Skin::Rows Skin::rows(const Lids& lids, int x)
{
    Rows rows{ScreenSize, ScreenSize, ScreenSize, ScreenSize, lids.rim(x), lids.at(x), lids.across(x)};
    const LidLine::Edges& rim = rows.rim;
    if (rim.lower > rim.upper) {
        const int up = SoftSteps[rim.up], down = SoftSteps[rim.down];
        rows.from = row(rim.upper - up + 1), rows.eye_from = row(rim.upper + up);
        rows.eye_to = row(rim.lower - down + 1), rows.to = row(rim.lower + down);
    }
    if (styles::Lined && rows.eye.lower > rows.eye.upper) {
        // Where two lids nearly meet, the eye may reach as far as its line.
        const int from = row(rows.eye.upper - SoftSteps[rows.across.upper] + 1), to = row(rows.eye.lower + SoftSteps[rows.across.lower]);
        rows.to   = rim.lower > rim.upper ? std::max(rows.to, to) : to;
        rows.from = std::min(rows.from, from);
    }
    if (rows.eye_from >= rows.eye_to) rows.eye_from = rows.eye_to = rows.to;
    return rows;
}

// What a pixel at an edge gets of the skin.
FAST_INLINE void Skin::soft(const Rows& here, int x, int y, uint16_t* pixel) const
{
    const auto part = [](int off, int across) __attribute__((always_inline)) {
        return std::clamp(off * across / Sub + Sub / 2, 0, Sub);
    };
    // What the eye and its line have of the pixel, the skin has not.
    const int middle = y * Sub + Sub / 2;
    int taken        = 0;
    if (here.rim.lower > here.rim.upper)
        taken = part(middle - here.rim.upper, here.rim.up) + part(here.rim.lower - middle, here.rim.down) - Sub;
    if (here.eye.lower > here.eye.upper)
        taken = std::max(taken, std::min(part(middle - here.eye.upper, here.across.upper),
                                         part(here.eye.lower - middle, here.across.lower)));
    if (taken >= Sub) return;
    const uint16_t full = tone(x, y);
    *pixel              = sum(*pixel, taken > 0 ? dimmed(full, uint32_t(Sub - taken) >> 1) : full);
}
// The tone of a pixel of the patch.
FAST_INLINE uint16_t Skin::tone(int x, int y) const
{
    const auto& tones = _tones[2 * (y & 1) + (x & 1)];
    if (_even) return tones[0];
    const int square = doubled(x) * doubled(x) + doubled(y) * doubled(y);
    return tones[square <= _from ? 0 : std::min(int(uint32_t(square - _from) * _scale >> 20), Fades)];
}

// The pixels at the edges, in these rows of a column.
FAST_CODE void Skin::soften(const Rows& here, int x, int first, int last, uint16_t* column, int width) const
{
    for (int y = std::max(here.from, first), until = std::min(here.to, last); y < until; ++y) {
        if (y >= here.eye_from && y < here.eye_to) y = here.eye_to;
        if (y < until) soft(here, x, y, column + y * width);
    }
}

// One edge in columns of one piece, all of them in the full tone, with skin on its one side and the eye or its line on
// the other. How much of a pixel the skin has goes on evenly from row to row. `pixels` is where the first of these rows
// would have the column 0.
FAST_CODE void Skin::side(const LidLine::Slant& edge, bool below, int work, int x, int to, int top, int end, int width,
                          uint16_t* pixels) const
{
    const int across = below ? edge.across : -edge.across, soft = SoftSteps[edge.across];
    int way = edge.rise * (2 * (x % Piece) + 1);
    for (; x < to; ++x, way += 2 * edge.rise) {
        const int middle = edge.start + way / (2 * Piece);
        const int from = std::clamp(row(middle - soft + 1), top, end), until = std::clamp(row(middle + soft), top, end);
        const uint16_t tones[2] = {_tones[x & 1][0], _tones[2 + (x & 1)][0]};
        if (work & Beside) {
            const int first = below ? until : top, last = below ? end : from;
            const uint16_t one = tones[first & 1], other = tones[~first & 1];
            uint16_t* pixel = pixels + (first - top) * width + x;
            for (int two = (last - first) >> 1; two > 0; --two, pixel += 2 * width) pixel[0] = one, pixel[width] = other;
            if (last > first && ((last - first) & 1)) *pixel = one;
        }
        if (!(work & Soft)) continue;
        uint16_t* pixel = pixels + (from - top) * width + x;
        int outside     = (from * Sub + Sub / 2 - middle) * across;
        for (int y = from; y < until; ++y, pixel += width, outside += Sub * across) {
            const int part = std::clamp(outside / Sub + Sub / 2, 0, Sub) >> 1;
            if (part > 0) *pixel = sum(*pixel, dimmed(tones[y & 1], part));
        }
    }
}

// The edges of the eye in columns of one piece, if it can be done edge by edge: where they lie clear of each other,
// each of them clear of the lid behind it, and all in the full tone.
FAST_CODE bool Skin::cut(const Lids& lids, int work, int x, int to, int top, int end, int width, uint16_t* pixels) const
{
    const Near& near = _near[x / Piece];
    const int full   = std::min(_full[from_middle(x)], _full[from_middle(to - 1)]);
    if (near.eye_from >= near.eye_to || top < Half - full || end > Half + full) return false;
    const bool above = top < near.eye_from, below = end > near.eye_to;
    LidLine::Slant upper, lower;
    if (above && !alone(upper = lids.slant(x, false))) return false;
    if (below && !alone(lower = lids.slant(x, true))) return false;
    // Where both edges lie in these rows, the skin of each ends before the other one.
    if (above) side(upper, false, work, x, to, top, std::min<int>(end, near.eye_from), width, pixels);
    if (below) {
        const int first = std::max<int>(top, near.eye_to);
        side(lower, true, work, x, to, first, end, width, pixels + (first - top) * width);
    }
    return true;
}

// Skin and nothing else in these columns of a row.
FAST_CODE void Skin::plain(uint16_t* line, int y, int from, int to) const
{
    const int row   = from_middle(y);
    const int first = std::max(from, Half - _end[row]), last = std::min(to, Half + _end[row]);
    if (first >= last) return;
    const int even_from = std::clamp(Half - _full[row], first, last), even_to = std::clamp(Half + _full[row], even_from, last);
    const uint16_t* const tones[2] = {_tones[2 * (y & 1)].data(), _tones[2 * (y & 1) + 1].data()};
    const auto fade = [&](int x, int to) __attribute__((always_inline)) {
        const int from       = _from;
        const uint32_t scale = _scale;
        int across = doubled(x), square = across * across + doubled(y) * doubled(y);
        for (; x < to; ++x) {
            line[x] = tones[x & 1][square <= from ? 0 : std::min(int(uint32_t(square - from) * scale >> 20), Fades)];
            square += 4 * across + 4, across += 2;
        }
    };
    if (first < even_from) fade(first, even_from);
    int x = even_from;
    if (x < even_to && (reinterpret_cast<uintptr_t>(line + x) & 2)) line[x] = tones[x & 1][0], ++x;
    // Two pixels at a time, with the compiler's own copy: std::memcpy is a call of a function on the watch.
    const uint32_t both = tones[x & 1][0] | uint32_t(tones[~x & 1][0]) << 16;
    for (; x + 2 <= even_to; x += 2) __builtin_memcpy(__builtin_assume_aligned(line + x, 4), &both, sizeof(both));
    if (x < even_to) line[x] = tones[x & 1][0];
    if (even_to < last) fade(even_to, last);
}

FAST_CODE void Skin::lay(const Lids& lids, bool halo, int top, int rows, int left, int width, uint16_t* pixels) const
{
    const int end = top + rows;
    int wide      = 0;
    for (int y = top; y < end; ++y) wide = std::max<int>(wide, _end[from_middle(y)]);
    const int from = std::max(left, Half - wide), to = std::min(left + width, Half + wide);
    // The columns from the first one of a run in which there is nothing but skin.
    const auto run = [&](int begun, int x) __attribute__((always_inline)) {
        uint16_t* line = pixels - left;
        for (int y = top; y < end; ++y, line += width) plain(line, y, begun, x);
    };
    int begun = -1;
    for (int x = from; x < to;) {
        const int next  = std::min((x / Piece + 1) * Piece, to);
        const Near near = _near[x / Piece];
        if (end <= near.from || top >= near.to) {
            if (begun < 0) begun = x;
            x = next;
            continue;
        }
        if (begun >= 0) run(begun, x), begun = -1;
        if (top >= near.eye_from && end <= near.eye_to) {
            x = next;
            continue;
        }
        // An edge is near: column by column, and only the few rows that it runs through pixel by pixel.
        if (cut(lids, halo ? Beside : Beside | Soft, x, next, top, end, width, pixels - left)) {
            x = next;
            continue;
        }
        for (; x < next; ++x) {
            const Rows here = Skin::rows(lids, x);
            const int high = _end[from_middle(x)], first = std::max(top, Half - high), last = std::min(end, Half + high);
            uint16_t* const column = pixels + (x - left) - top * width;
            for (int y = first; y < last; ++y) {
                if (y >= here.from && y < here.to) y = here.to;
                if (y < last) column[y * width] = tone(x, y);
            }
            if (!halo && here.from < last && here.to > first) soften(here, x, first, last, column, width);
        }
    }
    if (begun >= 0) run(begun, to);
}

FAST_CODE void Skin::glow(const Lids& lids, const Halo& halo, int top, int rows, int left, int width,
                          uint16_t* pixels) const
{
    const Halo::Band& band = halo._bands[top / Halo::BandRows];
    const int end          = top + rows;
    for (int below = 0; below < 2; ++below) {
        for (const Halo::Band::Run& run : below ? band.below : band.above) {
            const int to = std::min<int>(run.to, left + width);
            for (int x = std::max<int>(run.from, left), next; x < to; x = next) {
                next             = std::min((x / Piece + 1) * Piece, to);
                const Near& near = _near[x / Piece];
                // Mostly there is one edge to ask in a piece, or none.
                LidLine::Slant edge;
                const bool edges = end > near.from && top < near.to;
                const bool one   = edges && near.eye_from < near.eye_to && alone(edge = lids.slant(x, below));
                const int soft   = one ? SoftSteps[edge.across] : 0;
                for (; x < next; ++x) {
                    const Halo::Side& side = below ? halo._columns[x].below : halo._columns[x].above;
                    int y                  = std::max<int>(side.from, top);
                    const int until        = std::min<int>(side.from + side.rows, end);
                    if (y >= until) continue;
                    // On the skin alone, as most of it is, but for the rows from the one and before the other.
                    int eye_from = until, eye_to = until;
                    if (one) {
                        const int middle = edge.start + edge.rise * (2 * (x % Piece) + 1) / (2 * Piece);
                        if (below)
                            eye_from = y, eye_to = std::clamp(row(middle + soft), y, until);
                        else
                            eye_from = std::clamp(row(middle - soft + 1), y, until);
                    } else if (edges) {
                        const Rows here = Skin::rows(lids, x);
                        eye_from = std::clamp(here.from, y, until), eye_to = std::clamp(here.to, eye_from, until);
                    }
                    const int step  = side.step;
                    int light       = side.tone + (y - side.from) * step;
                    uint16_t* pixel = pixels + (y - top) * width + (x - left);
                    const auto skin = [&](int to) __attribute__((always_inline)) {
                        const auto& tones    = _even ? _over : halo._tones;
                        const uint16_t *tone = &tones[2 * (y & 1) + (x & 1)][Halo::Before],
                                       *next = &tones[2 * (~y & 1) + (x & 1)][Halo::Before];
                        if (_even) {
                            for (; y < to; ++y, pixel += width, light += step) *pixel = tone[light >> 8], std::swap(tone, next);
                        } else {
                            for (; y < to; ++y, pixel += width, light += step)
                                *pixel = sum(*pixel, tone[light >> 8]), std::swap(tone, next);
                        }
                    };
                    const int soft_from = below ? side.from : side.from + side.rows - side.soft;
                    for (int to = eye_from;; to = until) {
                        skin(to);
                        if (y >= until) break;
                        for (; y < eye_to; ++y, pixel += width, light += step) {
                            const uint16_t tone = halo._tones[2 * (y & 1) + (x & 1)][Halo::Before + (light >> 8)];
                            *pixel = y >= soft_from && y < soft_from + side.soft ? lighter(*pixel, tone) : tone;
                        }
                    }
                }
            }
        }
    }
}

FAST_CODE void Skin::soften(const Lids& lids, int top, int rows, int left, int width, uint16_t* pixels) const
{
    const int end = top + rows;
    for (int x = left; x < left + width;) {
        const int next  = std::min((x / Piece + 1) * Piece, left + width);
        const Near near = _near[x / Piece];
        if (end <= near.from || top >= near.to || (top >= near.eye_from && end <= near.eye_to)) {
            x = next;
            continue;
        }
        if (cut(lids, Soft, x, next, top, end, width, pixels - left)) {
            x = next;
            continue;
        }
        for (; x < next; ++x) {
            const int high = _end[from_middle(x)], first = std::max(top, Half - high), last = std::min(end, Half + high);
            soften(Skin::rows(lids, x), x, first, last, pixels + (x - left) - top * width, width);
        }
    }
}

}  // namespace eyes
