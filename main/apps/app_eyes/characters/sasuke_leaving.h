/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sasuke when he leaves, for the eye with three tomoe: angry and sure. He looks at you hard, and his answer is there at
// once.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Few looks aside. It never stares: a stare tears the lids open. So its power comes at a tap, and by itself it only
// glows.
inline constexpr int GlanceOf = 16;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 10;

// Quick, whole blinks.
inline constexpr float HoldFrom = 2.6f;
inline constexpr float HoldTo   = 6.0f;
// His upper lid is a little low. A tap is no surprise: it stays there, and the lids narrow for the turn.
inline constexpr float Droop       = 0.08f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
inline constexpr float AlertTime   = 0.0f;
inline constexpr int TwiceOf     = 40;
inline constexpr int QuickOf     = 55;
inline constexpr int SlowOf      = 0;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 6;
inline constexpr int LongOf      = 22;

// A look aside goes far, fast and exactly.
inline constexpr float JumpEach     = 0.026f;
inline constexpr float SideFrom     = 0.8f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.3f;
inline constexpr float SideLockTo   = 0.7f;
inline constexpr float TinyJump     = 0.015f;

// A tap: no surprise. The lids narrow, and the turn is there and fast.
inline constexpr Power Powers[] = {
    {0.35f, 0.00f, 7.0f, false}, {0.35f, 0.00f, 7.0f, false}, {0.35f, 0.00f, 7.0f, false}, {0.35f, 0.00f, 7.0f, false}};
inline constexpr float CastHoldFrom = 0.05f;
inline constexpr float CastHoldTo   = 0.25f;
// It begins at once: no blink and no look aside before it.
inline constexpr int BlinkBefore    = 0;
inline constexpr int AsideBefore    = 0;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 15;
inline constexpr float NarrowWeak   = 0.95f;
inline constexpr float NarrowStrong = 0.8f;
inline constexpr float NarrowLeast  = 0.75f;

// He strikes back with far, hard jumps, and then glares: fast, bright and short.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Turn", 4}, {"Afterimage"}, {"Glow"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Glare},
};
// clang-format on
inline constexpr float FightFrom  = 0.12f;
inline constexpr float LockFrom   = 0.05f;
inline constexpr float LockTo     = 0.18f;
inline constexpr float FightNear  = 0.9f;
inline constexpr float GlarePace  = 16.0f;
inline constexpr float GlareFrom  = 1.0f;
inline constexpr float GlareTo    = 1.6f;
inline constexpr float GlareGlow  = 0.8f;

// When he glows by himself, his lids narrow.
inline constexpr float EmberNarrow = 0.8f;


}  // namespace eyes::feel
