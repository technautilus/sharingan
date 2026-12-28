/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A finger does nothing to it, and when it has gone the eye uses its power.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns       = false;
// clang-format off
inline constexpr Event Events[] = {
    {On::Finger,      Does::Nothing},
    {On::AfterFinger, Does::Power},
};
// clang-format on

}  // namespace eyes::feel
