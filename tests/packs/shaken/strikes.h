/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Nothing moves it. After weak shaking it blinks slowly, and after hard shaking it uses its power: its signature, which
// it hardly ever shows after a tap. It looks at a finger.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Negative"}, {"Glow", 100}}},
    {On::Finger,          Does::Look},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::AfterShakeHard,  Does::Power, {{"Negative"}}},
};
// clang-format on
inline constexpr float CastAgain      = 3.0f;
inline constexpr uint32_t Turns       = 0;

}  // namespace eyes::feel
