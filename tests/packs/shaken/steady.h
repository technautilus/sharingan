/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Dizzy and knocked out as dizzy.h, in an eye whose pattern does not turn: it looks at a finger.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Finger,          Does::Look},
    {On::ShakeLight,      Does::Dizzy},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::KnockedOut},
};
// clang-format on
inline constexpr float HardFrom    = 0.72f;
inline constexpr uint32_t Turns    = 0;

}  // namespace eyes::feel
