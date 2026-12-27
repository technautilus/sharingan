/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki in Sage Mode, who has to be perfectly still to gather the energy of
// nature. His look never jumps and does not even tremble: now and then it glides a little way, slowly, and glides back.
// He blinks slowly and whole. A tap does not startle him: he gathers, and then the eye opens once. Weak shaking does
// not move him. Hard shaking breaks his stillness. The profile on the page of the pack naruto says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 85;  // The gliding look, nearly every time that he has rested on you.
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// Something moves every six seconds or sooner: a watch on which nothing moves for longer looks stopped. The stillness
// in which nothing moves is a part of his power, and not of his rest.
inline constexpr float LidShut     = 0.16f;
inline constexpr float LidHeld     = 0.06f;
inline constexpr float LidOpen     = 0.45f;
inline constexpr float HoldFrom    = 3.8f;
inline constexpr float HoldTo      = 4.8f;
inline constexpr float BlinkVaries = 0.05f;
inline constexpr int TwiceOf       = 1000;
inline constexpr int LongTwiceOf   = 1000;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 0;

// Every way of the look takes most of a second, however short it is: so it glides. And no tiny jump while it rests.
inline constexpr float JumpLeast    = 0.80f;
inline constexpr float JumpEach     = 0.50f;
inline constexpr float BlinkJump    = 100.0f;  // No blink on the way.
inline constexpr float TinyJump     = 0.0f;
inline constexpr float SideFrom     = 0.30f;
inline constexpr float SideTo       = 0.50f;
inline constexpr float SideLockFrom = 1.0f;
inline constexpr float SideLockTo   = 1.8f;

// For his power the lids open once, all the way that his kind opens them, and so slowly that one hardly sees them go:
// that begins at once, with the gathering. The ball does not come nearer before its time, and nothing tires him.
inline constexpr Power Powers[] = {
    {1.00f, 0.00f, 3.4f, false},
    {1.00f, 0.00f, 3.4f, false},
    {1.00f, 0.00f, 3.4f, false},
    {1.00f, 0.00f, 3.4f, false},
};
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 1.0f;
inline constexpr float SnapPace     = 1.2f;
inline constexpr float LidPace      = 1.2f;
inline constexpr float SettlePace   = 2.0f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float CastHoldFrom = 0.02f;
inline constexpr float CastHoldTo   = 0.06f;
inline constexpr float PaceVaries   = 0.08f;

// Rain does not move him. Hard shaking breaks his stillness: he looks about, short and fast. Then he blinks once,
// slowly, and is still again, without a glare.
inline constexpr Shake OnShake     = Shake::Unmoved;
inline constexpr Shake OnShakeHard = Shake::Fight;
inline constexpr After AfterShake  = After::SlowBlink;
inline constexpr float FightFrom   = 0.15f;
inline constexpr float FightUntil  = 0.08f;
inline constexpr float LockFrom    = 0.08f;
inline constexpr float LockTo      = 0.25f;
inline constexpr float FightNear   = 0.40f;
inline constexpr float GlareGlow   = 0.0f;

inline constexpr Listed Effects[] = {{"Gather"}};

}  // namespace eyes::feel
