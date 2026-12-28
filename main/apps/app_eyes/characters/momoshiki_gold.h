/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Momoshiki after he has swallowed Kinshiki: he gives back, and more than he got.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// The rings are the same all around, so nobody could see them turn. A finger does nothing to him. When it has gone, he
// answers it.
inline constexpr bool Turns       = false;

// He looks down on you for long. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf    = 4;
inline constexpr int AwayOf      = 0;
inline constexpr int StareOf     = 0;
inline constexpr int EmberOf     = 8;
inline constexpr float EmberFrom = 0.8f;
inline constexpr float EmberTo   = 1.0f;
inline constexpr float TinyJump  = 0.004f;
inline constexpr float TinyFrom  = 3.0f;
inline constexpr float TinyTo    = 8.0f;

// As few blinks as an eye may have, and heavy ones.
inline constexpr float LidShut  = 0.15f;
inline constexpr float LidOpen  = 0.45f;
inline constexpr float HoldFrom = 13.0f;
inline constexpr float HoldTo   = 24.0f;
// He looks down on you: the upper lid is a little lower than that of the red eye. A tap does not startle him, and his
// power is no effort: it stays there.
inline constexpr float Droop       = 0.12f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 0;
inline constexpr int SlowOf      = 40;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 30;
inline constexpr float LongTo    = 34.0f;
inline constexpr int LongTwiceOf = 1000;

// A tap: the answer comes at once, without a look before it, and in one stroke.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 4.5f, false}, {0.00f, 0.00f, 4.5f, false}, {0.00f, 0.00f, 4.5f, false}, {0.00f, 0.00f, 4.5f, false}};
inline constexpr float CastHoldFrom = 0.0f;
inline constexpr float CastHoldTo   = 0.05f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.0f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// Nothing comes before it and nothing after it. A palm does not tire.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;
inline constexpr int FollowOf        = 0;

// He takes no notice of the shaking, and then looks at you for long. When it is hard he gives each blow back: his rings
// are pushed out with it.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"RingPush", 5}, {"Glow"}}},
    {On::Finger,          Does::Nothing},
    {On::AfterFinger,     Does::Power},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Gaze},
};
// clang-format on
inline constexpr float BlowTight   = -0.12f;
inline constexpr float AfterFrom   = 4.0f;
inline constexpr float AfterTo     = 7.0f;
inline constexpr float EmberNarrow = 0.3f;


}  // namespace eyes::feel
