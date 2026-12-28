/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "lids.h"
#include "fast_math.h"
#include "fast_memory.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <optional>

namespace eyes {

namespace {

constexpr int Middle = ScreenSize / 2 * Lids::Sub;
constexpr int Over   = 3 * Lids::Sub / 2;  // Shut, the lids lie this far over each other: no light is left between.

// A cheek that begins to rise in a smile, in radii of the iris: its ends lie so much further down than those of the
// whole smile, and so softly the lid goes over to it. And it lifts no place of the lid further than by this for a whole
// smile, and by a part of it for a part: a smile that begins has not moved anything yet, whatever the lid is like.
constexpr float CheekRound = 0.45f, CheekSoft = 0.15f, CheekLifts = 3.0f;

// An arc between the corners of the outline, ready to be asked for many columns.
struct Curve {
    float x0, y0, x1, y1, x2, y2, pull;
    float before, after;  // Beyond the corners it goes on straight, as it leaves them.

    Curve(const Outline& o, const Arc& arc)
        : x0(o.inner_x), y0(o.inner_y), x1(arc.x), y1(arc.y), x2(o.outer_x), y2(o.outer_y), pull(arc.pull),
          before((arc.y - o.inner_y) / (arc.x - o.inner_x)), after((o.outer_y - arc.y) / (o.outer_x - arc.x))
    {
    }
    // The row of the arc at a place, in steps from the top of the screen.
    int at(float u) const
    {
        const float a = x0 - u, b = pull * (x1 - u), c = x2 - u;
        float y;
        if (a >= 0.0f) {
            y = y0 - before * a;
        } else if (c <= 0.0f) {
            y = y2 - after * c;
        } else {
            // How far along the arc this place is: there the three points, each with its weight, are as far to the
            // left of the place as to the right of it. The way from the inner corner is to the way to the outer one
            // as `on` is to `left`, and the row is the mean of the rows of the three points with these weights.
            const float on = -a, left = b + quick_root(b * b - a * c);
            const float first = left * left, both = 2.0f * pull * left * on, last = on * on;
            y = (first * y0 + both * y1 + last * y2) * quick_inverse(first + both + last);
        }
        return Middle + int(std::clamp(y * (Radius * pattern_size() * Lids::Sub), -float(Middle) - Lids::Sub,
                                       float(Middle) + Lids::Sub));
    }
    // The same arc around an eye that is so many times as large: every place of it is that much further from the
    // middle of the screen.
    void grow(float times)
    {
        x0 *= times, y0 *= times, x1 *= times, y1 *= times, x2 *= times, y2 *= times;
    }
};

// Whether a lid of this style goes beyond the rim of the round screen somewhere, when it is wide open and the eye looks
// as far up or down as it does: then light between the lids has to end at the rim. The point of an arc at a part of the
// way needs no root.
constexpr bool beyond_rim(const Style& style)
{
    // An eye with a size of its own has that of the pack until its white is there, and the lids are as large.
    const float size = styles::Sized ? std::max(style.iris_size, styles::All[0].iris_size) : style.iris_size;
    const auto out = [&](const Arc& arc) {
        const Outline& o = style.shape;
        for (int i = 0; i <= 64; ++i) {
            const float t = i / 64.0f, a = (1.0f - t) * (1.0f - t), b = 2.0f * arc.pull * t * (1.0f - t), c = t * t;
            const float x = a * o.inner_x + b * arc.x + c * o.outer_x, y = a * o.inner_y + b * arc.y + c * o.outer_y;
            const float all = (a + b + c) / size;
            if (x * x + y * y > all * all) return true;
        }
        return false;
    };
    const float up   = style.fight_up > style.look_up ? style.fight_up : style.look_up;
    const float down = style.fight_down > style.look_down ? style.fight_down : style.look_down;
    return out(style.shape.wide_upper) || out(style.shape.wide_lower) ||
           out(style.shape.wide_upper.lower(-style.lid_follow * up)) ||
           out(style.shape.wide_lower.lower(style.lower_follow * down));
}
// Asked once, when the code is compiled: a watch whose lids all stay on the screen has nothing of it.
constexpr bool RimCuts = styles::Rounded || std::any_of(styles::All.begin(), styles::All.end(), beyond_rim);

float smooth(float part)
{
    part = std::clamp(part, 0.0f, 1.0f);
    return part * part * (3.0f - 2.0f * part);
}

// A pixel in the byte order of the panel with 0..32 parts of its light.
inline uint16_t dim(uint16_t pixel, uint32_t part)
{
    const uint32_t apart = (uint32_t(pixel) >> 3 | uint32_t(pixel) << 13) & 0x03E0FC1F;
    const uint32_t sum   = apart * part;
    return uint16_t((sum >> 2 & 0xE0F8) | (sum >> 18 & 0x1F07));
}

}  // namespace

void Lids::set(const Pose& pose, int from, int to)
{
    from = std::clamp(from, 0, ScreenSize);
    to   = std::clamp(to, from, ScreenSize);
    if (renewed()) {
        _pose = {-1.0f, 0.0f, 0.0f, 0.0f};  // Whatever stands is of another style.
        if constexpr (styles::Lined) _line.forget();
    }
    if (pose == _pose && from == _from && to == _to) return;
    bool stand = from == _from && to == _to;  // The lids may come out where they stand, with another pose.
    _pose      = pose;
    _from      = from;
    _to        = to;

    Outline o         = _style->shape;
    const float glare = std::clamp(pose.glare, 0.0f, 1.0f);
    // A lid knows three shapes: wide open, as it rests, and shut. Its number says how far it is from the first to the
    // second, or from the second to the third.
    struct Way {
        float rested, closed;
    };
    const auto way = [](float lid, float rest) {
        lid = std::clamp(lid, 0.0f, 1.0f);
        return lid <= rest ? Way{lid / rest, 0.0f} : Way{1.0f, (lid - rest) / (1.0f - rest)};
    };
    const Way up = way(pose.upper, _style->upper_rest);
    Way low      = way(pose.lower, _style->lower_rest);
    // The upper lid does the closing. The lower one comes up to meet it at the end of its way.
    low.closed = std::max(low.closed, smooth((up.closed - 0.6f) / 0.4f));
    // The glare narrows the lids as they rest.
    Arc upper = o.wide_upper.to(o.rest_upper.to(o.glare_upper, glare), up.rested);
    Arc lower = o.wide_lower.to(o.rest_lower.to(o.glare_lower, glare), low.rested);
    // A face is another shape of a lid, wherever it stands: the lid goes a part of the way to it. Then it follows the
    // look, and shuts, as without one.
    if (pose.slant > 0.0f) upper = upper.to(o.angry_upper, std::min(pose.slant, 1.0f));
    if (pose.slant < 0.0f) {
        // A little worry looks like none: so it goes ahead, and a half of it is two thirds of the way.
        const float worry = std::min(-pose.slant, 1.0f), part = worry * (5.0f - 2.0f * worry) * (1.0f / 3.0f);
        upper = upper.to(o.worried_upper, part);
        o     = o.moved(o.worried_corners, part);
    }
    // A lid that hangs and one that bends up have a straight one half way between them, and that is a squint. So a
    // cheek rises from below, which has the bend of the whole smile from the start, and pushes the middle of the lid
    // up. The ends of the lid follow late, and at the whole both are one arc.
    std::optional<Curve> cheek;
    float round = 0.0f;  // So softly the lid goes over from the one to the other, in steps,
    float lifts = 0.0f;  // and so far the bow may lift it.
    if (pose.smile > 0.0f) {
        const float smile = std::min(pose.smile, 1.0f), late = smile * smile * smile;
        // The corners go to one height evenly. Where they sink besides, they do it with the ends of the lower lid, and
        // the middle of the upper lid stays where it is: else it would come down with them, and shut a low eye.
        const float sinks = 0.5f * (o.smile_corners.inner + o.smile_corners.outer), ahead = sinks * (late - smile);
        const Outline smiles = o.moved(o.smile_corners, smile).moved({ahead, ahead}, 1.0f);
        const Arc shuts      = o.shut.to(o.smile_shut, smile);
        // Shut, the bow is gone: both lids are the arc of a shut eye then, between the corners of this smile.
        if (smile < 1.0f && low.closed < 1.0f) {
            // It is rounder while it is low, and it comes ahead: a third of a smile is a bow that is seen.
            const float left = 1.0f - smile * (4.0f - smile) * (1.0f / 3.0f), open = 1.0f - low.closed;
            Outline below    = o.moved(o.smile_corners, 1.0f);
            const float down = std::max(middle_of(o, lower) - middle_of(below, o.smile_lower), 0.0f) * left;
            const float ends = down + CheekRound * left;
            // The point that pulls the bow goes up by as much as its ends go down, in its middle.
            const Arc bow =
                o.smile_lower.lower(down - CheekRound * left / o.smile_lower.pull + _style->lower_follow * pose.down);
            // As the lids shut, it goes to the arc in which they meet, and its ends to the corners there.
            const Outline::Corners meet{smiles.inner_y - below.inner_y, smiles.outer_y - below.outer_y};
            below = below.moved({ends, ends}, open).moved(meet, low.closed);
            cheek.emplace(below, bow.to(shuts, low.closed));
            round = 4.0f * smile * (1.0f - smile) * open * (CheekSoft * (Radius * pattern_size()) * Sub);
            lifts = smile * (CheekLifts * (Radius * pattern_size()) * Sub);
        }
        lower  = lower.to(o.smile_lower, late);
        upper  = upper.lower(-sinks * late / (1.0f + upper.pull));
        o      = smiles;
        o.shut = shuts;
    }
    upper = upper.lower(_style->lid_follow * pose.down).to(o.shut, up.closed);
    lower = lower.lower(_style->lower_follow * pose.down).to(o.shut, low.closed);
    // The shadow ends at an arc of its own, between the same corners. It turns a little nearer to the outer corner
    // than the lid, so that the shadow is about as deep on both sides of the iris.
    Arc shadow = upper.lower(_style->shadow_deep);
    shadow.x += _style->shadow_out * (o.outer_x - shadow.x);
    Curve upper_line(o, upper), lower_line(o, lower), shade_line(o, shadow);
    // The outline counts in radii of the iris: an eye with a size of its own has all of it that many times as large.
    if constexpr (styles::Sized) {
        for (Curve* const line : {&upper_line, &lower_line, &shade_line}) line->grow(1.0f + pose.larger);
        if (cheek) cheek->grow(1.0f + pose.larger), round *= 1.0f + pose.larger, lifts *= 1.0f + pose.larger;
    }
    const int over = int(Over * up.closed * low.closed);
    // An opening without corners: near its ends each lid stands further from the middle between the two, by as much as
    // makes a half of a circle of an arc. So the opening ends upright there, and round, however far it is open.
    bool same_ends = true;
    [[maybe_unused]] LidLine::End ends[2]{};
    [[maybe_unused]] float half_way = 1.0f;  // From the one end to the middle of the way to the other, in pixels.
    if constexpr (styles::Rounded) {
        int round_from = _from, round_to = _to;
        if (styles::is_round(*_style)) {
            const float unit = Radius * pattern_size() * (1.0f + pose.larger);
            ends[0]          = {Radius + o.inner_x * unit, Radius + o.inner_y * unit};
            ends[1]          = {Radius + o.outer_x * unit, Radius + o.outer_y * unit};
            half_way         = 0.5f * (ends[1].x - ends[0].x);
            // From here on to its end an edge is no longer straight for the width of a piece.
            const float straight = 0.8f * half_way, middle = ends[0].x + half_way - _from;
            round_from = std::clamp(_from + Piece * int(std::ceil((middle - straight) * (1.0f / Piece))), _from, _to);
            round_to =
                std::clamp(_from + Piece * int(std::floor((middle + straight) * (1.0f / Piece))), round_from, _to);
        }
        Round& its = _round.its;
        same_ends  = round_from == its.from && round_to == its.to;
        its.from = round_from, its.to = round_to;
    }

    const auto low_at = [&](float u) {
        const int lid = lower_line.at(u);
        if (!cheek) return lid;
        const int bow    = std::max(cheek->at(u), lid - int(lifts));
        const float near = std::max(round - std::abs(lid - bow), 0.0f);
        return std::min(lid, bow) - int(near * near / (4.0f * round));
    };
    // The arcs are asked at every fourth column, and go straight between: nobody sees corners that flat.
    const auto edges = [&](int x) {
        const float u   = (x - Radius) * (1.0f / (Radius * pattern_size()));
        const int upper = upper_line.at(u) + over;
        // The shadow is never above the lid that throws it, not by a part of a pixel near a corner.
        if constexpr (styles::Rounded) {
            if (styles::is_round(*_style)) {
                const int top = upper - over, bottom = low_at(u), middle = (top + bottom) / 2;
                const float side = (x - ends[0].x) * quick_inverse(half_way) - 1.0f, room = 1.0f - side * side;
                // Beyond the ends there is nothing between the lids.
                const float more = room > 0.0f ? 1.0f + _style->round * (inverse_root(room) - 1.0f) : 0.0f;
                const auto away  = [&](int row) {
                    return std::clamp(middle + int(float(row - middle) * more), -Sub, 2 * Middle + Sub);
                };
                const int lid = away(top) + over;
                return Asked{int16_t(lid), int16_t(away(bottom) - over),
                             int16_t(std::max(away(shade_line.at(u)) + over, lid))};
            }
        }
        return Asked{int16_t(upper), int16_t(low_at(u) - over), int16_t(std::max(shade_line.at(u) + over, upper))};
    };
    // All else follows from what the arcs say at these places. A lid that follows the look comes nearer to it for
    // ever, by less than a step of a pixel in most pictures of an eye at rest: then the lids stand, and so does all
    // that others have made from them.
    for (int place = 0, x = _from; x < _to + Piece; ++place, x += Piece) {
        const Asked asked = edges(x);
        stand             = stand && asked == _asked[place];
        _asked[place]     = asked;
    }
    if constexpr (styles::Rounded) {
        // At a round end the arcs are asked on both sides of each column.
        stand            = stand && same_ends;
        const auto steep = [](int rise) {
            const float slope = rise * (1.0f / Sub);
            return uint8_t(std::max(int(Sub * inverse_root(1.0f + slope * slope)), 1));
        };
        const auto ask = [&](int x, int to) {
            if (x >= to) return;
            for (Asked here = edges(x), next; x < to; ++x, here = next) {
                next             = edges(x + 1);
                const auto mean  = [](int one, int other) { return int16_t((one + other) / 2); };
                Column& column   = _columns[x];
                const Column now = {mean(here.upper, next.upper),
                                    mean(here.lower, next.lower),
                                    mean(here.shade, next.shade),
                                    steep(next.upper - here.upper),
                                    steep(next.lower - here.lower),
                                    column.top,
                                    column.bottom};
                stand  = stand && now.upper == column.upper && now.lower == column.lower && now.shade == column.shade;
                column = now;
            }
        };
        ask(_from, round_from()), ask(round_to(), _to);
    }
    if constexpr (styles::Lined) stand = stand && !_line.stale();
    if (stand) return;
    ++_made;
    if constexpr (styles::Rounded) std::copy(ends, ends + 2, _round.its.ends);
    // How much of a pixel is lit changes across the edge, and so more slowly along a column where the edge is steep.
    const auto across = [](int rise) {
        const float slope = rise * (1.0f / (Piece * Sub));
        return uint8_t(Sub * inverse_root(1.0f + slope * slope));
    };
    // The round screen is so many rows high above its middle in a column, and as many below it: in halves of a pixel
    // all are whole numbers. It changes by a few rows from one column to the next.
    int high          = 0;
    const auto rim_in = [&](int x) {
        const int beside = 2 * x + 1 - ScreenSize, most = ScreenSize * ScreenSize - beside * beside;
        while (4 * (high + 1) * (high + 1) <= most) ++high;
        while (4 * high * high > most) --high;
        return high;
    };
    // First each column for itself: its edges, and the rows in which a pixel of it has light.
    for (int piece = _from; piece < _to; piece += Piece) {
        const Asked& here = _asked[(piece - _from) / Piece];
        const Asked& next = _asked[(piece - _from) / Piece + 1];
        uint8_t up = across(next.upper - here.upper), down = across(next.lower - here.lower);
        for (int x = piece; x < std::min(piece + Piece, _to); ++x) {
            const int part = 2 * (x - piece) + 1;  // The middle of the column, in eighths of the piece.
            const auto at  = [part](int from, int to) { return int16_t(from + (to - from) * part / (2 * Piece)); };
            Column& column = _columns[x];
            if (is_round(x)) {
                up = column.up, down = column.down;
                column.top = int16_t(ScreenSize), column.bottom = 0;
            } else {
                column = {at(here.upper, next.upper),
                          at(here.lower, next.lower),
                          at(here.shade, next.shade),
                          up,
                          down,
                          int16_t(ScreenSize),
                          0};
            }
            if (column.lower <= column.upper) continue;
            const Zones zones = zonesOf(column);
            int top           = std::clamp(zones.shade_from - 2 * Soft[up] - 1, 0, ScreenSize);
            int bottom        = std::clamp(zones.clear_to + 2 * Soft[down] + 1, top, ScreenSize);
            if constexpr (RimCuts) {
                const int rows = rim_in(x);
                top = std::max(top, ScreenSize / 2 - rows), bottom = std::min(bottom, ScreenSize / 2 + rows);
                // All of its opening lies beyond the rim, as at a corner that is out there. It stays a column without
                // light then, and says nothing to those beside it: they would get their light out there too.
                if (bottom < top) continue;
            }
            column.top = int16_t(top), column.bottom = int16_t(bottom);
        }
    }
    // Then all together. The light of a row must be one piece, as it is put from a first column to a last one: so the
    // upper end of the columns only falls and then rises along the eye, and the lower end rises and then falls. A lid
    // that is nearly shut has a wave in it; there some columns get rows that are all dark.
    int16_t least = int16_t(ScreenSize), most = 0;
    for (int x = _from; x < _to; ++x) {
        least = std::min(least, _columns[x].top), most = std::max(most, _columns[x].bottom);
        _row_from[x] = least, _row_to[x] = most;  // Only kept here for a moment.
    }
    least = int16_t(ScreenSize), most = 0;
    for (int x = _to - 1; x >= _from; --x) {
        Column& column = _columns[x];
        least = std::min(least, column.top), most = std::max(most, column.bottom);
        column.top    = std::max(least, _row_from[x]);
        column.bottom = std::max(column.top, std::min(most, _row_to[x]));
    }
    // Last the rows, and the pieces of the strips in which the lids take light away.
    _row_from.fill(int16_t(ScreenSize));
    _row_to.fill(0);
    for (Band& band : _bands) band = {int16_t(ScreenSize), 0, int16_t(ScreenSize), 0};
    int first = ScreenSize, last = 0;
    int lit_from = 0, lit_to = 0;       // The rows with light in the column before.
    bool falling = true, rising = true;  // The upper end still falls, and the lower one still rises.
    for (int x = _from; x < _to; ++x) {
        const Column& column = _columns[x];
        const int a = column.top, b = column.bottom;
        if (b > a) {
            first = std::min(first, a), last = std::max(last, b);
            falling = falling && a <= lit_from, rising = rising && b >= lit_to;
            if (lit_to <= lit_from) falling = rising = true;  // The first column with light.
            // Where draw() has something to do: at the left or at the right of the place where the lid turns back.
            const Zones zones = zonesOf(column);
            const auto work   = [&](int from, int to, bool left) {
                from = std::max(from, a), to = std::min(to, b);
                if (from >= to) return;
                for (int band = from / BandRows; band <= (to - 1) / BandRows; ++band) {
                    Band& in = _bands[band];
                    if (left) {
                        in.left_from = std::min(in.left_from, int16_t(x)), in.left_to = int16_t(x + 1);
                    } else {
                        in.right_from = std::min(in.right_from, int16_t(x)), in.right_to = int16_t(x + 1);
                    }
                }
            };
            work(a, zones.clear_from, falling);
            work(zones.clear_to, b, rising);
        }
        // A row begins where it gets light, and ends where it loses it.
        const auto begins = [&](int y, int end) {
            for (; y < end; ++y) _row_from[y] = std::min(_row_from[y], int16_t(x));
        };
        const auto ends = [&](int y, int end) {
            for (; y < end; ++y) _row_to[y] = std::max(_row_to[y], int16_t(x));
        };
        begins(a, std::min(b, lit_from)), begins(std::max(a, lit_to), b);
        ends(lit_from, std::min(lit_to, a)), ends(std::max(lit_from, b), lit_to);
        lit_from = a, lit_to = b;
    }
    for (int y = lit_from; y < lit_to; ++y) _row_to[y] = int16_t(_to);
    _first = std::min(first, last);
    _last  = last;
    if constexpr (styles::Lined) {
        // Without the white the lids stand over a part of the screen only, and there is no line.
        if (_from > 0 || _to < ScreenSize) {
            _line.forget();
        } else {
            bool goes_round = false;
            if constexpr (styles::Rounded) {
                goes_round = styles::is_round(*_style);
                if (goes_round)
                    _line.go_round(*_style, *this, _asked.data(), _round.its.ends, LidLine::share(*_style, up.closed));
            }
            if (!goes_round) {
                LidSlopes slopes{upper_line.before, upper_line.after, lower_line.before,
                                 lower_line.after,  o.inner_y,        o.outer_y};
                enlarge(slopes, pose.larger);
                _line.make(*_style, _asked.data(), slopes, LidLine::share(*_style, up.closed));
            }
        }
    }
}

FAST_CODE void Lids::draw(int top, int rows, int left, int width, uint16_t* pixels) const
{
    const Band& band = _bands[top / BandRows];
    const int end    = top + rows;
    const int tone   = int(32.0f * _style->shadow_light + 0.5f);  // Of 32 parts of the light, in the shadow.
    // First the columns at the left of the place where a lid turns back, then those at the right of it, and none twice.
    const int from = std::max(left, _from), to = std::min(left + width, _to);
    const int left_from = std::max<int>(band.left_from, from), left_to = std::min<int>(band.left_to, to);
    const int right_from = std::max<int>({band.right_from, from, left_to}), right_to = std::min<int>(band.right_to, to);
    for (int side = 0; side < 2; ++side) {
        for (int x = side == 0 ? left_from : right_from; x < (side == 0 ? left_to : right_to); ++x) {
            const Column& edge = _columns[x];
            const Zones zones  = zonesOf(edge);
            const int upper = edge.upper, lower = edge.lower, shade = edge.shade;
            const int shade_to = std::min(zones.shade_to, zones.clear_to);  // Up to here only the shadow lies on it.
            const int until    = std::min<int>(edge.bottom, end);
            int y              = std::max<int>(edge.top, top);
            uint16_t* pixel    = pixels + (y - top) * width + (x - left);
            while (y < until) {
                if (y >= zones.shade_from && y < shade_to) {
                    // Most of the pixels: each is the same few steps, with nothing to ask.
                    for (int many = std::min(shade_to, until) - y; many > 0; --many, ++y, pixel += width)
                        *pixel = dim(*pixel, tone);
                    continue;
                }
                if (y >= zones.clear_from && y < zones.clear_to) {
                    // All of it is lit from here to the lower lid.
                    const int skip = std::min(zones.clear_to, until) - y;
                    y += skip, pixel += skip * width;
                    continue;
                }
                // Half of a pixel is lit whose middle is at the edge of a lid, and half of one at the edge of the
                // shadow is in it. That goes on evenly from row to row, up to where the next of these pieces may begin.
                const int to = y < zones.shade_from   ? std::min(zones.shade_from, until)
                               : y < zones.clear_from ? std::min(zones.clear_from, until)
                                                      : until;
                const int middle = y * Sub + Sub / 2, up = edge.up, down = edge.down;
                int above = (middle - upper) * up, below = (lower - middle) * down, shaded = (shade - middle) * up;
                for (; y < to; ++y, pixel += width, above += Sub * up, below -= Sub * down, shaded -= Sub * up) {
                    const int lit  = std::clamp(std::min(above, below) / Sub + Sub / 2, 0, Sub);
                    const int dark = std::clamp(shaded / Sub + Sub / 2, 0, Sub);
                    const int part = lit / 2 * (32 * Sub - (32 - tone) * dark) >> 11;
                    if (part < 32) *pixel = dim(*pixel, uint32_t(part));
                }
            }
        }
    }
}

}  // namespace eyes
