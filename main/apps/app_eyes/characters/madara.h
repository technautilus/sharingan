/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Madara with the eyes of his brother: he looks down on you, and enjoys a fight.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Long, slow looks. When he stares, it is from pleasure.
inline constexpr int GlanceOf = 10;
inline constexpr int AwayOf   = 14;
inline constexpr int StareOf  = 16;

// Few, slow blinks.
inline constexpr float LidShut   = 0.12f;
inline constexpr float LidOpen   = 0.38f;
inline constexpr float HoldFrom  = 4.2f;
inline constexpr float HoldTo    = 8.5f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 0;
inline constexpr int SlowOf      = 55;
inline constexpr int HalfOf      = 6;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 28;
inline constexpr float LongTo    = 14.0f;
inline constexpr int LongTwiceOf = 1000;
// He looks down on you: the upper lid is half lowered. After his power it stays up for a moment and sinks again.
inline constexpr float Droop     = 0.35f;
inline constexpr float AlertTime = 3.0f;

// He takes his time.
inline constexpr float JumpLeast    = 0.05f;
inline constexpr float JumpEach     = 0.075f;
inline constexpr float BlinkDip     = 0.3f;
inline constexpr float SideLockFrom = 1.0f;
inline constexpr float SideLockTo   = 2.2f;
inline constexpr float TinyJump     = 0.01f;
inline constexpr float AwayFrom     = 1.4f;
inline constexpr float AwayTo       = 2.4f;

// The stare: the lids do not fly up, they rise slowly, and the whole eye comes heavily towards you.
inline constexpr float SnapPace   = 4.0f;
inline constexpr float StareFrom  = 1.6f;
inline constexpr float StareTo    = 2.4f;
inline constexpr float StareNear  = 0.09f;
inline constexpr float StareTight = 0.0f;
inline constexpr float SettlePace = 3.5f;

// The power: the lids rise nearly every time.
inline constexpr Power Powers[] = {
    {0.85f, 0.00f, 2.6f, false}, {0.85f, 0.00f, 2.6f, false}, {0.85f, 0.00f, 2.6f, false}, {0.85f, 0.00f, 2.6f, false}};
inline constexpr float CastHoldFrom = 0.7f;
inline constexpr float CastHoldTo   = 1.1f;
inline constexpr int OpenOf         = 88;
inline constexpr int StillOf        = 12;
inline constexpr float OpenLeast    = 0.8f;
// First nothing: he measures you from under the lid that hangs. Then it rises. One blow has to be enough: nothing
// follows.
inline constexpr float TapWaitFrom = 0.5f;
inline constexpr float TapWaitTo   = 0.9f;
inline constexpr int BlinkBefore   = 0;
inline constexpr int AsideBefore   = 0;
inline constexpr int FollowOf      = 0;

// Weak shaking leaves him cold: he blinks once when it is over. In a hard one he strikes heavily, and glows with
// pleasure for a long time after it.
// clang-format off
inline constexpr Event Events[] = {
    // The glow is his Susanoo.
    {On::Tap,             Does::Power, {{"Glow", 4}, {"Turn"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::Fight},
    {On::AfterShakeHard,  Does::Glare},
};
// clang-format on
inline constexpr float LockFrom    = 0.24f;
inline constexpr float LockTo      = 0.5f;
inline constexpr float FightNear   = 0.85f;
inline constexpr float GlarePace   = 4.0f;
inline constexpr float GlareFrom   = 2.2f;
inline constexpr float GlareTo     = 3.4f;
inline constexpr float GlareGlow   = 1.0f;

}  // namespace eyes::feel
