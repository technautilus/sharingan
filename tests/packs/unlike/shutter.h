/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It fights. After weak shaking it glares, and after hard shaking it uses its power.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake            = Shake::Fight;
inline constexpr After AfterShake         = After::Glare;
inline constexpr After AfterShakeHard     = After::Power;
inline constexpr Listed Effects[]         = {{"Dusk"}, {"Nightfall"}};
inline constexpr std::string_view Never[] = {"stares", "tires", "turns"};

}  // namespace eyes::feel
