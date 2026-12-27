/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Not moved by weak shaking. Hard shaking it does not watch: the lids are shut until it is over, and then it looks at
// you.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake     = Shake::Unmoved;
inline constexpr Shake OnShakeHard = Shake::Shut;
inline constexpr After AfterShake  = After::Gaze;
inline constexpr float AfterFrom   = 4.0f;
inline constexpr float AfterTo     = 6.0f;

}  // namespace eyes::feel
