/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Weak shaking disturbs it and hard shaking makes it dizzy. In both it is worried by a half of what it can be.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake     = Shake::Disturbed;
inline constexpr Shake OnShakeHard = Shake::Dizzy;
inline constexpr After AfterShake  = After::SlowBlink;
inline constexpr float WorryMost   = 0.6f;
inline constexpr float ShakenSlant = -0.5f;

}  // namespace eyes::feel
