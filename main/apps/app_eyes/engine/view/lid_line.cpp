/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "lid_line.h"
#include "fast_math.h"
#include "fast_memory.h"
#include "lids.h"
#include "round_pen.h"
#include <cmath>

namespace eyes {

namespace {

constexpr int Sub      = Lids::Sub;
constexpr float Middle = ScreenSize / 2 * Sub;

// The radius of the iris of the pack in pixels, and in steps.
float iris_radius()
{
    return Radius * pattern_size();
}
float unit()
{
    return iris_radius() * Sub;
}

// Across a lid that is steep the line is as wide as elsewhere, and so it takes more rows of a column: but not without
// an end, where a round eye meets its corner upright.
constexpr float MostSteep = 8.0f;
float along(float slope)
{
    return std::min(quick_root(1.0f + slope * slope), MostSteep);
}

// Half of the rows of the round screen in a column, and in the one as far from the other side.
constexpr std::array<uint8_t, ScreenSize / 2> High = [] {
    std::array<uint8_t, ScreenSize / 2> rows{};
    int high = 0;
    for (int x = 0; x < ScreenSize / 2; ++x) {
        const int beside = 2 * x + 1 - ScreenSize;
        while (4 * (high + 1) * (high + 1) <= ScreenSize * ScreenSize - beside * beside) ++high;
        rows[x] = uint8_t(high);
    }
    return rows;
}();
FAST_INLINE int high(int x)
{
    return High[x < ScreenSize / 2 ? x : ScreenSize - 1 - x];
}

// How much of a pixel lies inside an edge that is so many steps from its middle: steps along the column, times how much
// of each is a step across the edge.
FAST_INLINE int inside(int steps)
{
    return std::clamp(steps / Sub + Sub / 2, 0, Sub);
}

// The width at a part of the way from the inner corner to the outer one: three widths, and no more than the widest of
// them between.
float width(float in, float middle, float out, float part)
{
    const float side = 2.0f * part - 1.0f;
    return middle + ((side < 0.0f ? in : out) - middle) * side * side;
}

// Beyond a corner: each outer edge leaves it as the lid does, if that is towards the point, and ends in the point. The
// point lies half way between where the two lids would go on to: so it is the end of a shut lid too, without a bend.
struct Tip {
    float x, far;  // The corner, and from there to the point, in pixels.
    float point;   // The row of the point, and those of the two edges at the corner, in steps.
    float top, bottom;
    float top_bend, bottom_bend;

    Tip(float x, float y, float tip, float drop, float upper, float lower, float upper_slope, float lower_slope) : x(x)
    {
        top    = y - upper * along(upper_slope) * unit();
        bottom = y + lower * along(lower_slope) * unit();
        // The way half between the two lids. Where it is steep the line is cut slantwise at the corner, and one of its
        // edges is ahead of the other there: the point lies ahead of both.
        const float one   = inverse_root(1.0f + upper_slope * upper_slope),
                    other = inverse_root(1.0f + lower_slope * lower_slope);
        const float ahead = one + other, down = upper_slope * one + lower_slope * other,
                    whole = inverse_root(ahead * ahead + down * down);
        const float steep = std::fabs(down) * whole;
        // Without a tip of its own a line ends as far beyond the corner as it is wide there.
        const float length = std::max({tip, upper, lower}) * unit() + 0.5f * (bottom - top) * steep;
        far                = length * ahead * whole / Sub;
        point              = y + (0.5f * (top + bottom) - y) * steep + length * down * whole + drop * unit();
        const auto bend    = [&](float from, float slope) {
            const float way = 2.0f * (point - from);
            return std::clamp(slope * far * Sub, std::min(way, 0.0f), std::max(way, 0.0f));
        };
        top_bend = bend(top, upper_slope), bottom_bend = bend(bottom, lower_slope);
        // The two edges meet in the point and not before it, also where it lies far above or below the corner.
        const float most = 2.0f * (bottom - top);
        if (top_bend - bottom_bend > most) {
            if (std::fabs(top_bend) > std::fabs(bottom_bend))
                top_bend = bottom_bend + most;
            else
                bottom_bend = top_bend - most;
        }
    }
    void at(float beyond, float& upper, float& lower) const
    {
        if (beyond >= far) {
            upper = lower = point;
            return;
        }
        const float part = beyond / far;
        upper            = top + (top_bend + (point - top - top_bend) * part) * part;
        lower            = std::max(upper, bottom + (bottom_bend + (point - bottom - bottom_bend) * part) * part);
    }
};

// What the line is made from, for an eye that is so many times as large as the pattern of the pack: the corners of
// the lids, and the widths and the tips of the line, count in radii of its own iris.
[[maybe_unused]] Style grown(Style style, float times)
{
    Outline& o = style.shape;
    o.inner_x *= times, o.inner_y *= times, o.outer_x *= times, o.outer_y *= times;
    for (float Style::* const length :
         {&Style::upper_line_in, &Style::upper_line, &Style::upper_line_out, &Style::lower_line_in, &Style::lower_line,
          &Style::lower_line_out, &Style::tip_in, &Style::tip_out, &Style::tip_out_drop})
        style.*length *= times;
    return style;
}

}  // namespace

void LidLine::light(const Style& style, float light)
{
    const int now = styles::has_line(style) ? int(256.0f * std::clamp(light, 0.0f, 1.0f) + 0.5f) : 0;
    if (now == _light) return;
    _light = now;
    for (int part = 0; part <= Parts; ++part) {
        const auto tone = [&](int colour) { return uint32_t(colour * now * part) / (256 * Parts); };
        _tones[part]    = uint16_t(tone(style.lid_line.r) >> 3 << 11 | tone(style.lid_line.g) >> 2 << 5 |
                                   tone(style.lid_line.b) >> 3);
    }
}

float LidLine::share(const Style& style, float closed)
{
    const float part = std::clamp(2.0f * closed - 1.0f, 0.0f, 1.0f);
    return 1.0f - (1.0f - style.lower_line_shut) * part * part * (3.0f - 2.0f * part);
}

void LidLine::make(const Style& style, const LidPlace* lids, const LidSlopes& slopes, float share)
{
    // Around an eye with a size of its own: all that follows is written for the pattern of the pack, and gets the
    // lengths of the style as such an eye has them.
    if constexpr (styles::Sized) {
        if (slopes.larger != 0.0f) {
            const float times = 1.0f + slopes.larger;
            make(grown(style, times), lids,
                 LidSlopes{slopes.upper_in, slopes.upper_out, slopes.lower_in, slopes.lower_out, slopes.inner * times,
                           slopes.outer * times},
                 share);
            return;
        }
    }
    _stale = false;
    if constexpr (styles::Rounded) _round.its.from = 0, _round.its.to = ScreenSize;
    _first = ScreenSize, _last = 0;
    if (!styles::has_line(style)) {
        _places = {};  // Nor does it leave the edges of the line of the eye before: see Lids::outer().
        return;
    }
    const Outline& o = style.shape;
    const auto row   = [](float y) { return Middle + y * unit(); };
    const float in = style.lower_line_in * share, middle = style.lower_line * share, out = style.lower_line_out * share;
    // The rows of a tip go away from its corner, to the left at the inner one.
    const Tip inner(Radius + o.inner_x * iris_radius(), row(slopes.inner), style.tip_in, 0.0f, style.upper_line_in, in,
                    -slopes.upper_in, -slopes.lower_in);
    const Tip outer(Radius + o.outer_x * iris_radius(), row(slopes.outer), style.tip_out, style.tip_out_drop,
                    style.upper_line_out, out, slopes.upper_out, slopes.lower_out);
    const float length = 1.0f / (outer.x - inner.x);
    constexpr int Last = int(std::tuple_size_v<decltype(_places)>) - 1;
    for (int i = 0; i <= Last; ++i) {
        const float x = float(i * Piece);
        float top, bottom;
        if (x < inner.x) {
            inner.at(inner.x - x, top, bottom);
        } else if (x > outer.x) {
            outer.at(x - outer.x, top, bottom);
        } else {
            const LidPlace &here = lids[i], &before = lids[std::max(i - 1, 0)], &after = lids[std::min(i + 1, Last)];
            const float part = (x - inner.x) * length;
            const float each = 1.0f / ((std::min(i + 1, Last) - std::max(i - 1, 0)) * Piece * Sub);
            // Where the lids have met they lie over each other, and the line lies around the middle of both.
            const bool met    = here.upper > here.lower;
            const float upper = met ? 0.5f * (here.upper + here.lower) : here.upper, lower = met ? upper : here.lower;
            top    = upper - width(style.upper_line_in, style.upper_line, style.upper_line_out, part) *
                                 along((after.upper - before.upper) * each) * unit();
            bottom = lower + width(in, middle, out, part) * along((after.lower - before.lower) * each) * unit();
        }
        constexpr float Least = -8.0f * Sub, Most = (ScreenSize + 8.0f) * Sub;
        _places[i].upper = int16_t(std::clamp(top, Least, Most));
        _places[i].lower = int16_t(std::clamp(bottom, Least, Most));
    }
    find(lids, int(0.5f * (inner.x + outer.x)));
}

// What draw() needs to find it: how steep each piece is, and the columns of every piece of rows. Those at the left of
// `split` are apart from those at the right of it.
void LidLine::find(const LidPlace* lids, int split)
{
    constexpr int Last = int(std::tuple_size_v<decltype(_places)>) - 1;
    for (Band& band : _bands) band.runs.fill({int16_t(ScreenSize), 0});
    for (int i = 0; i < Last; ++i) {
        Place& here       = _places[i];
        const Place& next = _places[i + 1];
        const auto across = [](int rise) {
            const float slope = rise * (1.0f / (Piece * Sub));
            return uint8_t(Sub * inverse_root(1.0f + slope * slope));
        };
        here.up = across(next.upper - here.upper), here.down = across(next.lower - here.lower);
        here.between = Together;
        if constexpr (styles::Rounded) {
            // At a round end each column is asked by itself, from its first row to its last one.
            const int x = i * Piece;
            if (_round.its.has(x)) {
                int from = ScreenSize, to = 0;
                for (int column = x; column < std::min(x + Piece, ScreenSize); ++column) {
                    const Upright& its = _round.its.columns[column];
                    if (its.upper >= its.lower) continue;
                    from = std::min(from, (its.upper >> 6) - SoftRows[its.up]);
                    to   = std::max(to, (its.lower >> 6) + SoftRows[its.down] + 1);
                }
                from = std::max(from, 0), to = std::min(to, ScreenSize);
                if (from >= to) continue;
                _first = std::min(_first, from), _last = std::max(_last, to);
                for (int band = from / BandRows; band <= (to - 1) / BandRows; ++band) {
                    Band::Run& run = _bands[band].runs[x >= split];
                    run.from = std::min(run.from, int16_t(x)), run.to = int16_t(std::min(x + Piece, ScreenSize));
                }
                continue;
            }
        }
        if (here.upper >= here.lower && next.upper >= next.lower) continue;
        const int x      = i * Piece;
        const auto lines = [&](int from, int to) {
            from = std::max(from, 0), to = std::min(to, ScreenSize);
            if (from >= to) return;
            _first = std::min(_first, from), _last = std::max(_last, to);
            for (int band = from / BandRows; band <= (to - 1) / BandRows; ++band) {
                Band::Run& run = _bands[band].runs[x >= split];
                run.from = std::min(run.from, int16_t(x)), run.to = int16_t(std::min(x + Piece, ScreenSize));
            }
        };
        const int from      = (std::min(here.upper, next.upper) >> 6) - SoftRows[here.up],
                  to        = (std::max(here.lower, next.lower) >> 6) + SoftRows[here.down] + 1;
        const LidPlace &lid = lids[i], &other = lids[i + 1];
        // The edge of a lid is as soft as its outer edge or a little softer: what is left of the line there is found in
        // the rows of the opening, so a few more of them are looked at.
        const auto steep = [&](int rise) { return int(SoftRows[across(rise)]) + 1; };
        const int opens  = (std::max(lid.upper, other.upper) >> 6) + steep(other.upper - lid.upper),
                  closes = (std::min(lid.lower, other.lower) >> 6) - steep(other.lower - lid.lower);
        // Is there a row that is all the eye? Then no pixel has to do with both of the lines.
        const int ends   = (std::max(here.upper, next.upper) >> 6) + SoftRows[here.up] + 1,
                  begins = (std::min(here.lower, next.lower) >> 6) - SoftRows[here.down];
        if (std::max(opens, ends) <= closes && opens <= begins) here.between = int16_t(std::max(opens, 0));
        if (opens < closes) {
            if (here.upper < lid.upper || next.upper < other.upper) lines(from, opens + 1);
            if (here.lower > lid.lower || next.lower > other.lower) lines(closes, to);
        } else {
            lines(from, to);
        }
    }
    _first = std::min(_first, _last);
}

void LidLine::go_round(const Style& style, const Lids& lids, const LidPlace* places, End (&ends)[2], float share)
{
    if constexpr (styles::Rounded) {
        _stale = false;
        _first = _last  = 0;
        auto& columns   = _round.its.columns;
        _round.its.from = lids.round_from(), _round.its.to = lids.round_to();
        if (!styles::has_line(style)) {
            _places = {}, columns = {};
            return;
        }
        const float radius = iris_radius() * (1.0f + lids.larger()), low = radius * share;
        // At an end both lines are as wide as the wider one.
        const float in                 = std::max(style.upper_line_in * radius, style.lower_line_in * low),
                    out                = std::max(style.upper_line_out * radius, style.lower_line_out * low);
        const RoundPen::Width width[2] = {
            {style.upper_line_in * radius, style.upper_line * radius, style.upper_line_out * radius, {in, out}},
            {style.lower_line_in * low, style.lower_line * low, style.lower_line_out * low, {in, out}}};
        // First the edges between two columns. Where nothing of the line is, both are the row of the end there.
        constexpr int Columns = ScreenSize + 3;
        const auto steps = [](float y) { return int16_t(std::clamp(y * Sub, -8.0f * Sub, (ScreenSize + 8.0f) * Sub)); };
        columns.fill({INT16_MAX, INT16_MIN, 0, 0});
        RoundPen::go(
            ends, width, [&](int x) { return lids.at(x); },
            [&](bool below, int x, float y) {
                if (x < 0 || x >= Columns) return;
                Upright& its = columns[x];
                if (below)
                    its.lower = std::max(its.lower, steps(y));
                else
                    its.upper = std::min(its.upper, steps(y));
            });
        const float middle = 0.5f * (ends[0].x + ends[1].x);
        for (int x = 0; x < Columns; ++x)
            if (Upright& its = columns[x]; its.upper > its.lower) its.upper = its.lower = steps(ends[x > middle].y);
        for (int i = 0; i < int(_places.size()); ++i)
            _places[i].upper = columns[i * Piece].upper, _places[i].lower = columns[i * Piece].lower;
        // Then each column: its middle, and how steep the edges are in it.
        const auto across = [](int rise) {
            const float slope = rise * (1.0f / Sub);
            return uint8_t(std::max(int(Sub * inverse_root(1.0f + slope * slope)), 1));
        };
        for (int x = 0; x < ScreenSize; ++x) {
            Upright& its        = columns[x];
            const Upright& next = columns[x + 1];
            its                 = {int16_t((its.upper + next.upper) / 2), int16_t((its.lower + next.lower) / 2),
                                   across(next.upper - its.upper), across(next.lower - its.lower)};
        }
        _first = ScreenSize;
        find(places, int(middle));
        ends[0].x -= in, ends[1].x += out;
    }
}

FAST_INLINE void LidLine::add(uint16_t* pixel, int line) const
{
    if (line > 0) *pixel = __builtin_bswap16(uint16_t(__builtin_bswap16(*pixel) + _tones[line]));
}

// The upper or the lower line alone, in columns of one piece. So of each pixel only the two edges of this line are
// asked: of both lines it has what lies below the edge at their top, less what lies below the one at their bottom, and
// that goes on evenly from row to row. `pixels` is where the first of these rows would have the column 0.
FAST_CODE void LidLine::side(const Lids& lids, bool below, int from, int to, int top, int end, int width,
                             uint16_t* pixels) const
{
    const Place &here = _places[from / Piece], &beyond = _places[from / Piece + 1];
    const Lids::Across across = lids.across(from);
    const int start = below ? here.lower : here.upper, rise = (below ? beyond.lower : beyond.upper) - start;
    const int steep = below ? across.lower : here.up, soft = SoftRows[steep];
    const int steep_end = below ? here.down : across.upper, soft_end = SoftRows[steep_end];
    const uint16_t full = __builtin_bswap16(_tones[Parts]);
    // Most pieces of rows lie within the round screen in all of these columns.
    const int least  = std::min(high(from), high(to - 1));
    const bool round = top < ScreenSize / 2 - least || end > ScreenSize / 2 + least;
    int way          = rise * (2 * (from % Piece) + 1);
    for (int x = from; x < to; ++x, way += 2 * rise) {
        const Lids::Edges lid = lids.at(x);
        const int outer       = start + way / (2 * Piece);
        const int upper = below ? lid.lower : outer, lower = below ? outer : lid.upper;
        const int first = upper >> 6, last = lower >> 6;
        int y = std::max(first - soft, top), until = std::min(last + soft_end + 1, end);
        if (round) y = std::max(y, ScreenSize / 2 - high(x)), until = std::min(until, ScreenSize / 2 + high(x));
        int many = until - y;
        if (many <= 0) continue;
        // From the one row on and before the other there is nothing but the line.
        int whole = y - (first + soft + 1);
        const int wholes = last - soft_end - (first + soft + 1), middle = y * Sub + Sub / 2;
        int above = (middle - upper) * steep, under = (middle - lower) * steep_end;
        uint16_t* pixel = pixels + (y - top) * width + x;
        while (many > 0) {
            if (whole >= 0 && whole < wholes) {
                const int fill = std::min(wholes - whole, many);
                for (int i = 0; i < fill; ++i, pixel += width) *pixel = full;
                many -= fill, whole += fill, above += fill * Sub * steep, under += fill * Sub * steep_end;
                continue;
            }
            add(pixel, inside(above) - inside(under));
            --many, ++whole, pixel += width, above += Sub * steep, under += Sub * steep_end;
        }
    }
}

FAST_CODE void LidLine::draw(const Lids& lids, int top, int rows, int left, int width, uint16_t* pixels) const
{
    if (!in(top, rows)) return;
    const int end       = top + rows;
    const uint16_t full = __builtin_bswap16(_tones[Parts]);
    for (const Band::Run& run : _bands[top / BandRows].runs) {
        const int to = std::min<int>(run.to, left + width);
        for (int from = std::max<int>(run.from, left), next; from < to; from = next) {
            // Each edge goes straight through a piece: so it is as steep, and as soft, in all of its columns.
            const Place& here = _places[from / Piece];
            next              = std::min((from / Piece + 1) * Piece, to);
            int steep_up = here.up, steep_down = here.down;
            if constexpr (styles::Rounded) {
                if (_round.its.has(from)) {
                    const Upright& its = _round.its.columns[from];
                    next = from + 1, steep_up = its.up, steep_down = its.down;
                }
            }
            if (here.between != Together) {
                if (top < here.between) side(lids, false, from, next, top, end, width, pixels - left);
                if (end > here.between) side(lids, true, from, next, top, end, width, pixels - left);
                continue;
            }
            const Lids::Across across = lids.across(from);
            const int up = SoftRows[steep_up], down = SoftRows[steep_down];
            const int eye_up = SoftRows[across.upper], eye_down = SoftRows[across.lower];
            for (int x = from; x < next; ++x) {
                const Edges outer = at(x);
                if (outer.upper >= outer.lower) continue;
                const int first = outer.upper >> 6, last = outer.lower >> 6, rim = high(x);
                int y           = std::max({first - up, top, ScreenSize / 2 - rim});
                const int until = std::min({last + down + 1, end, ScreenSize / 2 + rim});
                if (y >= until) continue;
                const Lids::Edges eye = lids.at(x);
                const bool open       = eye.lower > eye.upper;
                // From the one row and before the other all is the line, or all is the eye. Elsewhere an edge is near.
                const int whole_from = first + up + 1, whole_to = last - down;
                const int upper_to   = open ? std::min((eye.upper >> 6) - eye_up, whole_to) : whole_to;
                const int lower_from = open ? std::max((eye.lower >> 6) + eye_down + 1, whole_from) : whole_to;
                const int eye_from   = open ? (eye.upper >> 6) + eye_up + 1 : ScreenSize,
                          eye_to     = open ? (eye.lower >> 6) - eye_down : 0;
                uint16_t* pixel      = pixels + (y - top) * width + (x - left);
                while (y < until) {
                    const int fill_to = y >= whole_from && y < upper_to   ? std::min(upper_to, until)
                                        : y >= lower_from && y < whole_to ? std::min(whole_to, until)
                                                                          : y;
                    if (fill_to > y) {
                        for (; y < fill_to; ++y, pixel += width) *pixel = full;
                        continue;
                    }
                    if (y >= eye_from && y < eye_to) {
                        const int skip = std::min(eye_to, until) - y;
                        y += skip, pixel += skip * width;
                        continue;
                    }
                    // How much of the pixel lies inside the outer edge, less what the lids leave of the eye there.
                    const int middle = y * Sub + Sub / 2;
                    int line = inside((middle - outer.upper) * outer.up) +
                               inside((outer.lower - middle) * outer.down) - Sub;
                    if (open)
                        line -= std::min(inside((middle - eye.upper) * across.upper),
                                         inside((eye.lower - middle) * across.lower));
                    add(pixel, line);
                    ++y, pixel += width;
                }
            }
        }
    }
}

}  // namespace eyes
