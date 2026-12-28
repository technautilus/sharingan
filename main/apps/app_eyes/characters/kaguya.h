/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Kaguya: the third eye of somebody who is not human. It does not look at you, it shines on you.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// Her pattern turns under a finger. It has tomoe on its rings, so one sees it.
inline constexpr bool Turns = true;

// Her look rests over you, up in the sky. Now and then it glides down to you, stays for long, and glides back. It never
// stares: a stare tears the lids open. So its power comes at a tap, and by itself it only glows.
inline constexpr float HomeY        = -0.8f;
inline constexpr int GlanceOf       = 30;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 12;
inline constexpr float SideLockFrom = 4.0f;
inline constexpr float SideLockTo   = 8.0f;

// No human blink: the lids go down and come up slowly, both in the same time.
inline constexpr float LidShut     = 0.8f;
inline constexpr float LidHeld     = 0.12f;
inline constexpr float LidOpen     = 0.8f;
inline constexpr float HoldFrom    = 10.0f;
inline constexpr float HoldTo      = 18.0f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.05f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 15;
inline constexpr float LongTo      = 28.0f;
inline constexpr int LongTwiceOf   = 1000;

// The look glides, and is quite still when it is there.
inline constexpr float JumpLeast = 0.3f;
inline constexpr float JumpEach  = 0.5f;
inline constexpr float BlinkDip  = 0.0f;
inline constexpr float TinyJump  = 0.0f;

// A tap: for a while nothing happens. The lids take no part, and the light comes and goes slowly.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 1.8f, false}, {0.00f, 0.00f, 1.8f, false}, {0.00f, 0.00f, 1.8f, false}, {0.00f, 0.00f, 1.8f, false}};
inline constexpr float CastHoldFrom = 0.1f;
inline constexpr float CastHoldTo   = 0.3f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// Her look comes down slowly, and the lids take no part, not after it either.
inline constexpr float TapWaitFrom   = 0.8f;
inline constexpr float TapWaitTo     = 1.4f;
inline constexpr float TapComes      = 0.9f;
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// She does not notice it. When it is over she looks at you for long, and then away again.
// clang-format off
inline constexpr Event Events[] = {
    // The light of the Infinite Tsukuyomi.
    {On::Tap,             Does::Power, {{"Glow"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Gaze},
};
// clang-format on
inline constexpr float AfterFrom  = 3.0f;
inline constexpr float AfterTo    = 5.0f;

// She glows by herself for long.
inline constexpr float EmberHeldFrom = 3.0f;
inline constexpr float EmberHeldTo   = 5.0f;
inline constexpr float EmberNarrow   = 0.0f;

}  // namespace eyes::feel
