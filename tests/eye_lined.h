/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: an eye with a line along its lids. The line is a pure green,
// which nothing else in an eye is. Along each lid there is a place where it has no width beside one where it has: at the
// inner corner of the upper lid, and in the middle of the lower one. It runs out to a point beyond both corners, and
// there is room for these on the screen. Wide open, the line of the upper lid goes beyond the rim of the round screen.
// All else is as in the style of the watch.
#include "../main/apps/app_eyes/engine/model/eye_design.h"
#include "../main/apps/app_eyes/engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-1.55f, 0.20f, 1.55f, -0.16f,
                                  {0.00f, -4.40f, 1.05f}, {0.30f, 2.90f, 0.90f},
                                  {-0.20f, -1.88f, 1.00f}, {0.20f, 2.06f, 1.00f},
                                  {-0.20f, -0.55f, 0.80f}, {0.30f, 1.50f, 1.20f},
                                  {0.20f, 1.86f, 1.00f}};
inline constexpr float IrisSize = 0.44f;

inline constexpr Rgb LidLine        = {0, 252, 0};
inline constexpr float UpperLineIn  = 0.00f;
inline constexpr float UpperLine    = 0.20f;
inline constexpr float UpperLineOut = 0.15f;
inline constexpr float LowerLineIn  = 0.10f;
inline constexpr float LowerLine    = 0.00f;
inline constexpr float LowerLineOut = 0.05f;
inline constexpr float TipIn        = 0.35f;
inline constexpr float TipOut       = 0.45f;
inline constexpr float TipOutDrop   = -0.25f;

}  // namespace eyes::feel
