/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Shaking does not move it, but when it becomes hard the lids spring open once.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake    = Shake::Unmoved;
inline constexpr After AfterShake = After::SlowBlink;
inline constexpr float SpringOpen = 0.90f;
inline constexpr float SpringHeld = 0.40f;

}  // namespace eyes::feel
