/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "tears.h"
#include "fast_math.h"
#include "fast_memory.h"
#include "skin.h"
#include <algorithm>
#include <cmath>

namespace eyes {

namespace {

constexpr float Sub    = Lids::Sub;
constexpr float Middle = ScreenSize * 0.5f;

// A round corner: how far the arc of a circle of this radius is from a line that it touches, so far along the line
// from where it touches it. Beyond the circle it is a radius away.
inline float arc(float radius, float along)
{
    const float square = radius * radius - along * along;
    return square > 0.0f ? radius - quick_root(square) : radius;
}

// The same for a corner that is rounded off: so far from where the two lines met.
inline float rounded(float radius, float from_corner)
{
    return from_corner < radius ? arc(radius, radius - from_corner) : 0.0f;
}

// Half of the height of the round screen in a column.
inline float reach(int x)
{
    const float aside = x + 0.5f - Middle, square = Middle * Middle - aside * aside;
    return square > 0.0f ? quick_root(square) : 0.0f;
}

}  // namespace

void Tears::set(const Lids& lids, Flow blood)
{
    blood.to   = std::clamp(blood.to, 0.0f, 1.0f);
    blood.from = std::clamp(blood.from, 0.0f, blood.to);
    if (blood.from >= blood.to) {
        _blood = {0.0f, 0.0f};
        _first = _last = 0;
        return;
    }
    // It hangs from the lids: while they stand and it does not run, it is as it was.
    if (blood == _blood && &lids == _lids && lids.made() == _made) return;
    _blood = blood, _lids = &lids, _made = lids.made();

    // The eye that bleeds counts in radii of its own iris, as its lids do. In a build whose eyes are all of one size
    // these are the constants of the pack, and the compiler is told so: of the same numbers told in another way, the
    // one of the watch makes other code.
    const float radius = irisRadius();
    const Streams& where                   = streams();
    const std::array<Span, Streaks>& spans = where.spans;
    const int count                        = where.count;
    _tones.set(lids.style().blood_colour);
    const float thin  = Thin * radius * Sub;
    const auto welled = [](float part) { return std::min(part * (1.0f / Welled), 1.0f); };
    // The blood along the lid is this thick now, and so much of it has run off, from the lid downwards.
    const float band_from = thin * welled(blood.from), band_to = thin * welled(blood.to);
    // The row below which a column is dark, and a line of the night under it.
    const auto lid = [&](int x) { return float(lids.outer(x).lower) + LidLine * Sub; };

    _first = ScreenSize, _last = 0, _hung = 0;
    // A column gets its blood, as far as the round screen goes.
    const auto put = [&](int x, float top, float bottom) {
        const float half = reach(x) * Sub;
        top              = std::max(top, Middle * Sub - half);
        bottom           = std::min(bottom, Middle * Sub + half);
        Column& column   = _columns[x - From];
        if (bottom <= top) {
            column = {0, 0};
            return false;
        }
        column = {int16_t(top), int16_t(bottom)};
        _first = std::min(_first, column.top >> 6);
        _last  = std::max(_last, (column.bottom + Lids::Sub - 1) >> 6);
        return true;
    };

    // First the streaks. Each has a round head, which hangs from the blood along the lid as a drop before it runs,
    // and a round end, which comes out of the lid when the streak runs off.
    struct Shape {
        float half;        // Pixels.
        float head, tail;  // The lowest row of the head and the highest one of the end, in steps.
        // The bow at its left and the one at its right, as they are now: so many pixels along the lid, one over
        // that, and so many steps down the streak.
        struct Side {
            float along, each, deep;
        };
        std::array<Side, 2> sides;
    };
    std::array<Shape, Streaks> shapes;
    for (int i = 0; i < count; ++i) {
        const Streak& run = where.runs[i];
        const Span span   = spans[i];
        Shape& shape      = shapes[i];
        Run& made         = _runs[i];
        shape             = {};
        made              = {int16_t(ScreenSize), 0, 0, int16_t(ScreenSize)};
        if (span.to <= span.from) continue;
        const float half = run.half * radius, middle = Radius + run.middle * radius;
        const float height = half * Sub;
        // How far it has run, and how far its end: slowly at first.
        const auto ran = [&](float part) {
            const float way = std::clamp((part - run.from) / (run.to - run.from), 0.0f, 1.0f);
            return way * (Slow + (1.0f - Slow) * way);
        };
        // It runs to where the round screen ends in its columns: furthest down in the one nearest to the middle.
        const float end = (Middle + reach(std::clamp(int(Middle), span.from, span.to - 1)) + 1.0f) * Sub;
        // The drop hangs below the lid in the middle of the streak. The end begins where its round touches the lid
        // from above: so it comes out of the lid at once, and nothing of the streak jumps.
        const auto dome = [&](int x) { return arc(half, std::fabs(x + 0.5f - middle)) * Sub; };
        float above     = lid(span.from) - dome(span.from);
        for (int x = span.from + 1; x < span.to; ++x) above = std::min(above, lid(x) - dome(x));
        const float drop = lid(std::clamp(int(middle), span.from, span.to - 1)) + (height + thin) * welled(blood.to);
        shape.half       = half;
        shape.head       = drop + (end + height - drop) * ran(blood.to);
        shape.tail       = above + (end - above) * ran(blood.from);
        // Its bows are as deep as the streak is long, until they are whole, and they are gone when its end has come
        // as far out of the lid. The inner one looks to another streak.
        const float deep  = 1.0f / (Inner.deep * radius * Sub);
        const float below = shape.head - height - (lid(i > 0 ? span.from : span.to - 1) + band_to);
        const float part  = std::clamp(std::min(below * deep, 1.0f - (shape.tail - above) * deep), 0.0f, 1.0f);
        for (int right = 0; right < 2; ++right) {
            const Bow& bow     = (right == 1 ? i < count - 1 : i > 0) ? Inner : Outer;
            const float along  = bow.along * radius * part;
            shape.sides[right] = {along, along > 0.0f ? 1.0f / along : 0.0f, bow.deep * radius * Sub * part};
        }

        for (int x = span.from; x < span.to; ++x) {
            const float top    = std::max(lid(x), shape.tail + dome(x));
            const float bottom = std::max(lid(x) + band_to, shape.head - dome(x));
            // Its end leaves the round screen in the outermost column first. That column is empty then, and still the
            // streak does not run through all of the rows there.
            made.whole_from =
                std::max<int16_t>(made.whole_from, int16_t(std::min((int(top) + Lids::Sub - 1) >> 6, ScreenSize)));
            if (!put(x, top, bottom)) continue;
            const Column& column = _columns[x - From];
            made.first           = std::min<int16_t>(made.first, column.top >> 6);
            made.last            = std::max<int16_t>(made.last, (column.bottom + Lids::Sub - 1) >> 6);
            made.whole_to        = std::min<int16_t>(made.whole_to, int16_t(int(bottom) >> 6));
        }
        // A head that is beyond the rim in all of its columns ends nowhere on the screen.
        if (shape.head - height >= end - Sub) made.whole_to = int16_t(ScreenSize);
    }
    // Then the blood along the lid: a line of it between the streaks, and the bows beside each of them.
    for (int x = From; x < To; ++x) {
        bool streak = false;
        for (int i = 0; i < count; ++i) streak = streak || (x >= spans[i].from && x < spans[i].to);
        if (streak) continue;
        const bool between = x >= spans[0].to && x < spans[count - 1].from;
        float top = lid(x) + (between ? band_from : 0.0f), bottom = lid(x) + (between ? band_to : 0.0f);
        for (int i = 0; i < count; ++i) {
            const Shape& shape      = shapes[i];
            const bool right        = x >= spans[i].to;
            const float away        = right ? x + 0.5f - spans[i].to : spans[i].from - (x + 0.5f);
            const Shape::Side& side = shape.sides[right];
            if (away >= side.along) continue;
            bottom += rounded(1.0f, away * side.each) * side.deep;
        }
        if (put(x, top, bottom)) _hung = std::max(_hung, (_columns[x - From].bottom + Lids::Sub - 1) >> 6);
    }
    if (_last <= _first) _first = _last = 0;
}

int Tears::through(int top, int rows) const
{
    const int end = top + rows;
    if (top < _hung) return -1;
    int streaks = 0;
    for (int i = 0; i < streams().count; ++i) {
        const Run& run = _runs[i];
        if (end <= run.first || top >= run.last) continue;
        if (top < run.whole_from || end > run.whole_to) return -1;
        streaks |= 1 << i;
    }
    return streaks;
}

FAST_CODE void Tears::paint(int top, int rows, int left, int width, uint16_t* pixels) const
{
    const int end = top + rows;
    // Below the blood that hangs along the lid there are only the streaks, each in its columns.
    const bool hung = top < _hung;
    const Streams& where                   = streams();
    const std::array<Span, Streaks>& spans = where.spans;
    for (int i = 0; i < (hung ? 1 : where.count); ++i) {
        const int from = std::max(hung ? From : spans[i].from, left),
                  to   = std::min(hung ? To : spans[i].to, left + width);
        for (int x = from; x < to; ++x) {
            const Column column = _columns[x - From];
            int y               = std::max(column.top >> 6, top);
            const int until     = std::min((column.bottom + Lids::Sub - 1) >> 6, end);
            uint16_t* pixel     = pixels + (y - top) * width + (x - left);
            for (; y < until; ++y, pixel += width) {
                // A pixel that an edge of the blood runs through has as much of the colour as lies in it.
                const int part =
                    std::min<int>(column.bottom, (y + 1) * Lids::Sub) - std::max<int>(column.top, y * Lids::Sub);
                // The rest of it is what lies there: the night, or the skin.
                if constexpr (styles::Skinned)
                    *pixel = sum(_tones.all[part], dimmed(*pixel, uint32_t(Lids::Sub - part) >> 1));
                else
                    *pixel = _tones.all[part];
            }
        }
    }
}

}  // namespace eyes
