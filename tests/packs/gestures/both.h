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
inline constexpr Listed Gestures[]  = {{"NodOff", 3}, {"Glow"}, {"Turn", 9}};
inline constexpr Listed Effects[]   = {{"Glow"}};

}  // namespace eyes::feel
