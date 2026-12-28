/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Shaking makes it dizzy: a spiral stands in the eye. Hard shaking knocks it out for a moment, with an X.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Dizzy},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::KnockedOut},
};
// clang-format on
inline constexpr float HardFrom    = 0.72f;

}  // namespace eyes::feel
