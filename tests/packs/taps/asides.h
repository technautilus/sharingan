/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Each use of its power begins with a look aside, and ends in a blink.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns          = false;
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 4;
inline constexpr int BlinkAfterPower = 3;
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Glow"}}},
};
// clang-format on
// It rests on you for long, and does nothing else: so a blink that ends its power is not one of a rest.
inline constexpr int GlanceOf   = 0;
inline constexpr int AwayOf     = 0;
inline constexpr int StareOf    = 0;
inline constexpr int EmberOf    = 0;
inline constexpr int BriefOf    = 0;
inline constexpr float HoldFrom = 6.0f;
inline constexpr float HoldTo   = 8.0f;

}  // namespace eyes::feel
