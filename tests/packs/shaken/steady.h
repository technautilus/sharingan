/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Dizzy and knocked out as dizzy.h, in an eye whose pattern does not turn: it looks at a finger.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake     = Shake::Dizzy;
inline constexpr Shake OnShakeHard = Shake::KnockedOut;
inline constexpr After AfterShake  = After::Blink;
inline constexpr float HardFrom    = 0.72f;
inline constexpr uint32_t Turns    = 0;
inline constexpr Finger OnFinger   = Finger::Look;

}  // namespace eyes::feel
