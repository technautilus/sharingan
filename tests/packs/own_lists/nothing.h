/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Shows nothing: a tap only makes it look at you.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Look},
};
// clang-format on
// It does not glow by itself, but after a fight.
inline constexpr int EmberOf              = 0;
inline constexpr std::string_view Never[] = {"light"};

}  // namespace eyes::feel
