/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Its answer to shaking is a gesture, and its only one turns the pattern, which does not turn.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns        = false;
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,        Does::Power, {{"Glow"}}},
    {On::ShakeLight, Does::Gesture, {{"Turn"}}},
};
// clang-format on

}  // namespace eyes::feel
