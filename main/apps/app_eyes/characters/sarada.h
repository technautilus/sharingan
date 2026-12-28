/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sarada: awake and direct. What she feels comes first, and then she stands firm.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Now and then a short look aside while she thinks. Seldom the lids fly open and the pattern draws together: that is
// how this eye wakes.
inline constexpr int GlanceOf       = 24;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 8;
inline constexpr int EmberOf        = 6;
inline constexpr float SideFrom     = 0.3f;
inline constexpr float SideTo       = 0.65f;
inline constexpr float SideLockFrom = 0.25f;
inline constexpr float SideLockTo   = 0.6f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.08f;

// Ordinary, rather quick blinks.
inline constexpr float HoldFrom = 2.0f;
inline constexpr float HoldTo   = 4.6f;
inline constexpr int TwiceOf    = 25;
inline constexpr int QuickOf    = 35;
inline constexpr int SlowOf     = 0;
inline constexpr int HalfOf     = 4;
inline constexpr int BriefOf    = 10;
inline constexpr int LongOf     = 5;

// A tap touches her: the lids go up, and strain while she uses her power. It wears her out.
inline constexpr Power Powers[] = {
    {0.80f, 0.45f, 5.5f, true}, {0.80f, 0.45f, 5.5f, true}, {0.80f, 0.45f, 5.5f, true}, {0.80f, 0.45f, 5.5f, true}};
inline constexpr float CastHoldFrom = 0.5f;
inline constexpr float CastHoldTo   = 0.9f;
// The lids go up first: no blink and no look aside before it.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;
inline constexpr int OpenOf      = 100;
inline constexpr int StillOf     = 0;
inline constexpr float OpenLeast = 0.7f;

// She fights with all she has and finds you again after nearly every jump. No glare.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Turn", 5}, {"Glow"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Blink},
};
// clang-format on
inline constexpr float LockFrom    = 0.06f;
inline constexpr float LockTo      = 0.18f;
inline constexpr float FightNear   = 0.7f;
inline constexpr int FightHome     = 45;
inline constexpr float EmberNarrow = 0.0f;


}  // namespace eyes::feel
