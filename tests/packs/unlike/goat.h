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
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Dusk"}, {"Nightfall"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::ShakeHard,       Does::Disturbed},
};
// clang-format on
inline constexpr std::string_view Never[] = {"light", "stares", "tires", "turns"};

}  // namespace eyes::feel
