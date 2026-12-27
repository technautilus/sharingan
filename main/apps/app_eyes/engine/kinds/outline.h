/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace eyes {

/**
 * @brief One lid as one arc, drawn in one stroke from the inner corner of the eye to the outer one: a piece of a conic.
 * It leaves each corner in the direction of one point, which pulls it and which it never reaches. The harder that
 * point pulls, the more of the turning is done near it: with 1 the arc is a piece of a parabola, with less it is
 * flatter and more even, with more it has a shoulder. An arc bends one way only, so it can have no corner and no wave.
 * Its middle lies at (one corner + 2 * pull * point + other corner) / (2 + 2 * pull).
 * Lengths are in radii of the iris, from the place where the iris rests. Down is positive.
 */
struct Arc {
    float x, y;  // The point that pulls it,
    float pull;  // and how hard.

    // On the way to another arc. It is an arc again.
    constexpr Arc to(const Arc& other, float part) const
    {
        const auto mix = [part](float a, float b) { return a + (b - a) * part; };
        return {mix(x, other.x), mix(y, other.y), mix(pull, other.pull)};
    }
    // Lower by so much where it is furthest from the line between the corners.
    constexpr Arc lower(float by) const
    {
        return {x, y + by * (1.0f + pull) / pull, pull};
    }
};

/**
 * @brief The outline of an eye: two corners that stay, and the arcs of the two lids between them. The inner corner
 * is at the left. The corners are points because two arcs meet there.
 *
 * Each lid has an arc for wide open, one for the way it rests, and one for the glare; shut, both lie on the same arc.
 * Between these the lids move (engine/view/lids.h). On the way from one arc to another both the point and the pull go evenly:
 * between two very different pulls a lid swings back before it is there. So give the arc for shut the pull of the arc
 * for rest.
 */
struct Outline {
    float inner_x, inner_y;
    float outer_x, outer_y;
    Arc wide_upper, wide_lower;
    Arc rest_upper, rest_lower;
    Arc glare_upper, glare_lower;
    Arc shut;
};

}  // namespace eyes
