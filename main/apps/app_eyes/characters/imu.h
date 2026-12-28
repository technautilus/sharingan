/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: a ruler whom nobody may see, after Imu in One Piece, for the shadow and for the face: they
// are one person. The profile, with the sources, is on the page of the pack grandline. It is calm. Every ten to
// fifteen seconds its look sweeps slowly to the side and back, like a searchlight. Its blinks are few, slow and whole.
// Now and then, by itself, it comes a little nearer in the dark and goes back. Between these it is quite still, but
// never for more than about six seconds: a watch on which nothing moves for longer looks as if it had stopped. A tap
// does not startle it: for a moment nothing happens, and then its power comes. Nothing glows, and shaking leaves it as
// it is.
//
// That the blinks are slow and the look glides is concluded from the calm of Imu: no source says it. What is not said
// here is as in the character of its pack, and characters/uchiha.h says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next: it rests on you, then its look sweeps aside, and so in turn. A glance never comes twice in a row.
inline constexpr int GlanceOf = 62;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 20;  // Its stare is that it comes a little nearer: see StareNear.
inline constexpr int EmberOf  = 0;

// What it does by itself: it looks down at those who kneel before the throne.
inline constexpr int GestureOf      = 8;
inline constexpr float GestureEvery = 40.0f;

// A blink: slow, whole, and alone. The rest before it is short enough that nothing stands still for long.
inline constexpr float LidShut     = 0.22f;
inline constexpr float LidHeld     = 0.10f;
inline constexpr float LidOpen     = 0.50f;
inline constexpr float HoldFrom    = 3.4f;
inline constexpr float HoldTo      = 5.0f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.18f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 40;
inline constexpr float SlowFrom    = 1.20f;
inline constexpr float SlowTo      = 1.60f;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 0;

inline constexpr float SnapPace   = 1.0f;  // So slowly it comes nearer. Nothing about it is sudden.
inline constexpr float LidPace    = 8.0f;
inline constexpr float SettlePace = 1.6f;

// The look glides, and is quite still when it rests.
inline constexpr float JumpLeast    = 0.45f;
inline constexpr float JumpEach     = 1.20f;
inline constexpr float BlinkJump    = 100.0f;
inline constexpr float SideFrom     = 0.60f;
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 1.50f;
inline constexpr float SideLockTo   = 3.50f;
inline constexpr float TinyJump     = 0.0f;

// The power costs it nothing: the lids take no part.
inline constexpr Power Powers[] = {
    // By kind: low, middle, high, highest.
    {0.0f, 0.0f, 5.4f, false},
    {0.0f, 0.0f, 4.6f, false},
    {0.0f, 0.0f, 3.8f, false},
    {0.0f, 0.0f, 3.2f, false},
};
// The stare is a small part of its power: the eye begins to come nearer, lids and all, and goes back before it has got
// far. It goes at SnapPace, and in this time it comes less than half of its way.
inline constexpr float StareNear  = 0.10f;
inline constexpr float StareTight = 0.0f;
inline constexpr float StareFrom  = 1.3f;
inline constexpr float StareTo    = 2.0f;
inline constexpr float StareEvery = 30.0f;
// Before its power it begins just so, and one does not know yet that more will come.
inline constexpr float CastHoldFrom = 0.35f;
inline constexpr float CastHoldTo   = 0.90f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float CastEvery    = 60.0f;
inline constexpr int CastOf         = 3;
// A tap makes nothing hurry: for a moment nothing happens, and a look that was aside comes to you slowly.
inline constexpr float TapWaitFrom = 0.3f;
inline constexpr float TapWaitTo   = 0.6f;
inline constexpr float TapComes    = 0.8f;
// No blink and no look aside before it. Afterwards the eye is back where it was, without a blink.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;
inline constexpr int FollowOf        = 0;

// Shaken it stays as it is, weakly and hard: it looks at you and nothing moves. When that is over it waits a moment and
// blinks once, slowly.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"FromAbove"}}},
    // Its power is that it closes in, and nothing else.
    {On::Tap,             Does::Power, {{"Loom"}}},
    {On::Finger,          Does::Nothing},
    {On::AfterFinger,     Does::Blink},  // When it has gone, one blink says that it was felt.
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    // After hard shaking too: the cut of the hawk is not Imu's.
    {On::AfterShakeHard,  Does::AsLight},
};
// clang-format on

// Nothing turns its pattern: no finger, no power and no change. It takes no notice of a finger, and goes on with what
// it does.
inline constexpr bool Turns        = false;

// What its profile says that it never does.
inline constexpr std::string_view Never[] = {"light", "turns", "tires", "looks away", "HawkStrike", "Quarry"};

}  // namespace eyes::feel
