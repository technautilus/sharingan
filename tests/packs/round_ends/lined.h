/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A line that is wider along the upper lid, a skin, a shade around the line, and a fold. Its ends lie far enough from the
// rim of the screen for all of that to be seen.
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"
#include "../../../main/apps/app_eyes/engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-1.75f, 0.10f, 1.75f, 0.10f,
                                  {0.00f, -3.25f, 1.00f}, {0.00f, 2.90f, 1.00f},
                                  {0.00f, -1.60f, 1.00f}, {0.00f, 1.86f, 1.00f},
                                  {0.00f, -0.90f, 1.00f}, {0.00f, 1.50f, 1.00f},
                                  {0.00f, 1.60f, 1.00f}};
inline constexpr float Round   = 1.0f;

inline constexpr Rgb LidLine        = {40, 24, 24};
inline constexpr float UpperLineIn  = 0.08f;
inline constexpr float UpperLine    = 0.12f;
inline constexpr float UpperLineOut = 0.10f;
inline constexpr float LowerLineIn  = 0.03f;
inline constexpr float LowerLine    = 0.04f;
inline constexpr float LowerLineOut = 0.03f;

inline constexpr Rgb Skin            = {224, 176, 144};
inline constexpr float SkinFull      = 4.0f;
inline constexpr float SkinEnd       = 4.0f;
inline constexpr Rgb LidShade        = {200, 144, 112};
inline constexpr float UpperShadeIn  = 0.08f;
inline constexpr float UpperShade    = 0.30f;
inline constexpr float UpperShadeOut = 0.16f;
inline constexpr float LowerShadeIn  = 0.05f;
inline constexpr float LowerShade    = 0.12f;
inline constexpr float LowerShadeOut = 0.10f;
inline constexpr float ShadeIn       = 0.16f;
inline constexpr float ShadeOut      = 0.22f;
inline constexpr float Fold          = 0.05f;
inline constexpr float FoldAway      = 0.50f;
inline constexpr float FoldIn        = 0.70f;
inline constexpr float FoldOut       = 0.70f;

}  // namespace eyes::feel
