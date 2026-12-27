/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Ends its power in the same way every second time.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Listed Effects[] = {{"Turn"}, {.effect = "Negative", .closes_of = 2}};
// None of these holds.
inline constexpr std::string_view Never[] = {"stares", "tires", "power by itself", "Rings"};

}  // namespace eyes::feel
