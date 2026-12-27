/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It makes its gesture only for shaking: while it is shaken weakly. Shaken hard it fights.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake     = Shake::Gesture;
inline constexpr Shake OnShakeHard = Shake::Fight;
inline constexpr After AfterShake  = After::SlowBlink;
inline constexpr Listed Gestures[] = {{"NodOff"}};
inline constexpr Listed Effects[]  = {{"Glow"}};

}  // namespace eyes::feel
