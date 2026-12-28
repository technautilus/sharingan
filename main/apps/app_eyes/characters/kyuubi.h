/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki when anger lets out the chakra of the Nine-Tails. It is rage held back.
// He has fixed you, and his look does not leave you, not once. His iris trembles, and now and then it draws tight by
// itself for a moment. He blinks seldom, and then fast. He is soon provoked, fights longer than others and glares long,
// and his power costs him much: afterwards he is spent. The profile on the page of the pack naruto says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 0;   // He never looks aside,
inline constexpr int AwayOf   = 0;   // he never loses interest,
inline constexpr int StareOf  = 34;  // and of a hundred times his iris draws tight so often.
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

// The rage under the surface: while he rests on you, tiny jumps come one after the other, six or seven in a second, so
// his iris trembles. They are so small that the look stays on you.
inline constexpr float TinyJump = 0.022f;
inline constexpr float TinyFrom = 0.09f;
inline constexpr float TinyTo   = 0.21f;

// No look around after the first blink either.
inline constexpr float SideFrom     = 0.0f;
inline constexpr float SideTo       = 0.0f;
inline constexpr float SideLockFrom = 0.0f;
inline constexpr float SideLockTo   = 0.0f;

// The iris draws tight for a moment and lets go. It does not come nearer, and his style keeps the lids where they are.
inline constexpr float StareFrom  = 0.5f;
inline constexpr float StareTo    = 0.9f;
inline constexpr float StareNear  = 0.0f;
inline constexpr float StareTight = 0.10f;
inline constexpr float StareEvery = 7.0f;

// His lids narrow for his power, much, and every time: he holds it back. Afterwards he is
// tired. At this pace Outbreak trembles seven times in a second.
inline constexpr Power Powers[] = {
    {1.00f, 0.60f, 3.0f, true},
    {1.00f, 0.60f, 3.0f, true},
    {1.00f, 0.60f, 3.0f, true},
    {1.00f, 0.60f, 3.0f, true},
};
inline constexpr int OpenOf        = 0;
inline constexpr int StillOf       = 0;
inline constexpr float PaceVaries  = 0.05f;
inline constexpr float NarrowWeak  = 0.75f;
inline constexpr float NarrowLeast = 0.70f;
inline constexpr float CastEvery   = 30.0f;

// A little shaking is enough. The look hits one point after the other, far apart. Then he has found you.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Sneer"}}},
    // The rage that he holds back until it breaks open is what he is known by. Now and then it is only felt: the beast
    // wakes.
    {On::Tap,             Does::Power, {{"Outbreak", 5}, {"Heartbeat"}}},
    // He does not let himself be turned: the slit stays upright and trembles under the finger, and his look stays on
    // you.
    {On::Finger,          Does::Nothing},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Glare},
    {On::ShakeHard,       Does::AsLight},  // He is never dizzy, as Naruto himself is.
};
// clang-format on
inline constexpr float FightFrom   = 0.08f;
inline constexpr float FightUntil  = 0.04f;
inline constexpr float LockFrom    = 0.07f;
inline constexpr float LockTo      = 0.22f;
inline constexpr float FightNear   = 0.75f;
inline constexpr float FightReach  = 1.6f;   // Further than the look of this shape of the eye goes, and each blow is
inline constexpr float FightLids   = 0.18f;  // seen in his lids
inline constexpr float FightBall   = 0.06f;  // and in the ball.
inline constexpr float GlarePace   = 14.0f;
inline constexpr float GlareFrom   = 2.4f;
inline constexpr float GlareTo     = 4.0f;
inline constexpr float AlertTime   = 20.0f;
inline constexpr float GlareGlow   = 0.0f;

// How far his lids go with a face. He is angry with all of his lid, never worries and never laughs; a lower lid that
// comes up half way is a sneer.
inline constexpr float SmileMost = 0.5f;
inline constexpr float LaughMost = 0.0f;
inline constexpr float WorryMost = 0.0f;
inline constexpr float AngerMost = 1.0f;
// He is angry by a half all the time, and wholly from the first jump of a fight until the glare after it is over.
inline constexpr float RestSlant  = 0.5f;
inline constexpr float FightSlant = 1.0f;
inline constexpr float RestSmile  = 0.0f;  // The smile at rest is that of Naruto himself.
inline constexpr int FollowOf     = 0;  // Afterwards he is spent: nothing follows.
// A tap provokes him, and he answers at once: no blink before it, and his look does not leave you for it either.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;
// Now and then he sneers.
inline constexpr int GestureOf      = 30;
inline constexpr float GestureEvery = 25.0f;

}  // namespace eyes::feel
