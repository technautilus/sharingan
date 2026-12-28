/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Weak shaking rocks it to sleep, hard shaking wakes it and it fights. Then it sleeps.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

// clang-format off
inline constexpr Event Events[] = {
    {On::ShakeLight,      Does::Rocked},
    {On::AfterShakeLight, Does::Sleep},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on

}  // namespace eyes::feel
