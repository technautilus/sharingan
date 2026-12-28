/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Kakashi, for the eye that he shares with Obito: distant and in no hurry. That his lids stand half down is a matter of
// the shape of the eye (styles/), and not said here.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// He loses interest, slowly, and takes his time to come back. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 10;
inline constexpr int AwayOf         = 34;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 5;
inline constexpr float AwayFrom     = 1.6f;
inline constexpr float AwayTo       = 2.6f;
inline constexpr float AwayHeldFrom = 1.4f;
inline constexpr float AwayHeldTo   = 3.2f;

// Slow blinks, some of them only half.
inline constexpr float LidShut   = 0.13f;
inline constexpr float LidOpen   = 0.36f;
inline constexpr float HoldFrom  = 3.2f;
inline constexpr float HoldTo    = 7.5f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 0;
inline constexpr int SlowOf      = 45;
inline constexpr int HalfOf      = 35;
inline constexpr float HalfFrom  = 0.35f;
inline constexpr float HalfTo    = 0.65f;
inline constexpr int BriefOf     = 4;
inline constexpr int LongOf      = 22;
inline constexpr float LongTo    = 12.0f;
inline constexpr int LongTwiceOf = 1000;

// Slow looks.
inline constexpr float JumpLeast    = 0.045f;
inline constexpr float JumpEach     = 0.06f;
inline constexpr float SideLockFrom = 1.0f;
inline constexpr float SideLockTo   = 2.2f;
inline constexpr float TinyJump     = 0.018f;

// In no hurry with his power either. It tires him.
inline constexpr Power Powers[] = {
    {0.10f, 0.00f, 3.6f, true}, {0.10f, 0.00f, 3.6f, true}, {0.10f, 0.00f, 3.6f, true}, {0.10f, 0.00f, 3.6f, true}};
inline constexpr float CastHoldFrom = 0.6f;
inline constexpr float CastHoldTo   = 1.1f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.05f;
inline constexpr float StillHold    = 1.0f;
// Nothing comes before it, and a blink ends it every time.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 3;
inline constexpr int FollowOf        = 0;
// His upper lid hangs half down, and stays so at a tap and while he uses his power.
inline constexpr float Droop       = 0.4f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
inline constexpr float LidPace     = 12.0f;

// The blows pass through him, the hard ones too.
// clang-format off
inline constexpr Event Events[] = {
    // In place of Kamui, which no effect can show yet: what is there and not there, and the turn.
    {On::Tap,             Does::Power, {{"Afterimage", 2}, {"Turn"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
};
// clang-format on
// Hard blows pass through him: with each the pattern draws in a little and is back, and the look stays where it is.
inline constexpr float BlowTight = 0.11f;

}  // namespace eyes::feel
