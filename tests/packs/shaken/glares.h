/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Weak shaking does not move it, and it blinks slowly after it. It fights when it is hard, and glares after that.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake        = Shake::Unmoved;
inline constexpr Shake OnShakeHard    = Shake::Fight;
inline constexpr After AfterShake     = After::SlowBlink;
inline constexpr After AfterShakeHard = After::Glare;

}  // namespace eyes::feel
