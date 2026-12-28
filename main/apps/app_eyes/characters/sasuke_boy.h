/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sasuke as a boy, for the eye with one tomoe: frightened. His look goes everywhere, he blinks fast, and a tap
// startles him.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// He looks to all sides, and never for long.
inline constexpr int GlanceOf = 55;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 6;
inline constexpr int EmberOf  = 4;

// Fast blinks, often two in a row.
inline constexpr float LidShut   = 0.07f;
inline constexpr float LidOpen   = 0.15f;
inline constexpr float HoldFrom  = 1.0f;
inline constexpr float HoldTo    = 2.6f;
inline constexpr int TwiceOf     = 3;
inline constexpr int QuickOf     = 55;
inline constexpr int SlowOf      = 0;
inline constexpr int HalfOf      = 8;
inline constexpr int BriefOf     = 30;
inline constexpr float BriefFrom = 0.4f;
inline constexpr int LongOf      = 0;

// Quick jumps, short stops, and a look that is never still.
inline constexpr float JumpEach     = 0.03f;
inline constexpr float PauseFrom    = 0.1f;
inline constexpr float PauseTo      = 0.25f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.18f;
inline constexpr float SideLockTo   = 0.5f;
inline constexpr float TinyJump     = 0.07f;
inline constexpr float TinyFrom     = 0.2f;
inline constexpr float TinyTo       = 0.7f;

// A tap: the lids fly up, nearly every time and nearly all the way.
inline constexpr float SnapPace  = 110.0f;
inline constexpr int OpenOf      = 85;
inline constexpr int StillOf     = 5;
inline constexpr float OpenLeast = 0.7f;
// No blink and no look aside before it: he starts at once.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;

// He starts at the weakest shaking, looks for what it was, and does not glare. When it is hard he gets dizzy: his look
// goes round and round until he blinks it away. No spiral: his tomoe stays to be seen. He stays awake for long.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Turn", 3}, {"Glow"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::Dizzy},
};
// clang-format on
inline constexpr Sign Daze         = Sign::None;
inline constexpr float FightFrom  = 0.08f;
inline constexpr float FightUntil = 0.05f;
inline constexpr float LockFrom   = 0.06f;
inline constexpr float LockTo     = 0.16f;
inline constexpr float FightNear  = 0.8f;

// The weakest eye of the clan: a faint glow.
inline constexpr float EmberFrom = 0.25f;
inline constexpr float EmberTo   = 0.4f;


}  // namespace eyes::feel
