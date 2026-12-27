/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: a ruler whom nobody may see, after Imu in One Piece. It sits still and is in no hurry. Its
// lids are heavy: they sink slowly, and stay shut a little longer than they must. It hardly ever looks aside, slowly
// for an eye, and nothing startles it. What it does by itself is to glow, long and often. It says what it changes, and
// all else is the character of its pack, which is hawk.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 20;
inline constexpr int AwayOf   = 6;  // Seldom: it only looks through you.
inline constexpr int EmberOf  = 44;

// A blink is slow and heavy, and never quick.
inline constexpr float LidShut     = 0.13f;
inline constexpr float LidHeld     = 0.07f;
inline constexpr float LidOpen     = 0.30f;
inline constexpr float HoldFrom    = 6.0f;
inline constexpr float HoldTo      = 15.0f;
inline constexpr float BlinkVaries = 0.18f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 45;
inline constexpr float SlowFrom    = 1.25f;
inline constexpr float SlowTo      = 1.90f;
inline constexpr int HalfOf        = 14;
inline constexpr int BriefOf       = 5;

// The lids and the look take their time.
inline constexpr float LidPace      = 14.0f;
inline constexpr float SettlePace   = 6.0f;
inline constexpr float JumpLeast    = 0.040f;
inline constexpr float JumpEach     = 0.090f;
inline constexpr float SideLockFrom = 0.60f;
inline constexpr float SideLockTo   = 2.20f;

// The light in the dark: often, long, and more of it.
inline constexpr float EmberEvery    = 9.0f;
inline constexpr float EmberFrom     = 0.25f;
inline constexpr float EmberTo       = 0.85f;
inline constexpr float EmberHeldFrom = 2.0f;
inline constexpr float EmberHeldTo   = 5.5f;
inline constexpr float EmberNarrow   = 0.45f;

}  // namespace eyes::feel
