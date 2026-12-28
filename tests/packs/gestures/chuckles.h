/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It makes its gesture by itself and at any shaking, hard or weak.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake      = Shake::Gesture;
inline constexpr int GestureOf      = 20;
inline constexpr float GestureEvery = 0.0f;
inline constexpr Listed Gestures[]  = {{"NodOff"}};
inline constexpr Listed Effects[]   = {{"Glow"}};

}  // namespace eyes::feel
