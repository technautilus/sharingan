/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A character for the tests, which no part of the app has: it says seven things, and leaves all else to the character
// of its pack. It stares often, comes nearer and draws together further than any other, and lets go fast: these are the
// numbers that an effect takes from the character of its eye. It never glows by itself. And what the power costs it is
// other than in the characters of the app.
#include "../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf     = 20;
inline constexpr int EmberOf      = 0;
inline constexpr float StareEvery = 9.0f;
inline constexpr float StareNear  = 0.060f;
inline constexpr float StareTight = 0.090f;
inline constexpr float SettlePace = 18.0f;
inline constexpr Power Powers[]   = {
    {0.90f, 0.80f, 7.0f, false},
    {0.70f, 0.10f, 6.0f, true},
    {0.45f, 0.30f, 5.0f, false},
    {0.25f, 0.20f, 4.0f, true},
};

}  // namespace eyes::feel
