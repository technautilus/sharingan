/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Nothing moves as in unmoved.h, but it never blinks: only its first blink opens it, and none comes after shaking.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int BlinkOf      = 0;
inline constexpr int BlinkEnds    = 0;
// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Glare},
};
// clang-format on

}  // namespace eyes::feel
