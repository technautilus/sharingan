/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki in Six Paths Sage Mode, calm, awake and certain. He rests on you with
// open lids and blinks evenly. When he has sensed something, his look jumps to a far point, up and aside, holds it, and
// jumps back. It never glides, and never wanders. Shaking does not move him. The profile on the page of the pack naruto
// says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 85;  // He has sensed something.
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// Every blink is whole and like the last one, neither fast nor heavy.
inline constexpr float LidShut     = 0.090f;
inline constexpr float LidHeld     = 0.045f;
inline constexpr float LidOpen     = 0.22f;
inline constexpr float HoldFrom    = 3.6f;
inline constexpr float HoldTo      = 5.2f;
inline constexpr float BlinkVaries = 0.04f;
inline constexpr int TwiceOf       = 1000;
inline constexpr int LongTwiceOf   = 1000;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 0;

// One fast jump to a far point, and he holds it. That it lies above the level is said by his style: LookUp, LookDown.
inline constexpr float JumpEach     = 0.028f;
inline constexpr float BlinkJump    = 100.0f;  // No blink on the way.
inline constexpr float SideFrom     = 0.88f;
inline constexpr float SideTo       = 0.98f;
inline constexpr float SideLockFrom = 0.80f;
inline constexpr float SideLockTo   = 1.20f;
inline constexpr float TinyJump     = 0.006f;

// For his power the eye is a little wider, every time, and it costs him nothing.
inline constexpr Power Powers[] = {
    {0.60f, 0.00f, 3.2f, false},
    {0.60f, 0.00f, 3.2f, false},
    {0.60f, 0.00f, 3.2f, false},
    {0.60f, 0.00f, 3.2f, false},
};
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.85f;
inline constexpr float SnapPace     = 24.0f;
inline constexpr float SettlePace   = 4.0f;
inline constexpr float StareNear    = 0.015f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float CastHoldFrom = 0.45f;
inline constexpr float CastHoldTo   = 0.55f;
inline constexpr float PaceVaries   = 0.03f;

// Shaking does not move him, weak or hard. When it is over he looks at you for a moment, blinks, and looks away to
// something that he has sensed.
inline constexpr Shake OnShake     = Shake::Unmoved;
inline constexpr Shake OnShakeHard = Shake::AsWeak;
inline constexpr After AfterShake  = After::Gaze;
inline constexpr float AfterFrom   = 0.4f;
inline constexpr float AfterTo     = 0.7f;
inline constexpr float FightFrom   = 0.15f;
inline constexpr float FightUntil  = 0.08f;
inline constexpr float GlareGlow   = 0.0f;

// The chakra of the Sage of Six Paths and of the tailed beasts wells up in him.
inline constexpr Listed Effects[] = {{"ChakraSurge"}};

}  // namespace eyes::feel
