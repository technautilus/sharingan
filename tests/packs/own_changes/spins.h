/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It names a change that lives by its turn, and does not turn. So it does not get it.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns      = false;
inline constexpr Named Changes[] = {{"Rings"}};

}  // namespace eyes::feel
