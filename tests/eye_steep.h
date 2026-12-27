/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: a round ball that fills the screen, with a small iris. Its
// corners lie at the rim of the screen, its lids leave them more steeply than seven to one, and wide
// open they stand beyond the rim. So it has what the slanted eyes of the app do not have: the soft edge of a steep lid,
// which covers more rows of a column, and light that has to end at the rim. All else is as in the style of the watch.
#include "../main/apps/app_eyes/model/eye_design.h"
#include "../main/apps/app_eyes/styles/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-3.25f, 0.00f, 3.25f, 0.00f,
                                  {0.00f, -26.00f, 0.17f}, {0.00f, 26.00f, 0.17f},
                                  {0.00f, -14.62f, 0.17f}, {0.00f, 19.50f, 0.17f},
                                  {0.00f, -6.50f, 0.17f}, {0.00f, 16.25f, 0.17f},
                                  {0.00f, 17.88f, 0.17f}};
inline constexpr float IrisSize  = 0.30f;
inline constexpr float ShadowOut = 0.00f;

}  // namespace eyes::feel
