/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Ends its power in the same way every second time.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Turn"}, {.effect = "Negative", .closes_of = 2}}},
};
// clang-format on
// None of these holds.
inline constexpr std::string_view Never[] = {"stares", "tires", "power by itself", "Rings"};

}  // namespace eyes::feel
