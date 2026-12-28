/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the grown Boruto Uzumaki: calm, and tired of it. His blinks are slow and heavy and his lids rest
// low. About every quarter of a minute he looks at a place where you see nothing, and stays there. And his eye lights
// up by itself, unasked, when danger is near: at rest, and as soon as the watch is shaken a little. A tap wakes it at
// once. His profile, with its sources, is on the page of the pack byakugan.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks.
inline constexpr int GlanceOf = 0;   // Never: a glance may go to both sides, and that is looking about.
inline constexpr int AwayOf   = 45;  // He sees something there: to one place, and back. Every 15 seconds or so.
inline constexpr int StareOf  = 10;  // Never a stare: it is always the beginning of his power, see CastEvery.
inline constexpr int EmberOf  = 26;  // It lights up by itself: not sooner than EmberEvery.

// A blink, in seconds: the lids shut, stay shut, and open. Then how long it rests on you before the next one.
inline constexpr float LidShut     = 0.14f;  // A heavy lid: it comes down in eight pictures,
inline constexpr float LidHeld     = 0.09f;
inline constexpr float LidOpen     = 0.42f;  // and goes up in twenty-five.
inline constexpr float HoldFrom    = 3.2f;
inline constexpr float HoldTo      = 6.0f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.12f;
inline constexpr int QuickOf       = 0;
inline constexpr float QuickFrom   = 1.0f;
inline constexpr float QuickTo     = 1.0f;
inline constexpr int SlowOf        = 40;
inline constexpr float SlowFrom    = 1.2f;
inline constexpr float SlowTo      = 1.6f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;
inline constexpr float HalfTo      = 0.7f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 3.0f;
inline constexpr int LongOf        = 10;
inline constexpr float LongTo      = 8.0f;
inline constexpr int LongTwiceOf   = 1000;

// How fast the lids move.
inline constexpr float FollowPace = 34.0f;
inline constexpr float SnapPace   = 36.0f;
inline constexpr float LidPace    = 12.0f;
inline constexpr float SettlePace = 5.0f;

// The look: its jumps, a glance to the side, and the tiny jumps while it holds a point.
inline constexpr float JumpLeast    = 0.04f;
inline constexpr float JumpEach     = 0.06f;
inline constexpr float BlinkJump    = 100.0f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float DipTime      = 0.15f;
inline constexpr float PauseFrom    = 0.4f;
inline constexpr float PauseTo      = 0.8f;
inline constexpr float SideFrom     = 0.0f;  // The glance after the first blink of an eye goes nowhere, too.
inline constexpr float SideTo       = 0.0f;
inline constexpr float SideLockFrom = 0.3f;
inline constexpr float SideLockTo   = 0.5f;
inline constexpr float TinyJump     = 0.022f;
inline constexpr float TinyFrom     = 0.9f;
inline constexpr float TinyTo       = 2.2f;

// The look goes away slowly, the lids sink with it, and one jump brings it back.
inline constexpr float AwayFrom     = 0.12f;  // In him it is no loss of interest: the look goes there fast,
inline constexpr float AwayTo       = 0.16f;
inline constexpr float AwayHeldFrom = 1.7f;  // and stays: there is something.
inline constexpr float AwayHeldTo   = 2.3f;

// The stare.
inline constexpr float StareFrom  = 1.0f;
inline constexpr float StareTo    = 1.0f;
inline constexpr float StareNear  = 0.02f;
inline constexpr float StareTight = 0.02f;
inline constexpr float StareEvery = 55.0f;  // Later than CastEvery, so that it becomes the power.

// The power. The four lines are the same: this is one person, whatever kind the eye is of.
inline constexpr Power Powers[] = {
    // The lids do not open for it.
    {0.0f, 0.0f, 4.6f, false},
    {0.0f, 0.0f, 4.6f, false},
    {0.0f, 0.0f, 4.6f, false},
    {0.0f, 0.0f, 4.6f, false},
};
inline constexpr float CastHoldFrom = 0.05f;  // Bright at once.
inline constexpr float CastHoldTo   = 0.15f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.0f;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float NarrowWeak   = 0.5f;  // They narrow a little, every time,
inline constexpr float NarrowStrong = 0.5f;
inline constexpr float NarrowLeast  = 0.7f;
inline constexpr float PaceVaries   = 0.06f;
inline constexpr float CastEvery    = 40.0f;  // By himself too, about once in a minute: danger is near.
inline constexpr int CastOf         = 1;
inline constexpr float CastAgain    = 0.2f;
inline constexpr int FollowOf       = 0;  // The light goes on once, and out.

// What is around a use of his power. Nothing before it: the ring is bright at once. After it one heavy blink, every
// time.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 3;

// What he does by himself now and then: he looks for what you hide.
inline constexpr int GestureOf      = 9;      // Of a hundred next things so many are this one,
inline constexpr float GestureEvery = 30.0f;  // and not sooner than this after the last one.

// His lids have no face: he rarely ever smiles, and nobody riles him up.
inline constexpr float SmileMost = 0.0f;
inline constexpr float LaughMost = 0.0f;
inline constexpr float WorryMost = 0.0f;
inline constexpr float AngerMost = 0.0f;

// The watch is shaken: how hard is a number from 0 to 1.
inline constexpr float FightFrom  = 0.1f;  // Weak shaking is danger already.
inline constexpr float FightUntil = 0.05f;
inline constexpr float LockFrom   = 0.12f;
inline constexpr float LockTo     = 0.4f;
inline constexpr float FightNear  = 0.5f;
inline constexpr float GlarePace  = 9.0f;
inline constexpr float GlareFrom  = 2.0f;  // He finds you, and the light stays on.
inline constexpr float GlareTo    = 3.0f;
inline constexpr float AlertTime  = 6.0f;  // And he stays awake.

// What he does when it is shaken.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Discern"}}},
    // What his power shows: mostly the light and the look at something that you do not see, and else the light alone.
    {On::Tap,             Does::Power, {{"Omen", 2}, {"Glow"}}},
    {On::Finger,          Does::Look},
    {On::AfterFinger,     Does::Nothing},
    {On::ShakeLight,      Does::Fight},    // Weakly too: that is danger already.
    {On::AfterShakeLight, Does::Glare},    // He finds you, and the light stays on.
    {On::ShakeHard,       Does::AsLight},  // Said here, or he would take it from Hinata, whose pack it is.
};
// clang-format on

// The lids stay level in it.
inline constexpr float FightSlant  = 0.0f;
inline constexpr float ShakenSlant = 0.0f;
inline constexpr float RestSlant   = 0.0f;

// His look follows a finger exactly, and does not let it go.
inline constexpr int Turns         = 0;
inline constexpr float FingerPace  = 30.0f;
inline constexpr float FingerBack  = 10.0f;
inline constexpr float FingerFar   = 1.0f;
inline constexpr float FingerTight = 0.0f;

// Its light.
inline constexpr float GlareGlow     = 0.85f;  // Bright.
inline constexpr float GlareLight    = 0.30f;  // It is the eye that lights up: also whenever its lids narrow.
inline constexpr float EmberEvery    = 18.0f;
inline constexpr float EmberFrom     = 0.55f;
inline constexpr float EmberTo       = 0.85f;
inline constexpr float EmberHeldFrom = 1.2f;
inline constexpr float EmberHeldTo   = 2.0f;
inline constexpr float EmberOutFrom  = 1.2f;
inline constexpr float EmberOutTo    = 1.8f;
inline constexpr float EmberNarrow   = 0.45f;  // The lids narrow with it, up to this.
inline constexpr float UprightPace   = 6.0f;

// The light goes out, and his eye lights up in the dark: it wakes all at once.
inline constexpr Named Changes[] = {{"Kindle"}};

// What he never does: the profile says why.
inline constexpr std::string_view Never[] = {"SoftBeats", "Farsight", "RingPush", "Negative", "tires", "turns"};

}  // namespace eyes::feel
