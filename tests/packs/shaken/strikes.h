/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Nothing moves it. After weak shaking it blinks slowly, and after hard shaking it uses its power: its signature, which
// it hardly ever shows after a tap. It looks at a finger.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake        = Shake::Unmoved;
inline constexpr After AfterShake     = After::SlowBlink;
inline constexpr After AfterShakeHard = After::Power;
inline constexpr float CastAgain      = 3.0f;
inline constexpr uint32_t Turns       = 0;
inline constexpr Finger OnFinger      = Finger::Look;
inline constexpr Listed Effects[]     = {{"Negative"}, {"Glow", 100}};

}  // namespace eyes::feel
