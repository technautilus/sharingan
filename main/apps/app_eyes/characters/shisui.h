/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Shisui the Teleporter: open and steady, and faster than all others. His power gives no warning.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// It never stares: a stare tears the lids open. So its power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf = 24;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;

// Ordinary, soft blinks.
inline constexpr float LidShut  = 0.1f;
inline constexpr float LidOpen  = 0.28f;
inline constexpr float HoldFrom = 2.6f;
inline constexpr float HoldTo   = 6.0f;
inline constexpr int TwiceOf    = 30;
inline constexpr int QuickOf    = 0;
inline constexpr int SlowOf     = 10;
inline constexpr int HalfOf     = 0;
inline constexpr int BriefOf    = 8;

// A look aside is there and back before you have seen it.
inline constexpr float JumpLeast    = 0.017f;
inline constexpr float JumpEach     = 0.01f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float SideFrom     = 0.75f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.04f;
inline constexpr float SideLockTo   = 0.1f;

// Kotoamatsukami: no stare, and a turn so slow that you notice it when it is over. One soft blink comes first every
// time, as the sign that the tap was taken, and the turn begins behind it.
inline constexpr int BlinkBefore = 4;
inline constexpr int AsideBefore = 0;
inline constexpr Power Powers[]  = {
    {0.00f, 0.00f, 0.9f, false}, {0.00f, 0.00f, 0.9f, false}, {0.00f, 0.00f, 0.9f, false}, {0.00f, 0.00f, 0.9f, false}};
inline constexpr float CastHoldFrom = 0.0f;
inline constexpr float CastHoldTo   = 0.05f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;

// He follows every blow, and is back on you when it ends. No glare.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Turn", 6}, {"Afterimage"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Blink},
};
// clang-format on
inline constexpr float FightFrom  = 0.1f;
inline constexpr float LockFrom   = 0.04f;
inline constexpr float LockTo     = 0.12f;
inline constexpr float FightNear  = 0.7f;


}  // namespace eyes::feel
