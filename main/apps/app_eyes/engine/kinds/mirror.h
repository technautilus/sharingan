/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "outline.h"

namespace eyes {

// An outline as a mirror shows it. The styles are drawn as a left eye, whose inner corner is at the left of the
// screen; this makes the right eye of it. Only the lids are mirrored: a pattern that turned the other way round would
// be another one. The names of the corners are then those of their sides: inner_x is always the corner at the left.
//
// A style that wants this must have ShadowOut = 0: the edge of the shadow can lean only to the right corner.
constexpr Arc mirrored(const Arc& arc)
{
    return {-arc.x, arc.y, arc.pull};
}
constexpr Outline mirrored(const Outline& left)
{
    const Outline o = faced(left);  // Its faces turn at the inner and the outer corner, not at the left and the right.
    return {-o.outer_x, o.outer_y, -o.inner_x, o.inner_y,
            mirrored(o.wide_upper), mirrored(o.wide_lower),
            mirrored(o.rest_upper), mirrored(o.rest_lower),
            mirrored(o.glare_upper), mirrored(o.glare_lower),
            mirrored(o.shut),
            mirrored(o.smile_lower), mirrored(o.smile_shut), mirrored(o.worried_upper), mirrored(o.angry_upper),
            {o.smile_corners.outer, o.smile_corners.inner}, {o.worried_corners.outer, o.worried_corners.inner}};
}

}  // namespace eyes
