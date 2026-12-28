/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Urashiki: he plays with you, and is bored when you do not play.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// The pattern turns under a finger. It has tomoe on its rings, so one sees it.
inline constexpr bool Turns = true;

// Many short, curious looks. When nobody plays with him he gets bored, and more so the longer that lasts: the lids sink
// and the look goes away. And then he is suddenly close in front of you.
inline constexpr int GlanceOf       = 44;
inline constexpr int AwayOf         = 10;
inline constexpr int AwayMost       = 32;
inline constexpr float BoredAfter   = 120.0f;
inline constexpr int StareOf        = 10;
inline constexpr int EmberOf        = 4;
inline constexpr float SideFrom     = 0.35f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.15f;
inline constexpr float SideLockTo   = 0.6f;
inline constexpr float JumpEach     = 0.03f;
inline constexpr float AwayHeldFrom = 0.8f;
inline constexpr float AwayHeldTo   = 2.4f;
inline constexpr float StareNear    = 0.07f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float StareEvery   = 12.0f;

// Uneven blinks, some of them only half.
inline constexpr float BlinkVaries = 0.3f;
inline constexpr float HoldFrom    = 1.2f;
inline constexpr float HoldTo      = 3.4f;
inline constexpr int TwiceOf       = 8;
inline constexpr int QuickOf       = 28;
inline constexpr int SlowOf        = 12;
inline constexpr int HalfOf        = 30;
inline constexpr int BriefOf       = 18;
inline constexpr int LongOf        = 4;

// He likes a tap: the lids go up, and he is close in front of you.
inline constexpr Power Powers[] = {
    {0.80f, 0.00f, 5.5f, false}, {0.80f, 0.00f, 5.5f, false}, {0.80f, 0.00f, 5.5f, false}, {0.80f, 0.00f, 5.5f, false}};
inline constexpr float CastHoldFrom = 0.35f;
inline constexpr float CastHoldTo   = 0.7f;
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.7f;
// First a short look aside, to tease you.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 4;

// Shaking is a game: light, wide jumps, from the weakest on. No glare, he had fun.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"RingPush", 2}, {"Glow"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Blink},
};
// clang-format on
inline constexpr float FightFrom   = 0.1f;
inline constexpr float LockFrom    = 0.12f;
inline constexpr float LockTo      = 0.3f;
inline constexpr float FightNear   = 1.0f;
inline constexpr float EmberNarrow = 0.0f;


}  // namespace eyes::feel
