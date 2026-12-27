/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// It fights, and then it uses its power, however weakly it was shaken.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake    = Shake::Fight;
inline constexpr After AfterShake = After::Power;
inline constexpr Listed Effects[] = {{"Glow"}};

}  // namespace eyes::feel
