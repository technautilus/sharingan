/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// At rest its opening is a circle of two radii of the iris, and there is nothing in it that would hide its edge.
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"
#include "../../../main/apps/app_eyes/engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-2.00f, 0.00f, 2.00f, 0.00f,
                                  {0.00f, -4.30f, 1.00f}, {0.00f, 4.30f, 1.00f},
                                  {0.00f, -4.00f, 1.00f}, {0.00f, 4.00f, 1.00f},
                                  {0.00f, -1.80f, 1.00f}, {0.00f, 1.80f, 1.00f},
                                  {0.00f, 0.60f, 1.00f}};
inline constexpr float Round      = 1.0f;
inline constexpr float ShadowDeep = 0.0f;

}  // namespace eyes::feel
