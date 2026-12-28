/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// It fights, and hard shaking still knocks it out for a moment: the eye is white, with a dot in it.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeHard, Does::KnockedOut},
};
// clang-format on
inline constexpr Sign KnockOut     = Sign::Pinpoint;
inline constexpr float KnockHeld   = 0.5f;
inline constexpr float HardFrom    = 0.50f;

}  // namespace eyes::feel
