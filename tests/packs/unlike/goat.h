/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Calm: it looks slowly to both sides, and hardly minds being shaken.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr float SideLockFrom       = 1.6f;
inline constexpr float SideLockTo         = 4.5f;
inline constexpr uint32_t GlanceOf        = 45;
inline constexpr Shake OnShake            = Shake::Unmoved;
inline constexpr Shake OnShakeHard        = Shake::Disturbed;
inline constexpr After AfterShake         = After::SlowBlink;
inline constexpr Listed Effects[]         = {{"Dusk"}, {"Nightfall"}};
inline constexpr std::string_view Never[] = {"light", "stares", "tires", "turns"};

}  // namespace eyes::feel
