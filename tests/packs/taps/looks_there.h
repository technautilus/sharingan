/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It looks to the place of a tap, for a moment. A use of its power without one begins with a look aside.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns       = false;
inline constexpr Finger OnFinger  = Finger::Nothing;
inline constexpr float TapLook    = 0.8f;
inline constexpr int BlinkBefore  = 0;
inline constexpr int AsideBefore  = 4;
inline constexpr Listed Effects[] = {{"Glow"}};
inline constexpr int GlanceOf     = 0;
inline constexpr int AwayOf       = 0;
inline constexpr int StareOf      = 0;
inline constexpr int EmberOf      = 0;

}  // namespace eyes::feel
