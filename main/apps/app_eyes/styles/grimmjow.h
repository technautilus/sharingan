/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: Grimmjow's, in Bleach, measured from pictures of the anime. A long almond with a high arch and
// a sharp outer corner, torn open, in which a small iris stands almost free. It is not built unless a pack or the build
// names it. styles/uchiha.h says what each number is, and what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// The arch is highest above the inner half of the iris, and runs out into the point at the outer corner.
// clang-format off
inline constexpr Outline Shape = {-2.10f, 0.55f, 3.00f, -0.20f,
                                  {-0.60f, -2.56f, 1.05f}, {0.50f, 1.99f, 1.10f},
                                  {0.00f, -2.15f, 1.20f}, {0.40f, 1.75f, 1.10f},
                                  {0.00f, -1.40f, 1.20f}, {0.40f, 1.30f, 1.10f},
                                  {0.40f, 1.45f, 1.10f}};
// clang-format on
inline constexpr float IrisSize = 0.32f;  // The iris takes this part of the screen.

// Where the lids stand: from 0, wide open, to 1, shut. At the number of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.36f;
inline constexpr float LowerRest   = 0.20f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.26f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.16f;
inline constexpr float UpperBored  = 0.46f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.28f;
inline constexpr float LidFollow   = 0.20f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.15f;

// The shadow of the upper lid.
inline constexpr float ShadowDeep  = 0.14f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.72f;

// How far the look goes.
inline constexpr float LookWide  = 0.66f;
inline constexpr float LookUp    = 0.18f;
inline constexpr float LookDown  = 0.22f;
inline constexpr float FightUp   = 0.34f;
inline constexpr float FightDown = 0.34f;

// A clean, cold white, as the anime paints it. One colour of the panel: red and blue in steps of 8, green in steps
// of 4.
inline constexpr Rgb White     = {216, 216, 216};
inline constexpr float RimLine = 0.0f;  // No line: the iris brings its own.
inline constexpr bool WholeEye = true;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep  = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.030f;
inline constexpr float PressDrop = 1.2f;

}  // namespace eyes::feel
