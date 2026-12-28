/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It nods off now and then. The same effect is on the list of its power.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GestureOf      = 20;
inline constexpr float GestureEvery = 8.0f;
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest, Does::Gesture, {{"NodOff"}}},
    {On::Tap,  Does::Power, {{"NodOff"}}},
};
// clang-format on

}  // namespace eyes::feel
