/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A finger does nothing to it, and when it has gone the eye uses its power.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns       = false;
inline constexpr Finger OnFinger  = Finger::Nothing;
inline constexpr bool FingerCasts = true;

}  // namespace eyes::feel
