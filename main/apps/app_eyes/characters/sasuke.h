/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sasuke between the death of his brother and the brother's eyes: a cold anger, which is in the stare and not in haste.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// He rests on you only briefly, looks aside for a moment and is back, as if he searched for somebody. It never stares:
// a stare tears the lids open. So its power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 34;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 6;
inline constexpr float SideFrom     = 0.5f;
inline constexpr float SideTo       = 0.85f;
inline constexpr float SideLockFrom = 0.15f;
inline constexpr float SideLockTo   = 0.4f;

// Many quick blinks, none that is soft or half.
inline constexpr float HoldFrom = 1.7f;
inline constexpr float HoldTo   = 4.0f;
// His lids are a little lower than those of his brother. At a tap they narrow from there and do not go up first.
inline constexpr float Droop       = 0.06f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
inline constexpr float AlertTime   = 0.0f;
inline constexpr int TwiceOf     = 40;
inline constexpr int QuickOf     = 45;
inline constexpr int SlowOf      = 6;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 10;
inline constexpr int LongOf      = 6;

// He takes a tap as an attack: the lids narrow at once, and he holds you with them before anything else comes.
inline constexpr Power Powers[] = {
    {0.30f, 0.00f, 5.2f, false}, {0.30f, 0.00f, 5.2f, false}, {0.30f, 0.00f, 5.2f, false}, {0.30f, 0.00f, 5.2f, false}};
inline constexpr float CastHoldFrom = 0.8f;
inline constexpr float CastHoldTo   = 1.2f;
// Without a pause: no blink and no look aside before it. After it he shuts the eye, every time.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 3;
inline constexpr int OpenOf          = 0;
inline constexpr int StillOf         = 0;
inline constexpr float NarrowWeak    = 0.9f;
inline constexpr float NarrowStrong  = 0.9f;
inline constexpr float NarrowLeast   = 0.85f;

// Weak shaking does not take his look from you. In a hard one he fights with short, hard jumps, and glares for long
// after it, with little light.
// clang-format off
inline constexpr Event Events[] = {
    // Amaterasu: blood, every second time. His illusions are a turn.
    {On::Tap,        Does::Power, {{.effect = "Blood", .closes_of = 2}, {"Turn"}}},
    {On::ShakeLight, Does::Unmoved},
    {On::ShakeHard,  Does::Fight},
};
// clang-format on
inline constexpr float LockFrom    = 0.05f;
inline constexpr float LockTo      = 0.16f;
inline constexpr float FightNear   = 0.6f;
inline constexpr float GlarePace   = 12.0f;
inline constexpr float GlareFrom   = 3.0f;
inline constexpr float GlareTo     = 4.5f;
inline constexpr float GlareGlow   = 0.3f;
inline constexpr float EmberNarrow = 0.8f;

}  // namespace eyes::feel
