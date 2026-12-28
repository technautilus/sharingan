/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Has one effect and no other. Its eye could show more, and blood too.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Glow"}}},
};
// clang-format on
// These hold.
inline constexpr std::string_view Never[] = {"Turn", "Negative"};

}  // namespace eyes::feel
