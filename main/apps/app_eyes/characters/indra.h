/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Indra: alone. He looks past you for a long time, and at you only for as long as he needs.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// He looks past you again and again, and for long. No eye may do that for more than half of its time. It never stares:
// a stare tears the lids open. So its power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 50;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 3;
inline constexpr float SideFrom     = 0.6f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 3.0f;
inline constexpr float SideLockTo   = 5.5f;

// His look goes in one straight movement, without hurry, and stops exactly.
inline constexpr float JumpLeast = 0.05f;
inline constexpr float JumpEach  = 0.1f;
inline constexpr float BlinkDip  = 0.0f;
inline constexpr float TinyJump  = 0.008f;

// Few blinks, and all of one kind. Only the pauses between them differ.
inline constexpr float BlinkVaries = 0.03f;
inline constexpr float HoldFrom    = 2.5f;
inline constexpr float HoldTo      = 6.0f;
inline constexpr int TwiceOf       = 1000;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 10;
inline constexpr int LongTwiceOf   = 1000;

// You have disturbed him: the lids do not move, and one long turn begins.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 2.0f, false}, {0.00f, 0.00f, 2.0f, false}, {0.00f, 0.00f, 2.0f, false}, {0.00f, 0.00f, 2.0f, false}};
inline constexpr float CastHoldFrom = 0.5f;
inline constexpr float CastHoldTo   = 0.7f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;

// Weak shaking is nothing to him. In a hard one he fights with few movements, no more than are needed, and when it is
// over he looks at you for a moment and away again.
inline constexpr Shake OnShake     = Shake::Unmoved;
inline constexpr Shake OnShakeHard = Shake::Fight;
inline constexpr float LockFrom    = 0.5f;
inline constexpr float LockTo      = 0.9f;
inline constexpr float FightNear   = 1.0f;
inline constexpr After AfterShake  = After::Gaze;
inline constexpr float AfterFrom   = 1.2f;
inline constexpr float AfterTo     = 2.0f;
inline constexpr float EmberNarrow = 0.0f;

inline constexpr Listed Effects[] = {{"Turn", 8}, {"Glow"}};

}  // namespace eyes::feel
