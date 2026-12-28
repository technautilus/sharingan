/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// It looks past you, a finger is nothing to it, and after a tap its look comes to you when it likes.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr bool Turns         = false;
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,    Does::Power, {{"Glow"}}},
    {On::Finger, Does::Nothing},
};
// clang-format on
inline constexpr float HomeX        = 0.6f;
inline constexpr float HomeY        = -0.4f;
inline constexpr int GlanceOf       = 25;
inline constexpr int AwayOf         = 0;
inline constexpr float SideLockFrom = 2.0f;
inline constexpr float SideLockTo   = 3.0f;
inline constexpr float TapWaitFrom  = 0.6f;
inline constexpr float TapWaitTo    = 0.6f;
inline constexpr float TapComes     = 0.6f;
inline constexpr int BlinkBefore    = 0;
inline constexpr int AsideBefore    = 0;

}  // namespace eyes::feel
