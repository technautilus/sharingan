/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki in Six Paths Sage Mode, calm, awake and certain. He rests on you with
// open lids and blinks evenly. Now and then he looks aside, short and exact, always as far, to something that nobody
// else sees, and is back. A tap finds him ready. Shaking does not move him. The profile on the page of the pack
// says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 22;  // He has sensed something.
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// Every blink is whole and like the last one, neither fast nor heavy.
inline constexpr float LidShut     = 0.090f;
inline constexpr float LidHeld     = 0.045f;
inline constexpr float LidOpen     = 0.22f;
inline constexpr float HoldFrom    = 5.0f;
inline constexpr float HoldTo      = 8.0f;
inline constexpr float BlinkVaries = 0.04f;
inline constexpr int TwiceOf       = 1000;
inline constexpr int LongTwiceOf   = 1000;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 15;
inline constexpr float LongTo      = 13.0f;

// One fast jump to the place, and he holds it: the look is hardly ever anything but still.
inline constexpr float JumpEach     = 0.028f;
inline constexpr float BlinkJump    = 100.0f;  // No blink on the way.
inline constexpr float SideFrom     = 0.58f;
inline constexpr float SideTo       = 0.64f;
inline constexpr float SideLockFrom = 0.60f;
inline constexpr float SideLockTo   = 0.85f;
inline constexpr float TinyJump     = 0.006f;

// For his power the eye is only a little wider, every time, and it costs him nothing.
inline constexpr Power Powers[] = {
    {0.35f, 0.00f, 3.2f, false},
    {0.35f, 0.00f, 3.2f, false},
    {0.35f, 0.00f, 3.2f, false},
    {0.35f, 0.00f, 3.2f, false},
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

// Shaking does not move him. Only when it is as hard as can be he looks to one place after the other where he senses
// something, slowly and exactly, and rests there.
inline constexpr float FightFrom  = 1.0f;
inline constexpr float FightUntil = 0.9f;
inline constexpr float LockFrom   = 0.50f;
inline constexpr float LockTo     = 0.70f;
inline constexpr float FightNear  = 0.50f;
inline constexpr float GlareFrom  = 0.2f;
inline constexpr float GlareTo    = 0.5f;
inline constexpr float AlertTime  = 0.0f;
inline constexpr float GlareGlow  = 0.0f;

// The chakra of the Sage of Six Paths and of the tailed beasts wells up in him.
inline constexpr Listed Effects[] = {{"ChakraSurge"}};

}  // namespace eyes::feel
