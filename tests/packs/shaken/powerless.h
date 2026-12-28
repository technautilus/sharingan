/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// It would use its power when the shaking is over, and has none: so it blinks.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Look},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Power},
};
// clang-format on

}  // namespace eyes::feel
