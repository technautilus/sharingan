/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Momoshiki: he takes. This eye is in the palm of his hand, and swallows what is thrown at it.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// The rings are the same all around, so nobody could see them turn. What touches him he takes: under a finger they draw
// in, and nothing else moves.
inline constexpr bool Turns        = false;
inline constexpr float FingerTight = 0.1f;

// It looks straight ahead, and measures you for a long time. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf   = 2;
inline constexpr int AwayOf     = 0;
inline constexpr int StareOf    = 0;
inline constexpr int EmberOf    = 4;
inline constexpr float TinyJump = 0.004f;
inline constexpr float TinyFrom = 3.0f;
inline constexpr float TinyTo   = 8.0f;

// As few blinks as an eye may have: a palm does not tire.
inline constexpr float LidShut   = 0.13f;
inline constexpr float LidOpen   = 0.35f;
inline constexpr float HoldFrom  = 12.0f;
inline constexpr float HoldTo    = 22.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 0;
inline constexpr int SlowOf      = 10;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 30;
inline constexpr float LongTo    = 32.0f;
inline constexpr int LongTwiceOf = 1000;

// A tap: the rings draw in as far as they can and stay so. Only then the light comes, slowly.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 2.6f, false}, {0.00f, 0.00f, 2.6f, false}, {0.00f, 0.00f, 2.6f, false}, {0.00f, 0.00f, 2.6f, false}};
inline constexpr float CastHoldFrom = 1.3f;
inline constexpr float CastHoldTo   = 1.9f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.1f;
inline constexpr float SettlePace   = 3.0f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// It begins in the moment of the tap. A palm does not tire: no blink before it or after it.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// He takes no notice of weak shaking. When it is hard he takes that too: with each blow his rings draw in a little
// further, and when it is over he glows with all of it.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Glow"}}},
    {On::Finger,          Does::Nothing},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Blink},
    {On::AfterShakeHard,  Does::Glare},
};
// clang-format on
inline constexpr float BlowTight      = 0.10f;
inline constexpr float BlowGathers    = 0.25f;
inline constexpr float GlarePace   = 3.0f;
inline constexpr float GlareFrom   = 1.6f;
inline constexpr float GlareTo     = 2.4f;
inline constexpr float GlareGlow   = 1.0f;
inline constexpr float EmberNarrow = 0.0f;


}  // namespace eyes::feel
