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

inline constexpr int GlanceOf = 65;  // The gliding look, most times that he has rested on you.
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

// Before his power no lid moves and the ball does not come nearer: the effect does all of it, and the gathering begins
// at once. Nothing tires him.
inline constexpr Power Powers[] = {
    {1.00f, 0.00f, 3.4f, false},
    {1.00f, 0.00f, 3.4f, false},
    {1.00f, 0.00f, 3.4f, false},
    {1.00f, 0.00f, 3.4f, false},
};
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float SettlePace   = 2.0f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float CastHoldFrom = 0.02f;
inline constexpr float CastHoldTo   = 0.06f;
inline constexpr float PaceVaries   = 0.08f;

// Rain does not move him. Hard shaking breaks his stillness: he looks about. Then he takes a deep breath
// and is still again, without a glare. His lids are worried from the first look until that breath.
// Also now nothing about him is fast. Each look takes most of a second, as JumpLeast says: the lids sink a little, the
// ball comes nearer and the look rolls aside, further than when he is calm; when it has got there the lids fly open.
// clang-format off
inline constexpr Event Events[] = {
    // Now and then he takes a deep breath, and after hard shaking too: he gathers himself anew.
    {On::Rest,            Does::Gesture, {{"DeepBreath"}}},
    {On::Tap,             Does::Power, {{"Gather"}}},
    // Under a finger nothing gives way.
    {On::Finger,          Does::Nothing},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::ShakeHard,       Does::Fight},
    {On::AfterShakeHard,  Does::Gesture},
};
// clang-format on
inline constexpr float FightFrom   = 0.15f;
inline constexpr float FightUntil  = 0.08f;
inline constexpr float HardFrom    = 0.60f;
inline constexpr float LockFrom    = 0.08f;
inline constexpr float LockTo      = 0.25f;
inline constexpr float FightNear   = 0.40f;
inline constexpr float FightReach  = 1.7f;
inline constexpr float FightLids   = 0.20f;
inline constexpr float FightBall   = 0.06f;
inline constexpr float GlareGlow   = 0.0f;

// How far his lids go with a face. They are level: he is never angry and never smiles. Only hard shaking worries him,
// by a half.
inline constexpr float SmileMost  = 0.0f;
inline constexpr float LaughMost  = 0.0f;
inline constexpr float WorryMost  = 0.5f;
inline constexpr float AngerMost  = 0.0f;
inline constexpr float FightSlant = -1.0f;
inline constexpr float RestSmile  = 0.0f;  // The smile at rest is that of Naruto himself.
// A tap finds him calm: no blink and no look aside before his power, and no blink after it. If his look is aside, it
// glides back, but does not let you wait.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;
inline constexpr float TapComes      = 0.2f;
inline constexpr int GestureOf        = 25;
inline constexpr float GestureEvery   = 25.0f;

}  // namespace eyes::feel
