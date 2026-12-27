/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki in Sage Mode, who has to be perfectly still to gather the energy of
// nature. He does not look aside, his look does not even tremble, and he blinks as seldom as an eye here may, slowly
// and whole. A tap does not startle him: his lids open once, slowly. Weak shaking does not move him. Hard shaking
// breaks his stillness. The profile on the page of the pack naruto says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// By himself he does nothing but rest on you.
inline constexpr int GlanceOf = 0;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// He blinks about 23 times in ten minutes, and 20 is the least that the test of the characters takes.
inline constexpr float LidShut     = 0.16f;
inline constexpr float LidHeld     = 0.06f;
inline constexpr float LidOpen     = 0.45f;
inline constexpr float HoldFrom    = 23.0f;
inline constexpr float HoldTo      = 27.0f;
inline constexpr float BlinkVaries = 0.05f;
inline constexpr int TwiceOf       = 1000;
inline constexpr int LongTwiceOf   = 1000;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 0;

// No tiny jump of the look, and none to the side: also not after the first blink, when other eyes look around.
inline constexpr float TinyJump     = 0.0f;
inline constexpr float SideFrom     = 0.0f;
inline constexpr float SideTo       = 0.0f;
inline constexpr float SideLockFrom = 0.0f;
inline constexpr float SideLockTo   = 0.0f;

// For his power the lids open once, all the way that his kind opens them, and so slowly that one sees them go. The ball
// does not come nearer before that, and nothing tires him.
inline constexpr Power Powers[] = {
    {0.80f, 0.00f, 3.0f, false},
    {0.80f, 0.00f, 3.0f, false},
    {0.80f, 0.00f, 3.0f, false},
    {0.80f, 0.00f, 3.0f, false},
};
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 1.0f;
inline constexpr float SnapPace     = 3.0f;
inline constexpr float SettlePace   = 2.0f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float CastHoldFrom = 0.7f;
inline constexpr float CastHoldTo   = 0.9f;
inline constexpr float PaceVaries   = 0.03f;

// Rain does not move him. When he loses his stillness he looks about, short and fast, and then he gathers it again:
// no long glare, no light in it, and soon he is calm.
inline constexpr float FightFrom  = 0.60f;
inline constexpr float FightUntil = 0.25f;
inline constexpr float LockFrom   = 0.08f;
inline constexpr float LockTo     = 0.25f;
inline constexpr float FightNear  = 0.40f;
inline constexpr float GlarePace  = 5.0f;
inline constexpr float GlareFrom  = 0.2f;
inline constexpr float GlareTo    = 0.5f;
inline constexpr float AlertTime  = 2.0f;
inline constexpr float GlareGlow  = 0.0f;

inline constexpr Listed Effects[] = {{"Gather"}};

}  // namespace eyes::feel
