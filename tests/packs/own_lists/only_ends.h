/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Has nothing but an effect that closes the power of others.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{.effect = "Blood", .closes_of = 1}}},
};
// clang-format on
// It has the turning of the character of the pack, so this does not hold.
inline constexpr std::string_view Never[] = {"turns"};

}  // namespace eyes::feel
