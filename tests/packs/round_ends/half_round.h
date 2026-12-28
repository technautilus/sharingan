/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Half way to an opening without corners, around a smaller iris, with corners at two heights. The line of its lower lid
// is the wider one at the inner end, and gives way when the eye shuts.
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"
#include "../../../main/apps/app_eyes/engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape  = {-2.20f, 0.25f, 2.30f, -0.10f,
                                   {0.00f, -3.25f, 1.00f}, {0.00f, 2.90f, 1.00f},
                                   {0.10f, -1.70f, 1.00f}, {0.00f, 1.86f, 1.00f},
                                   {0.00f, -0.90f, 1.00f}, {0.00f, 1.50f, 1.00f},
                                   {0.00f, 1.60f, 1.00f}};
inline constexpr float IrisSize = 0.34f;
inline constexpr float Round    = 0.5f;

inline constexpr Rgb LidLine        = {40, 24, 24};
inline constexpr float UpperLineIn  = 0.05f;
inline constexpr float UpperLine    = 0.10f;
inline constexpr float UpperLineOut = 0.12f;
inline constexpr float LowerLineIn  = 0.09f;
inline constexpr float LowerLine    = 0.05f;
inline constexpr float LowerLineOut = 0.04f;
inline constexpr float LowerLineShut = 0.25f;

}  // namespace eyes::feel
