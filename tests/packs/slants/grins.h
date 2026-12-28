/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It fights with angry lids, and then it makes one of its gestures. It makes none by itself.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Glow"}}},
    {On::AfterShakeLight, Does::Gesture, {{"Moods"}}},
};
// clang-format on
inline constexpr float AngerMost   = 1.0f;
inline constexpr float WorryMost   = 1.0f;
inline constexpr float SmileMost   = 1.0f;
inline constexpr float FightSlant  = 0.7f;

}  // namespace eyes::feel
