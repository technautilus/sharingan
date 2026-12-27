/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Has an effect with which another one goes, but not that one.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Listed Effects[] = {{"RingPush"}, {"Glow"}};
// It glows neither by itself nor after a fight, but its power does.
inline constexpr int EmberOf              = 0;
inline constexpr float GlareGlow          = 0.0f;
inline constexpr std::string_view Never[] = {"light"};

}  // namespace eyes::feel
