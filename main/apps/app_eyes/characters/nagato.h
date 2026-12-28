/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Nagato: weary, and hardly any movement. After his power nothing can come for a while.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Rinnegan: the rings are the same all around, so nobody could see them turn. He looks at the finger, late and
// slowly, and not all the way.
inline constexpr bool Turns       = false;
inline constexpr float FingerPace = 2.2f;
inline constexpr float FingerBack = 1.5f;
inline constexpr float FingerFar  = 0.75f;

// Seldom a look to a place where nothing is, and then for long. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf = 10;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 5;

// Slow, heavy blinks, far apart.
inline constexpr float LidShut   = 0.17f;
inline constexpr float LidHeld   = 0.1f;
inline constexpr float LidOpen   = 0.5f;
inline constexpr float HoldFrom  = 7.0f;
inline constexpr float HoldTo    = 14.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 0;
inline constexpr int SlowOf      = 60;
inline constexpr float SlowFrom  = 1.2f;
inline constexpr float SlowTo    = 1.7f;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 25;
inline constexpr float LongTo    = 22.0f;
inline constexpr int LongTwiceOf = 1000;

// Slow looks, and an eye that is quite still.
inline constexpr float JumpLeast    = 0.07f;
inline constexpr float JumpEach     = 0.11f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float SideFrom     = 0.35f;
inline constexpr float SideTo       = 0.65f;
inline constexpr float SideLockFrom = 3.0f;
inline constexpr float SideLockTo   = 6.0f;
inline constexpr float TinyJump     = 0.006f;
inline constexpr float TinyFrom     = 2.0f;
inline constexpr float TinyTo       = 5.0f;

// Almighty Push: the lids do not move at all. For a while after it a tap finds no power.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 2.8f, false}, {0.00f, 0.00f, 2.8f, false}, {0.00f, 0.00f, 2.8f, false}, {0.00f, 0.00f, 2.8f, false}};
inline constexpr float CastHoldFrom = 0.7f;
inline constexpr float CastHoldTo   = 1.2f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// No blink and no look aside before it, and no second effect after it.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;
inline constexpr int FollowOf    = 0;
inline constexpr float CastAgain = 2.5f;

// He lets it happen, and does not move. After hard shaking he pushes it all away with a single push of the rings.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"RingPush", 5}, {"Glow"}}},
    {On::Finger,          Does::Look},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::AfterShakeHard,  Does::Power, {{"RingPush"}}},
};
// clang-format on

}  // namespace eyes::feel
