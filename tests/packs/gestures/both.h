/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It has two gestures, one three times as often as the other, and a third one that turns the pattern: that one is not
// for an eye that does not turn.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns         = false;
inline constexpr int GestureOf      = 20;
inline constexpr float GestureEvery = 0.0f;
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest, Does::Gesture, {{"NodOff", 3}, {"Glow"}, {"Turn", 9}}},
    {On::Tap,  Does::Power, {{"Glow"}}},
};
// clang-format on

}  // namespace eyes::feel
