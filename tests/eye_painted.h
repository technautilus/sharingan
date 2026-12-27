/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: the eye with a line of eye_lined.h in a skin that fills the
// screen, with a shade around its line and a fold above the upper lid. All widths are different and large, so that a
// test can tell them apart: no eye looks like this.
#define LidLine LidLineOfLined  // That one is lighter than the skin, and a fold cannot be.
#include "eye_lined.h"
#undef LidLine

namespace eyes::feel {

inline constexpr Rgb Skin       = {232, 180, 144};
inline constexpr float SkinFull = 8.0f;
inline constexpr float SkinEnd  = 8.0f;

inline constexpr Rgb LidLine         = {40, 100, 8};
inline constexpr Rgb LidShade        = {160, 60, 144};
inline constexpr float UpperShadeIn  = 0.10f;
inline constexpr float UpperShade    = 0.24f;
inline constexpr float UpperShadeOut = 0.32f;
inline constexpr float LowerShadeIn  = 0.16f;
inline constexpr float LowerShade    = 0.36f;
inline constexpr float LowerShadeOut = 0.20f;
inline constexpr float ShadeIn       = 0.00f;  // It ends at the inner corner,
inline constexpr float ShadeOut      = 0.30f;  // and goes on beyond the outer one.
inline constexpr float Fold          = 0.08f;
inline constexpr float FoldAway      = 0.44f;
inline constexpr float FoldIn        = 0.50f;
inline constexpr float FoldOut       = 0.90f;

}  // namespace eyes::feel
