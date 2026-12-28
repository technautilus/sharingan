/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: the strongest swordsman of the world, after Mihawk in One Piece. Its profile, with the
// sources, is on the page of the pack grandline. It rests on one point for a very long time and hardly ever looks
// aside. Now and then nothing here is worth its attention: its look drifts off, and its lids sink. For its power it
// narrows its lids, waits, and cuts once. Nothing startles it, nothing glows by itself, and shaking does not move it.
// After hard shaking it cuts once, too.
//
// The very fast blink is that of the bird, and not known of the man. What is not said here is nobody's, and
// characters/uchiha.h says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next.
inline constexpr int GlanceOf = 8;
inline constexpr int AwayOf   = 32;
inline constexpr int StareOf  = 16;  // Each of its stares goes on to the cut: see CastEvery.
inline constexpr int EmberOf  = 0;

// What it does by itself: it has seen something, and follows it with its eyes.
inline constexpr int GestureOf      = 30;
inline constexpr float GestureEvery = 35.0f;

// A blink: rare, never half, never slow, and over at once.
inline constexpr float LidShut     = 0.040f;  // The lids snap shut in two or three pictures,
inline constexpr float LidHeld     = 0.030f;  // stay shut for two, or one if it is quick: never less,
inline constexpr float LidOpen     = 0.09f;   // and open in five.
inline constexpr float HoldFrom    = 6.0f;
inline constexpr float HoldTo      = 13.0f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.10f;
inline constexpr int QuickOf       = 35;
inline constexpr float QuickFrom   = 0.65f;
inline constexpr float QuickTo     = 0.85f;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 20;
inline constexpr float LongTo      = 24.0f;
inline constexpr int LongTwiceOf   = 1000;

inline constexpr float FollowPace = 60.0f;
inline constexpr float SnapPace   = 14.0f;  // Its lids narrow for the cut without haste.
inline constexpr float LidPace    = 14.0f;
inline constexpr float SettlePace = 6.0f;

// The look: one fast jump, and between two of them it is as good as still.
inline constexpr float JumpLeast    = 0.020f;
inline constexpr float JumpEach     = 0.028f;
inline constexpr float BlinkJump    = 100.0f;  // No jump has a blink in it.
inline constexpr float SideFrom     = 0.45f;
inline constexpr float SideTo       = 0.90f;
inline constexpr float SideLockFrom = 0.80f;
inline constexpr float SideLockTo   = 2.40f;
inline constexpr float TinyJump     = 0.004f;
inline constexpr float TinyFrom     = 2.0f;
inline constexpr float TinyTo       = 5.0f;
// You bore it: slowly its look goes away, its lids sink, and then it is back on you with one jump.
inline constexpr float AwayFrom     = 1.6f;
inline constexpr float AwayTo       = 2.6f;
inline constexpr float AwayHeldFrom = 1.8f;
inline constexpr float AwayHeldTo   = 4.5f;

// The power. It costs this eye nothing: no lid opens for it, none strains, and none is tired afterwards.
inline constexpr Power Powers[] = {
    // By kind: low, middle, high, highest.
    {0.0f, 0.0f, 5.4f, false},
    {0.0f, 0.0f, 4.6f, false},
    {0.0f, 0.0f, 3.8f, false},
    {0.0f, 0.0f, 3.2f, false},
};
// It measures the distance: the lids narrow, and nothing else moves. How long that takes nobody can tell.
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float CastHoldFrom = 0.70f;
inline constexpr float CastHoldTo   = 1.80f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 0;
inline constexpr float NarrowStrong = 0.45f;
inline constexpr float NarrowLeast  = 0.60f;
// A stare by itself would tear the lids open. So none comes before the eye may use its power again, and then it always
// does: StareEvery is longer than CastEvery and the longest cut together.
inline constexpr float CastEvery  = 50.0f;
inline constexpr int CastOf       = 1;
inline constexpr int FollowOf     = 0;  // It never strikes twice.
inline constexpr float StareEvery = 65.0f;

// Nothing is around the cut: no blink and no look aside before it, and no blink after it. It rests as if nothing had
// been.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// Shaken it stays as it is, weakly and hard: it looks at you and nothing moves. After weak shaking it waits a moment
// and blinks once, slowly. That is the only slow blink it has. After hard shaking it takes your measure and cuts, once.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Quarry"}}},
    // Its power is the one cut, and nothing else.
    {On::Tap,             Does::Power, {{"HawkStrike"}}},
    {On::Finger,          Does::Look},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::AfterShakeHard,  Does::Power, {{"HawkStrike"}}},
};
// clang-format on

// Its lids narrow, and its iris stays as bright as it is: no source shows his eyes shining.
inline constexpr float GlareLight = 0.0f;

// Nothing turns its pattern: no finger, no power and no change. Its look follows a finger without haste, a little
// behind it, and a tap hardly moves it.
inline constexpr bool Turns       = false;
inline constexpr float FingerPace = 4.0f;

// What its profile says that it never does.
inline constexpr std::string_view Never[] = {"light", "turns", "tires", "Loom", "FromAbove"};

}  // namespace eyes::feel
