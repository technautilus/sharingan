/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sasuke with his brother's eyes: he sees again. Quiet, clear and exact.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Few looks aside. It never stares: a stare tears the lids open. So its power comes at a tap, and by itself it only
// glows.
inline constexpr int GlanceOf = 14;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;

// Few blinks, whole ones, none of them heavy.
inline constexpr float HoldFrom    = 3.8f;
inline constexpr float HoldTo      = 7.5f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.1f;
inline constexpr int QuickOf       = 10;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 22;
inline constexpr float LongTo      = 12.0f;
inline constexpr int LongTwiceOf   = 1000;

// He goes straight to a point and comes straight back, with open lids.
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float SideFrom     = 0.7f;
inline constexpr float SideLockFrom = 0.6f;
inline constexpr float TinyJump     = 0.015f;

// A steady stare before the power. The lids hardly move, and it costs him nothing.
inline constexpr Power Powers[] = {
    {0.10f, 0.00f, 3.4f, false}, {0.10f, 0.00f, 3.4f, false}, {0.10f, 0.00f, 3.4f, false}, {0.10f, 0.00f, 3.4f, false}};
inline constexpr float CastHoldFrom = 0.7f;
inline constexpr float CastHoldTo   = 1.0f;
// No blink and no look aside comes before it.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;
inline constexpr int OpenOf      = 0;
inline constexpr int StillOf     = 100;
inline constexpr float StillMost = 0.05f;
inline constexpr float StillHold = 1.0f;

// Weak shaking does not move him. In a hard one he fights with few, exact jumps. Then he blinks once, and rests.
// clang-format off
inline constexpr Event Events[] = {
    // Two patterns that become one: the pattern is seen twice and closes. The blood of Amaterasu, seldom.
    {On::Tap,             Does::Power, {{"Afterimage", 5}, {"Turn"}, {.effect = "Blood", .closes_of = 8}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on
inline constexpr float LockFrom    = 0.22f;
inline constexpr float LockTo      = 0.50f;
inline constexpr float FightNear   = 0.70f;

}  // namespace eyes::feel
