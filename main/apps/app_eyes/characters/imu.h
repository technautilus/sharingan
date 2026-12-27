/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: a ruler whom nobody may see, after Imu in One Piece, for the shadow and for the face: they
// are one person. The profile, with the sources, is on the page of the pack grandline. It is still. It hardly ever
// looks aside, and then its look glides. Its blinks are few, slow and whole. Now and then, by itself, it comes a little
// nearer in the dark and goes back, slowly. A tap does not startle it: for a moment nothing happens, and then its power
// comes. Nothing glows, and shaking leaves it as it is.
//
// That the blinks are slow and the look glides is concluded from the calm of Imu: no source says it. What is not said
// here is as in the character of its pack, and characters/uchiha.h says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next: mostly it rests on you.
inline constexpr int GlanceOf = 5;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 34;  // Its stare is that it comes a little nearer: see StareNear.
inline constexpr int EmberOf  = 0;

// A blink: slow, whole, and alone.
inline constexpr float LidShut     = 0.22f;
inline constexpr float LidHeld     = 0.10f;
inline constexpr float LidOpen     = 0.50f;
inline constexpr float HoldFrom    = 9.0f;
inline constexpr float HoldTo      = 18.0f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.18f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 40;
inline constexpr float SlowFrom    = 1.20f;
inline constexpr float SlowTo      = 1.60f;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 15;
inline constexpr float LongTo      = 25.0f;
inline constexpr int LongTwiceOf   = 1000;

inline constexpr float SnapPace   = 1.6f;  // So slowly it comes nearer. Nothing about it is sudden.
inline constexpr float LidPace    = 8.0f;
inline constexpr float SettlePace = 1.8f;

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
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {0.0f, 0.0f, 5.4f, false},
    {0.0f, 0.0f, 4.6f, false},
    {0.0f, 0.0f, 3.8f, false},
    {0.0f, 0.0f, 3.2f, false},
};
// The stare is a small part of its power: it comes a little nearer, stays, and goes back. Its lids do not open for it:
// in styles/imu.h and styles/imu_shadow.h they stand as at rest when they are wide.
inline constexpr float StareNear  = 0.07f;
inline constexpr float StareTight = 0.0f;
inline constexpr float StareFrom  = 2.6f;  // With the time in which it comes.
inline constexpr float StareTo    = 4.5f;
inline constexpr float StareEvery = 20.0f;
// Before its power it begins just so, and one does not know yet that more will come.
inline constexpr float CastHoldFrom = 0.35f;
inline constexpr float CastHoldTo   = 0.90f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float CastEvery    = 60.0f;
inline constexpr int CastOf         = 3;

// Shaken it stays as it is. Only the hardest shaking that there is moves it: its look wanders, and no light comes.
inline constexpr float FightFrom  = 1.0f;
inline constexpr float FightUntil = 0.9f;
inline constexpr float LockFrom   = 0.30f;
inline constexpr float LockTo     = 0.40f;
inline constexpr float FightNear  = 0.60f;
inline constexpr float GlarePace  = 3.0f;
inline constexpr float GlareFrom  = 2.0f;
inline constexpr float GlareTo    = 3.0f;
inline constexpr float GlareGlow  = 0.0f;
inline constexpr float AlertTime  = 0.0f;

}  // namespace eyes::feel
