/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Shin: obsessed with a name that is not his. He looks at the places that he has marked, one after the other.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// From place to place, always with short stops. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 58;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 6;
inline constexpr float SideFrom     = 0.35f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.18f;
inline constexpr float SideLockTo   = 0.4f;
inline constexpr float JumpLeast    = 0.02f;
inline constexpr float JumpEach     = 0.02f;
inline constexpr float BlinkDip     = 0.0f;

// Quick blinks, seldom.
inline constexpr float HoldFrom  = 2.2f;
inline constexpr float HoldTo    = 5.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 85;
inline constexpr int SlowOf      = 0;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 12;
inline constexpr int LongTwiceOf = 1000;

// He marks the place of a tap: all the way there, and back to you.
inline constexpr float TapLook = 1.0f;
// The lids stay where they are, and the jerk is there at once.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 8.0f, false}, {0.00f, 0.00f, 8.0f, false}, {0.00f, 0.00f, 8.0f, false}, {0.00f, 0.00f, 8.0f, false}};
inline constexpr float CastHoldFrom = 0.15f;
inline constexpr float CastHoldTo   = 0.35f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;

// He fights with hard, short jerks, and glares after it.
// clang-format off
inline constexpr Event Events[] = {
    // The pattern is pulled apart and is back, as if somebody else had pulled at it. No whole turn.
    {On::Tap,        Does::Power, {{"Afterimage", 5}, {"Glow"}}},
    {On::ShakeLight, Does::Fight},
};
// clang-format on
inline constexpr float LockFrom    = 0.03f;
inline constexpr float LockTo      = 0.09f;
inline constexpr float FightNear   = 0.4f;
inline constexpr float GlarePace   = 14.0f;
inline constexpr float EmberNarrow = 0.7f;

}  // namespace eyes::feel
