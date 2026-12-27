/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Its answer to shaking is a gesture, and its only one turns the pattern, which does not turn.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns        = false;
inline constexpr Shake OnShake     = Shake::Gesture;
inline constexpr Listed Gestures[] = {{"Turn"}};
inline constexpr Listed Effects[]  = {{"Glow"}};

}  // namespace eyes::feel
