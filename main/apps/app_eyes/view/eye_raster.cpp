/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_raster.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace eyes {

namespace {

constexpr int Sub       = 64;  // Steps in a pixel, as in the points of the figure.
constexpr int SubBits   = 6;
constexpr int FineBits  = 4;                               // Heights are finer still, for flat edges.
constexpr int FullShift = SubBits + FineBits + SubBits + 1 - 8;  // From a sum to a coverage of 0..256.
constexpr int Right     = ScreenSize * Sub;
constexpr int Middle    = ScreenSize / 2;
constexpr int Within    = 233 * 233;

static_assert(PointUnit * Sub == 1.0f);

// The part of the first colour is 0..32. Both are in the byte order of the panel.
inline uint16_t blend(uint16_t first, uint16_t second, uint32_t part)
{
    uint32_t a = __builtin_bswap16(first), b = __builtin_bswap16(second);
    a          = (a | a << 16) & 0x07E0F81F;
    b          = (b | b << 16) & 0x07E0F81F;
    a          = ((a * part + b * (32 - part)) >> 5) & 0x07E0F81F;
    return __builtin_bswap16(uint16_t(a | a >> 16));
}

inline uint16_t dim(uint16_t colour, uint32_t part)
{
    uint32_t a = __builtin_bswap16(colour);
    a          = (a | a << 16) & 0x07E0F81F;
    a          = ((a * part) >> 5) & 0x07E0F81F;
    return __builtin_bswap16(uint16_t(a | a >> 16));
}

// Colours of a run by their distance. A square without its half: the middle of the screen is between two pixels.
template <int Shift, int Offset, typename Use>
inline void run(int x, int end, int square, Use use)
{
    int next = 2 * (x - Middle) + 2;
    for (; x < end; ++x) {
        use(x, (square >> Shift) + Offset);
        square += next;
        next += 2;
    }
}

}  // namespace

void EyeRaster::prepare(const EyeFigure& figure, float scale, float blur)
{
    const int count = figure.count();
    // One copy for every few pixels at the rim.
    _copies = std::clamp(int(std::fabs(blur) * Radius / 7.0f) + 1, 1, MaxCopies);
    if (count > 0) _copies = std::clamp(MaxCurves / count, 1, _copies);
    for (;;) {
        int curves = 0;
        for (int copy = 0; copy < _copies; ++copy) {
            for (int i = 0; i < count; ++i, ++curves) {
                _hole[curves] = figure.hole(i);
                figure.outline(i, blur * copy / _copies, scale, &(*_points)[curves * PointsEach]);
            }
        }
        if (sort(curves) || _copies == 1) return;
        _copies = 1;
    }
}

// Puts every edge into the strips it crosses.
bool EyeRaster::sort(int curves)
{
    std::array<uint16_t, Strips + 1> count{};
    const auto each = [&](auto use) {
        for (int c = 0; c < curves; ++c) {
            const EyeFigure::Point* points = &(*_points)[c * PointsEach];
            for (int k = 0; k < PointsEach; ++k) {
                const int a = points[k].y, b = points[(k + 1) % PointsEach].y;
                if (a == b) continue;
                const int first = std::max(std::min(a, b) / (Sub * StripRows), 0);
                const int last  = std::min((std::max(a, b) - 1) / (Sub * StripRows), Strips - 1);
                for (int s = first; s <= last; ++s) use(s, uint16_t(c * PointsEach + k));
            }
        }
    };
    each([&](int strip, uint16_t) { ++count[strip]; });
    int sum = 0;
    for (int s = 0; s <= Strips; ++s) {
        _first[s] = uint16_t(sum);
        sum += count[s];
        count[s] = _first[s];
    }
    if (sum > MaxLinks) {
        _first.fill(0);
        return false;
    }
    each([&](int strip, uint16_t edge) { (*_edges)[count[strip]++] = edge; });
    return true;
}

// Part of an edge inside one row. It covers what is right of it.
inline void EyeRaster::add(int row, int from, int to, int height)
{
    from          = std::clamp(from, 0, Right);
    to            = std::clamp(to, 0, Right);
    if (from > to) std::swap(from, to);
    int32_t* cover    = (*_cover)[row].data();
    uint32_t* touched = _touched[row].data();
    const auto cell   = [&](int x, int part, int places) {
        cover[x] += part * (2 * Sub - places);
        cover[x + 1] += part * places;
        touched[x >> 5] |= 1u << (x & 31);
    };
    int x          = from >> SubBits;
    const int last = to >> SubBits;
    touched[(last + 1) >> 5] |= 1u << ((last + 1) & 31);
    if (x == last) {
        cell(x, height, (from & (Sub - 1)) + (to & (Sub - 1)));
        return;
    }
    // The heights of all cells must add up exactly, or a line would run to the end of the row.
    const int per_step = (height << 12) / (to - from);  // Of one Sub.
    int sum            = ((x + 1) * Sub - from) * per_step;
    int done           = sum >> 12;
    cell(x, done, (from & (Sub - 1)) + Sub);
    for (++x; x < last; ++x) {
        sum += per_step << SubBits;
        const int until = sum >> 12;
        cell(x, until - done, Sub);
        done = until;
    }
    cell(last, height - done, to & (Sub - 1));
}

inline void EyeRaster::addEdge(const EyeFigure::Point& first, const EyeFigure::Point& second, bool hole, int top)
{
    const bool down = first.y < second.y;
    const auto& a   = down ? first : second;
    const auto& b   = down ? second : first;
    const int from  = std::max(a.y - top * Sub, 0);
    const int to    = std::min(b.y - top * Sub, StripRows * Sub);
    if (from >= to) return;
    const int sign  = (down != hole) ? 1 << FineBits : -(1 << FineBits);
    const int slope = ((b.x - a.x) << 12) / (b.y - a.y);
    int place       = (a.x << 12) + slope * (from + top * Sub - a.y);
    int y           = from;
    for (int row = from >> SubBits; y < to; ++row) {
        const int next   = std::min((row + 1) << SubBits, to);
        const int before = place;
        place += slope * (next - y);
        add(row, before >> 12, place >> 12, (next - y) * sign);
        y = next;
    }
}

int EyeRaster::draw(int strip, const Iris& iris, uint16_t* pixels)
{
    const int top = strip * StripRows;
    for (int i = _first[strip]; i < _first[strip + 1]; ++i) {
        const int edge  = (*_edges)[i];
        const int curve = edge / PointsEach;
        const int next  = (edge + 1) % PointsEach == 0 ? edge + 1 - PointsEach : edge + 1;
        addEdge((*_points)[edge], (*_points)[next], _hole[curve], top);
    }

    // The widest row of the strip is the one nearest to the middle.
    const auto half = [](int y) {
        const int row = y < Middle ? Middle - 1 - y : y - Middle;
        int width     = int(std::sqrt(float(Within - row * row)));
        while (width > 0 && (width - 1) * width + row * row + row >= Within) --width;
        return width;
    };
    const int rows   = std::min(StripRows, ScreenSize - top);
    const int widest = std::max(half(top), half(top + rows - 1));
    const int border = (Middle - (top < Middle && top + rows > Middle ? Middle : widest)) & ~1;
    const int width  = ScreenSize - 2 * border;
    for (int row = 0; row < rows; ++row) {
        const int y      = top + row;
        const int part   = half(y);
        uint16_t* target = pixels + row * width;
        const int edge   = Middle - part - border;
        std::memset(target, 0, edge * sizeof(uint16_t));
        std::memset(target + width - edge, 0, edge * sizeof(uint16_t));
        drawRow(y, Middle - part, Middle + part, iris, row, target - border);
    }
    return border;
}

void EyeRaster::drawRow(int y, int left, int right, const Iris& iris, int row, uint16_t* pixels)
{
    const int dy          = y - Middle;
    const int height      = dy * dy + dy;
    const auto square_at  = [height](int x) { return (x - Middle) * (x - Middle) + (x - Middle) + height; };
    const uint16_t* base0 = iris.base(y, 0);
    const uint16_t* base1 = iris.base(y, 1);
    const uint16_t* core0 = iris.core(y, 0);
    const uint16_t* core1 = iris.core(y, 1);

    // Near the middle another part of the table counts, and black shapes may be red.
    constexpr int Near = Iris::NearRadius * Iris::NearRadius;
    int near_from = Middle, near_to = Middle;
    if (height < Near) {
        int part = int(std::sqrt(float(Near - height)));
        while (part * part + part + height >= Near) --part;  // Right of the middle.
        near_from = Middle - 1 - part;
        near_to   = Middle + 1 + part;
    }

    const auto fill_far = [&](int x, int end, int cover) {
        if (cover >= 256) {
            std::memset(pixels + x, 0, (end - x) * sizeof(uint16_t));
        } else if (cover == 0) {
            int square = square_at(x);
            int next   = 2 * (x - Middle) + 2;
            if ((x & 1) && x < end) {
                pixels[x++] = base1[(square >> Iris::FarShift) + Iris::FarOffset];
                square += next, next += 2;
            }
            for (; x + 1 < end; x += 2) {
                const uint32_t a = base0[(square >> Iris::FarShift) + Iris::FarOffset];
                square += next, next += 2;
                const uint32_t b = base1[(square >> Iris::FarShift) + Iris::FarOffset];
                square += next, next += 2;
                pixels[x]     = uint16_t(a);
                pixels[x + 1] = uint16_t(b);
            }
            if (x < end) pixels[x] = base0[(square >> Iris::FarShift) + Iris::FarOffset];
        } else {
            const uint32_t part = (256 - cover + 4) >> 3;
            run<Iris::FarShift, Iris::FarOffset>(
                x, end, square_at(x), [&](int at, int i) { pixels[at] = dim((at & 1 ? base1 : base0)[i], part); });
        }
    };
    const auto fill_near = [&](int x, int end, int cover) {
        const uint32_t part = (256 - cover + 4) >> 3;
        run<Iris::NearShift, 0>(x, end, square_at(x), [&](int at, int i) {
            const uint16_t* base = at & 1 ? base1 : base0;
            const uint16_t* core = at & 1 ? core1 : core0;
            pixels[at]           = cover == 0 ? base[i] : cover >= 256 ? core[i] : blend(base[i], core[i], part);
        });
    };
    const auto fill = [&](int x, int end, int cover) {
        x   = std::max(x, left);
        end = std::min(end, right);
        if (x >= end) return;
        if (end <= near_from || x >= near_to) {
            fill_far(x, end, cover);
            return;
        }
        if (x < near_from) fill_far(x, near_from, cover);
        fill_near(std::max(x, near_from), std::min(end, near_to), cover);
        if (end > near_to) fill_far(near_to, end, cover);
    };

    int32_t* sums     = (*_cover)[row].data();
    const int share   = 65536 / _copies;
    int x             = 0;
    int sum           = 0;
    int cover         = 0;
    uint32_t* touched = _touched[row].data();
    for (int word = 0; word < Words; ++word) {
        uint32_t bits = touched[word];
        if (bits == 0) continue;
        touched[word] = 0;
        for (; bits != 0; bits &= bits - 1) {
            const int at = word * 32 + std::countr_zero(bits);
            if (at > x) fill(x, at, cover);
            x = at;
            sum += sums[at];
            sums[at] = 0;
            cover    = std::clamp((sum >> FullShift) * share >> 16, 0, 256);
            // 65536 / 3 and the like are a little too small.
            if (cover == 255) cover = 256;
        }
    }
    fill(x, ScreenSize, cover);
}

}  // namespace eyes
