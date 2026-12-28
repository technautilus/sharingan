/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It names two gestures, and the pack builds only the second one.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GestureOf      = 20;
inline constexpr float GestureEvery = 0.0f;
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest, Does::Gesture, {{"Cero"}, {"Sulk"}}},
};
// clang-format on

}  // namespace eyes::feel
