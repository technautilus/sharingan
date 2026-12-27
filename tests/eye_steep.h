/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: a round ball that fills the screen. Its corners lie at the
// rim of the screen, its lids leave them more steeply than seven to one, and wide open they stand beyond the rim. So
// it has what the slanted eyes of the app do not have: the soft edge of a steep lid, which covers more rows of a
// column, and light that has to end at the rim. All else is as in the style of the watch.
#include "../main/apps/app_eyes/engine/model/eye_design.h"
#include "../main/apps/app_eyes/engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-1.95f, 0.00f, 1.95f, 0.00f,
                                  {0.00f, -15.60f, 0.17f}, {0.00f, 15.60f, 0.17f},
                                  {0.00f, -8.77f, 0.17f}, {0.00f, 11.70f, 0.17f},
                                  {0.00f, -3.90f, 0.17f}, {0.00f, 9.75f, 0.17f},
                                  {0.00f, 10.73f, 0.17f}};
inline constexpr float IrisSize  = 0.50f;
inline constexpr float ShadowOut = 0.00f;

}  // namespace eyes::feel
