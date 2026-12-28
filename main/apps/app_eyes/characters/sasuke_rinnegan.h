/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sasuke with the Rinnegan: he changes places. One look that takes in everything, and then rest.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// The six tomoe turn under a finger.
inline constexpr bool Turns = true;

// When he looks aside there is no way: he looks there, and with the next picture he looks here. It never stares: a
// stare tears the lids open. So its power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 20;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 2;
inline constexpr float JumpLeast    = 0.005f;
inline constexpr float JumpEach     = 0.0f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float SideFrom     = 0.6f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.5f;
inline constexpr float SideLockTo   = 1.3f;
inline constexpr float TinyJump     = 0.006f;
inline constexpr float TinyFrom     = 2.0f;
inline constexpr float TinyTo       = 5.0f;

// Seldom a blink, whole and quick.
inline constexpr float HoldFrom  = 5.5f;
inline constexpr float HoldTo    = 11.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 85;
inline constexpr int SlowOf      = 0;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 20;
inline constexpr float LongTo    = 18.0f;
inline constexpr int LongTwiceOf = 1000;

// At first nothing. The lids do not move.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 4.5f, false}, {0.00f, 0.00f, 4.5f, false}, {0.00f, 0.00f, 4.5f, false}, {0.00f, 0.00f, 4.5f, false}};
inline constexpr float CastHoldFrom = 0.1f;
inline constexpr float CastHoldTo   = 0.3f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// Then he is somewhere else with the next picture, and with another one back in front of you: a look aside without a
// way.
inline constexpr float TapWaitFrom = 0.4f;
inline constexpr float TapWaitTo   = 0.6f;
inline constexpr int BlinkBefore   = 0;
inline constexpr int AsideBefore   = 4;

// Weak shaking does not move him. In a hard one he stands somewhere else at each blow, and is still there each time.
// clang-format off
inline constexpr Event Events[] = {
    // He has the powers of an ordinary Rinnegan too. The change of places is no effect yet.
    {On::Tap,             Does::Power, {{"RingPush"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on
inline constexpr float LockFrom    = 0.45f;
inline constexpr float LockTo      = 0.8f;
inline constexpr float FightNear   = 0.9f;
inline constexpr float EmberNarrow = 0.0f;

}  // namespace eyes::feel
