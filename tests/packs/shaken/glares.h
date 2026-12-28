/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Weak shaking does not move it, and it blinks slowly after it. It fights when it is hard, and glares after that.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::ShakeHard,       Does::Fight},
    {On::AfterShakeHard,  Does::Glare},
};
// clang-format on

}  // namespace eyes::feel
