/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The finger pushes its iris along, which comes back fast, and then it blinks.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns        = false;
inline constexpr Finger OnFinger   = Finger::Push;
inline constexpr float FingerPace  = 40.0f;
inline constexpr float FingerBack  = 20.0f;
inline constexpr float FingerFar   = 1.0f;
inline constexpr bool FingerBlinks = true;

}  // namespace eyes::feel
