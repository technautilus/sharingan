/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What nobody has said anything about: the engine's own answer to shaking.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Disturbed},
    {On::AfterShakeLight, Does::Blink},
};
// clang-format on

}  // namespace eyes::feel
