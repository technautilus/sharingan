/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki when anger lets out the chakra of the Nine-Tails. It is rage held back.
// He has fixed you and does not look about, and while he does, his iris trembles. He blinks seldom, and then fast. He
// is soon provoked, fights longer than others and glares long, and his power costs him much: afterwards he is spent.
// The profile on the page of the pack naruto says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 5;   // Of a hundred times he looks aside only so often,
inline constexpr int AwayOf   = 0;   // he never loses interest,
inline constexpr int StareOf  = 34;  // and so often his lids are torn open and he comes nearer.
inline constexpr int EmberOf  = 0;   // His chakra is a cloak around him. No source speaks of a light in the eye.

// He blinks seldom, as a hunter does, and always fast. No blink is slow or half, and none comes twice.
inline constexpr float LidShut   = 0.050f;
inline constexpr float LidHeld   = 0.034f;
inline constexpr float LidOpen   = 0.12f;
inline constexpr float HoldFrom  = 5.0f;
inline constexpr float HoldTo    = 11.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int LongTwiceOf = 1000;
inline constexpr int QuickOf     = 60;
inline constexpr int SlowOf      = 0;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 15;
inline constexpr float LongTo    = 17.0f;

// The rage under the surface: while he rests on you, tiny jumps come one upon the other, so his iris trembles. They are
// so small that the look stays on you.
inline constexpr float TinyJump = 0.022f;
inline constexpr float TinyFrom = 0.03f;
inline constexpr float TinyTo   = 0.22f;

// When he looks aside he goes for a point, and is back at once.
inline constexpr float JumpEach     = 0.030f;
inline constexpr float SideFrom     = 0.60f;
inline constexpr float SideTo       = 0.95f;
inline constexpr float SideLockFrom = 0.25f;
inline constexpr float SideLockTo   = 0.50f;

inline constexpr float StareFrom  = 1.6f;
inline constexpr float StareTo    = 3.2f;
inline constexpr float StareNear  = 0.055f;
inline constexpr float StareTight = 0.030f;
inline constexpr float StareEvery = 11.0f;

// His lids narrow for his power, much: he holds it back. Only now and then they are torn open. Afterwards he is tired.
inline constexpr Power Powers[] = {
    {1.00f, 0.60f, 4.4f, true},
    {1.00f, 0.60f, 4.4f, true},
    {1.00f, 0.60f, 4.4f, true},
    {1.00f, 0.60f, 4.4f, true},
};
inline constexpr int OpenOf        = 20;
inline constexpr int StillOf       = 0;
inline constexpr float OpenLeast   = 0.80f;
inline constexpr float NarrowWeak  = 0.75f;
inline constexpr float NarrowLeast = 0.70f;
inline constexpr float CastEvery   = 30.0f;

// A little shaking is enough. The look hits one point after the other, far apart. Then he has found you.
inline constexpr Shake OnShake    = Shake::Fight;
inline constexpr After AfterShake = After::Glare;
inline constexpr float FightFrom  = 0.08f;
inline constexpr float FightUntil = 0.04f;
inline constexpr float LockFrom   = 0.07f;
inline constexpr float LockTo     = 0.22f;
inline constexpr float FightNear  = 0.75f;
inline constexpr float GlarePace  = 14.0f;
inline constexpr float GlareFrom  = 2.4f;
inline constexpr float GlareTo    = 4.0f;
inline constexpr float AlertTime  = 20.0f;
inline constexpr float GlareGlow  = 0.0f;

// The rage that he holds back until it breaks open is what he is known by. Now and then it is only felt: the beast
// wakes.
inline constexpr Listed Effects[] = {{"Clench", 5}, {"Heartbeat"}};

}  // namespace eyes::feel
