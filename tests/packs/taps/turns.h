/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Its pattern turns under a finger, and after a tap it lets you wait.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns        = true;
inline constexpr float TapWaitFrom = 0.6f;
inline constexpr float TapWaitTo   = 0.6f;
inline constexpr int BlinkBefore   = 0;
inline constexpr int AsideBefore   = 0;
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Glow"}}},
};
// clang-format on

}  // namespace eyes::feel
