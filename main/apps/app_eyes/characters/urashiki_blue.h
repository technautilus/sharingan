/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Urashiki when it becomes serious: he waits, because he already knows what you will do.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// The rings are the same all around, so nobody could see them turn. He looks at the finger, and is there at once.
inline constexpr bool Turns        = false;
inline constexpr float FingerPace  = 40.0f;
inline constexpr float FingerFar   = 1.0f;

// Fewer looks than with the red eye, and he is not bored. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 18;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 5;
inline constexpr float SideFrom     = 0.35f;
inline constexpr float SideTo       = 0.9f;
inline constexpr float SideLockFrom = 0.25f;
inline constexpr float SideLockTo   = 0.7f;
inline constexpr float JumpEach     = 0.03f;

// Uneven blinks, a few of them only half.
inline constexpr float BlinkVaries = 0.25f;
inline constexpr float HoldFrom    = 3.2f;
inline constexpr float HoldTo      = 7.5f;
inline constexpr int TwiceOf       = 20;
inline constexpr int QuickOf       = 25;
inline constexpr int SlowOf        = 12;
inline constexpr int HalfOf        = 14;
inline constexpr int BriefOf       = 6;
inline constexpr int LongOf        = 16;

// He lets a tap happen, and only then answers.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 3.6f, false}, {0.00f, 0.00f, 3.6f, false}, {0.00f, 0.00f, 3.6f, false}, {0.00f, 0.00f, 3.6f, false}};
inline constexpr float CastHoldFrom = 0.0f;
inline constexpr float CastHoldTo   = 0.1f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float TapWaitFrom  = 1.0f;
inline constexpr float TapWaitTo    = 1.5f;
inline constexpr int BlinkBefore    = 0;
inline constexpr int AsideBefore    = 0;

// Weak shaking: he waits. In a hard one he fights, and blinks once when it is over.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"RingPush", 3}, {"Glow"}}},
    {On::Finger,          Does::Look},
    {On::AfterFinger,     Does::Blink},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on
inline constexpr float FightNear   = 0.9f;
inline constexpr float EmberNarrow = 0.0f;


}  // namespace eyes::feel
