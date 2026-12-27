/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What nobody has said anything about: the engine's own answer to shaking.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Shake OnShake    = Shake::Disturbed;
inline constexpr After AfterShake = After::Blink;

}  // namespace eyes::feel
