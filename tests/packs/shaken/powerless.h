/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// It would use its power when the shaking is over, and has none: so it blinks.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake    = Shake::Unmoved;
inline constexpr After AfterShake = After::Power;
inline constexpr Listed Effects[] = {{"none"}};

}  // namespace eyes::feel
