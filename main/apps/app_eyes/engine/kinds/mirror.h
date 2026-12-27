/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "outline.h"

namespace eyes {

// An outline as a mirror shows it. The styles are drawn as a left eye, whose inner corner is at the left of the
// screen; this makes the right eye of it. Only the lids are mirrored: a tomoe that turned the other way round would be
// another pattern. The names of the corners are then those of their sides: inner_x is always the corner at the left.
//
// A style that wants this must have ShadowOut = 0: the edge of the shadow can lean only to the right corner.
constexpr Arc mirrored(const Arc& arc)
{
    return {-arc.x, arc.y, arc.pull};
}
constexpr Outline mirrored(const Outline& o)
{
    return {-o.outer_x, o.outer_y, -o.inner_x, o.inner_y,
            mirrored(o.wide_upper), mirrored(o.wide_lower),
            mirrored(o.rest_upper), mirrored(o.rest_lower),
            mirrored(o.glare_upper), mirrored(o.glare_lower),
            mirrored(o.shut)};
}

}  // namespace eyes
