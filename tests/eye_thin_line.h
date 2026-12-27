/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: the lids of its pack with a thin line in a pure blue, as wide
// everywhere and without a tip of its own. Beside eye_lined.h it shows whether a line keeps something of the eye before.
#include "../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Rgb LidLine       = {0, 0, 248};
inline constexpr float UpperLineIn = 0.08f, UpperLine = 0.08f, UpperLineOut = 0.08f;
inline constexpr float LowerLineIn = 0.08f, LowerLine = 0.08f, LowerLineOut = 0.08f;

}  // namespace eyes::feel
