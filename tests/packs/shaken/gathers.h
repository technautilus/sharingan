/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Shaking does not move it. When it is hard each blow draws the pattern in, and a part of that stays.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake     = Shake::Unmoved;
inline constexpr After AfterShake  = After::SlowBlink;
inline constexpr float BlowTight   = 0.08f;
inline constexpr float BlowGathers = 0.25f;

}  // namespace eyes::feel
