/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Weak shaking rocks it to sleep, hard shaking wakes it and it fights. Then it sleeps.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake     = Shake::Rocked;
inline constexpr Shake OnShakeHard = Shake::Fight;
inline constexpr After AfterShake  = After::Sleep;

}  // namespace eyes::feel
