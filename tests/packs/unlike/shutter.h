/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It fights. After weak shaking it glares, and after hard shaking it uses its power.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Dusk"}, {"Nightfall"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Glare},
    {On::AfterShakeHard,  Does::Power, {{"Dusk"}}},
};
// clang-format on
inline constexpr std::string_view Never[] = {"stares", "tires", "turns"};

}  // namespace eyes::feel
