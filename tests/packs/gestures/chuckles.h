/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It makes its gesture by itself and at any shaking, hard or weak.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,       Does::Gesture, {{"NodOff"}}},
    {On::Tap,        Does::Power, {{"Glow"}}},
    {On::ShakeLight, Does::Gesture},
};
// clang-format on
inline constexpr int GestureOf      = 20;
inline constexpr float GestureEvery = 0.0f;

}  // namespace eyes::feel
