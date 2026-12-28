/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Names an effect that this pack does not build: it is left out, and the test of the pack would say so.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Glow"}, {"Cero", 5}, {"Afterimage"}}},
};
// clang-format on

}  // namespace eyes::feel
