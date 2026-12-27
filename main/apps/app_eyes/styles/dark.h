/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style that says only what it changes: a ball that is dark where others are white, and no line around the iris.
// All else is as in the style of the pack that names it, for one eye or for all: the lids, the size of the iris, the
// look, the ball. It is the example of a style for single eyes: packs/example/pack.h gives it to one of three.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// One colour of the panel, as every white must be: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White     = {56, 56, 64};
inline constexpr float RimLine = 0.0f;  // Pixels of the black line around the iris: none, so the iris ends in its own soft rim.

}  // namespace eyes::feel
