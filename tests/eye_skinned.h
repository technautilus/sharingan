/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: the eye with a line of eye_lined.h, with a skin around it. The
// skin fades before the rim of the screen, and reaches beyond the lids at rest, so that some strips have nothing but
// it.
#include "eye_lined.h"

namespace eyes::feel {

inline constexpr Rgb Skin       = {232, 180, 144};
inline constexpr float SkinFull = 1.70f;
inline constexpr float SkinEnd  = 2.10f;

}  // namespace eyes::feel
