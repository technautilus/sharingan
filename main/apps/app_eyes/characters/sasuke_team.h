/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Sasuke in his team, for the eye with two tomoe: alert, and new to his eye. He watches you and learns.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Short looks aside, always back to you.
inline constexpr int GlanceOf = 40;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 8;
inline constexpr int EmberOf  = 5;

// Quick blinks, and none while he watches: then one or two.
inline constexpr float HoldFrom = 1.8f;
inline constexpr float HoldTo   = 4.0f;
inline constexpr int TwiceOf    = 14;
inline constexpr int QuickOf    = 60;
inline constexpr int SlowOf     = 0;
inline constexpr int HalfOf     = 0;
inline constexpr int BriefOf    = 8;
inline constexpr int LongOf     = 28;
inline constexpr float LongTo   = 7.5f;

// He is there at once, and back at once.
inline constexpr float JumpLeast    = 0.025f;
inline constexpr float JumpEach     = 0.032f;
inline constexpr float PauseFrom    = 0.12f;
inline constexpr float PauseTo      = 0.3f;
inline constexpr float SideFrom     = 0.35f;
inline constexpr float SideTo       = 0.8f;
inline constexpr float SideLockFrom = 0.22f;
inline constexpr float SideLockTo   = 0.6f;

// A tap: a short, sharp look to the place that was touched, one at you, and then the answer.
inline constexpr float TapLook      = 0.8f;
inline constexpr float CastHoldFrom = 0.2f;
inline constexpr float CastHoldTo   = 0.45f;
// He does not blink while he watches.
inline constexpr int BlinkBefore = 0;
inline constexpr int OpenOf      = 35;
inline constexpr int StillOf     = 30;

// He fights with quick jumps, one for each blow. Then he blinks once and watches you again.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Turn", 3}, {"Glow"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Blink},
};
// clang-format on
inline constexpr float FightFrom  = 0.10f;
inline constexpr float LockFrom   = 0.07f;
inline constexpr float LockTo     = 0.22f;
inline constexpr float FightNear  = 0.60f;


}  // namespace eyes::feel
