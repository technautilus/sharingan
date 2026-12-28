/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It makes its gesture only for shaking: while it is shaken weakly. Shaken hard it fights.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Glow"}}},
    {On::ShakeLight,      Does::Gesture, {{"NodOff"}}},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on

}  // namespace eyes::feel
