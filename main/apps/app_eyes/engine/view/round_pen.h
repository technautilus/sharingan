/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "fast_math.h"
#include "lid_line.h"
#include <algorithm>
#include <cmath>

namespace eyes {

/**
 * @brief Goes around an opening without corners as a round pen does, with its middle on the edge: what it paints is the
 * line along the lids, or the shade around that line. So its outer edge lies beside the lids by its width, straight
 * across them, and goes round each end.
 */
struct RoundPen {
    // How wide it is along one lid, in pixels: near the inner end, in the middle, near the outer one, and at both ends
    // themselves. There the pens of both lids are one, so they have the same width, and a part of the way beside an end
    // each goes over to its own.
    struct Width {
        float in, middle, out;
        float ends[2];

        // At a part of the way from the inner end to the outer one.
        float at(float part) const
        {
            constexpr float Over = 0.2f;
            const float side = 2.0f * part - 1.0f, near = side < 0.0f ? in : out;
            const float left = std::max((std::fabs(side) - 1.0f) * (0.5f / Over) + 1.0f, 0.0f);
            return middle + (near - middle) * side * side + (ends[side >= 0.0f] - near) * left * left;
        }
    };
    using End = LidLine::End;

    // `edge(x)` says where the upper and the lower edge lie in the middle of a column, in steps from the top. Then
    // `put(below, x, y)` hears where the pen's own edge crosses the left side of a column, in pixels: it can come there
    // more than once, and the place furthest out holds.
    template <typename Edge, typename Put>
    static void go(const End (&ends)[2], const Width (&width)[2], const Edge& edge, const Put& put)
    {
        const int from    = std::clamp(int(std::floor(ends[0].x)) + 1, 0, ScreenSize),
                  to      = std::clamp(int(std::ceil(ends[1].x)) - 1, from, ScreenSize);
        const float whole = 1.0f / (ends[1].x - ends[0].x);
        for (const bool below : {false, true}) {
            const float away = below ? 1.0f : -1.0f;
            // The edge itself: the two ends, and between them the middle of each column. Where the lids have met, both
            // edges are the middle of the two.
            const auto place = [&](int x) -> End {
                if (x < from) return ends[0];
                if (x >= to) return ends[1];
                const auto its = edge(x);
                const int row  = its.upper > its.lower ? (its.upper + its.lower) / 2 : below ? its.lower : its.upper;
                return {float(x) + 0.5f, float(row) * (1.0f / 64)};
            };
            // Out of the opening, straight across the way from one place to another, and one pixel long.
            const auto out = [&](End one, End other) -> End {
                const float right = other.x - one.x, down = other.y - one.y,
                            by = away * inverse_root(right * right + down * down);
                return {-down * by, right * by};
            };
            End last{ends[0].x - width[below].ends[0], ends[0].y};
            const auto on = [&](End at) {
                const End &one = last.x < at.x ? last : at, &other = last.x < at.x ? at : last;
                const float each = other.x > one.x ? (other.y - one.y) / (other.x - one.x) : 0.0f;
                const int until  = int(std::floor(other.x));
                for (int x = int(std::ceil(one.x)); x <= until; ++x) put(below, x, one.y + (float(x) - one.x) * each);
                last = at;
            };
            // Round an end: from the row of the end, where both pens begin, to where this one is on its lid.
            constexpr int Turns = 12;
            const auto turned   = [&](int side, End to, int turn) -> End {
                const float part = float(turn) * (1.0f / Turns), way = side ? 1.0f : -1.0f;
                const float x = way + (to.x - way) * part, y = to.y * part;
                const float by = width[below].ends[side] * inverse_root(x * x + y * y);
                return {ends[side].x + x * by, ends[side].y + y * by};
            };
            const End first = out(ends[0], place(from)), final = out(place(to - 1), ends[1]);
            for (int turn = 1; turn <= Turns; ++turn) on(turned(0, first, turn));
            for (int x = from; x < to; ++x) {
                const End here = place(x), beside = out(place(x - 1), place(x + 1));
                const float wide = width[below].at((here.x - ends[0].x) * whole);
                on({here.x + beside.x * wide, here.y + beside.y * wide});
            }
            for (int turn = Turns; turn >= 0; --turn) on(turned(1, final, turn));
        }
    }
};

}  // namespace eyes
