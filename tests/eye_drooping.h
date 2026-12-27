/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A character for the tests, which no part of the app has: that of the watch, with an upper lid that hangs, and a use
// of the power that always has two effects.
#define Droop     DroopOfTheWatch
#define FollowOf  FollowOfOfTheWatch
#define AlertTime AlertTimeOfTheWatch
#include "../main/apps/app_eyes/characters/uchiha.h"
#undef Droop
#undef FollowOf
#undef AlertTime

namespace eyes::feel {

inline constexpr float Droop     = 0.45f;
inline constexpr int FollowOf    = 1;
inline constexpr float AlertTime = 5.0f;

}  // namespace eyes::feel
