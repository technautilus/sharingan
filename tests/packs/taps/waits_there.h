/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It looks to the place of a tap, half as far as it can, and lets you wait there. Its power by itself begins with a
// blink.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns        = true;
inline constexpr float TapLook     = 0.5f;
inline constexpr float TapWaitFrom = 0.5f;
inline constexpr float TapWaitTo   = 0.5f;
inline constexpr int BlinkBefore   = 4;
inline constexpr int AsideBefore   = 0;
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Glow"}}},
};
// clang-format on
inline constexpr int GlanceOf      = 0;
inline constexpr int AwayOf        = 0;
inline constexpr int StareOf       = 0;
inline constexpr int EmberOf       = 0;

}  // namespace eyes::feel
