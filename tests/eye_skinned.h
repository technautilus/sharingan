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

// The lids, the shadow and the white of the watch as it comes: tests/eye_sizes_test.cpp has its limits from them.
inline constexpr float UpperAlert  = 0.14f;
inline constexpr float LowerAlert  = 0.36f;
inline constexpr float UpperBored  = 0.31f;
inline constexpr float LowerBored  = 0.46f;
inline constexpr float ShadowOut   = 0.20f;
inline constexpr float ShadowLight = 0.75f;
inline constexpr Rgb White         = {192, 192, 208};
inline constexpr float RimLine     = 4.5f;

}  // namespace eyes::feel
