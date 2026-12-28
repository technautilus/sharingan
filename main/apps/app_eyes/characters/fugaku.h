/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Fugaku: stern and level. He holds back what he can do.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Seldom a look aside, slowly, like somebody who has to keep an eye on many. It never stares: a stare tears the lids
// open. So its power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 13;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 1;
inline constexpr float EmberTo      = 0.5f;
inline constexpr float SideFrom     = 0.6f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 1.0f;
inline constexpr float SideLockTo   = 2.2f;
inline constexpr float JumpLeast    = 0.06f;
inline constexpr float JumpEach     = 0.1f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float TinyJump     = 0.014f;

// Ordinary blinks that close the lids fully.
inline constexpr float LidShut  = 0.1f;
inline constexpr float LidOpen  = 0.25f;
inline constexpr float HoldFrom = 3.0f;
inline constexpr float HoldTo   = 6.5f;
// The upper lid is level and a little low, and nothing moves it: he holds his power back.
inline constexpr float Droop       = 0.08f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 5;
inline constexpr int SlowOf      = 20;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 4;
inline constexpr int LongTwiceOf = 1000;

// He holds it back: nothing moves, the look is firm for a moment, and what comes is short.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 5.5f, false}, {0.00f, 0.00f, 5.5f, false}, {0.00f, 0.00f, 5.5f, false}, {0.00f, 0.00f, 5.5f, false}};
inline constexpr float CastHoldFrom = 0.5f;
inline constexpr float CastHoldTo   = 0.8f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// No blink and no look aside before it, and nothing follows it.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;
inline constexpr int FollowOf    = 0;

// He does not strike back. When it is over he closes the lids once, slowly.
// clang-format off
inline constexpr Event Events[] = {
    // What will happen: the pattern as it is and as it will be. The Wicked Eye very seldom.
    {On::Tap,             Does::Power, {{"Afterimage", 9}, {"Glow"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
};
// clang-format on
inline constexpr float EmberNarrow = 0.0f;

}  // namespace eyes::feel
