/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of Toneri Otsutsuki, of the Moon: an eye that rests nearly shut and opens slowly. At rest a slit is
// left, with a band of the iris in it, and the light in it comes and goes slowly, by itself. Now and then, and at a
// tap, the lids open to their full height, for a long look without haste. He never looks aside: he has learned to sense
// and not to look. Weak shaking does not reach him; hard shaking puts his light out. His profile, with its sources, is
// on the page of the pack byakugan. That his rest is a slit is said by the shape of his eye: styles/tenseigan.h.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks.
inline constexpr int GlanceOf = 0;   // Never.
inline constexpr int AwayOf   = 0;   // Never.
inline constexpr int StareOf  = 78;  // The lids open, for a long look: as soon as StareEvery is over.
inline constexpr int EmberOf = 2;  // The light in the slit beats: this is what he does while the lids may not open yet.

// A blink, in seconds: the lids shut, stay shut, and open. Then how long it rests on you before the next one.
inline constexpr float LidShut = 0.34f;  // Slow, whole blinks,
inline constexpr float LidHeld = 0.42f;  // quite shut for half a second,
inline constexpr float LidOpen =
    1.0f;  // and a second to open again. Never longer shut than 1.5 s: the watch would seem dead.
inline constexpr float HoldFrom    = 2.0f;
inline constexpr float HoldTo      = 3.5f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.1f;
inline constexpr int QuickOf       = 0;
inline constexpr float QuickFrom   = 1.0f;
inline constexpr float QuickTo     = 1.0f;
inline constexpr int SlowOf        = 30;
inline constexpr float SlowFrom    = 1.1f;
inline constexpr float SlowTo      = 1.3f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;
inline constexpr float HalfTo      = 0.7f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 3.0f;
inline constexpr int LongOf        = 10;
inline constexpr float LongTo      = 5.0f;
inline constexpr int LongTwiceOf   = 1000;

// How fast the lids move.
inline constexpr float FollowPace = 8.0f;
inline constexpr float SnapPace =
    6.0f;  // Even now the lids open slowly. A fifth of a second after a tap a third of the way is done.
inline constexpr float LidPace    = 6.0f;
inline constexpr float SettlePace = 2.0f;  // And they sink more slowly.

// The look: its jumps, a glance to the side, and the tiny jumps while it holds a point.
inline constexpr float JumpLeast    = 0.12f;
inline constexpr float JumpEach     = 0.3f;
inline constexpr float BlinkJump    = 100.0f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float DipTime      = 0.2f;
inline constexpr float PauseFrom    = 0.6f;
inline constexpr float PauseTo      = 1.2f;
inline constexpr float SideFrom     = 0.0f;
inline constexpr float SideTo       = 0.0f;
inline constexpr float SideLockFrom = 0.4f;
inline constexpr float SideLockTo   = 0.6f;
inline constexpr float TinyJump     = 0.006f;  // No small nervous jumps.
inline constexpr float TinyFrom     = 2.5f;
inline constexpr float TinyTo       = 5.0f;

// The look goes away slowly, the lids sink with it, and one jump brings it back.
inline constexpr float AwayFrom     = 2.0f;
inline constexpr float AwayTo       = 3.0f;
inline constexpr float AwayHeldFrom = 1.0f;
inline constexpr float AwayHeldTo   = 1.0f;

// The stare.
inline constexpr float StareFrom  = 4.0f;  // The long look.
inline constexpr float StareTo    = 5.0f;
inline constexpr float StareNear  = 0.02f;
inline constexpr float StareTight = 0.0f;
inline constexpr float StareEvery = 11.0f;  // So the whole flower is seen every 12 to 15 seconds.

// The power. The four lines are the same: this is one person, whatever kind the eye is of.
inline constexpr Power Powers[] = {
    // The lids open to their full height.
    {1.0f, 0.0f, 2.6f, false},
    {1.0f, 0.0f, 2.6f, false},
    {1.0f, 0.0f, 2.6f, false},
    {1.0f, 0.0f, 2.6f, false},
};
inline constexpr float CastHoldFrom = 0.7f;
inline constexpr float CastHoldTo   = 1.1f;
inline constexpr int OpenOf         = 100;  // Always.
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.9f;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float NarrowWeak   = 0.0f;
inline constexpr float NarrowStrong = 0.0f;
inline constexpr float NarrowLeast  = 0.0f;
inline constexpr float PaceVaries   = 0.06f;
inline constexpr float CastEvery    = 75.0f;
inline constexpr int CastOf         = 2;
inline constexpr float CastAgain    = 0.4f;
inline constexpr int FollowOf       = 0;  // The pulse and the light each come alone.

// What is around a use of his power: nothing. The lids begin to open at once, and sink back to the slit by themselves.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// What he does by himself now and then: his eyes hurt while they change.
inline constexpr int GestureOf      = 10;     // Of a hundred next things so many are this one,
inline constexpr float GestureEvery = 50.0f;  // and not sooner than this after the last one.

// His lids have no face: calm and cool, also in pain.
inline constexpr float SmileMost = 0.0f;
inline constexpr float LaughMost = 0.0f;
inline constexpr float WorryMost = 0.0f;
inline constexpr float AngerMost = 0.0f;

// The watch is shaken: how hard is a number from 0 to 1.
inline constexpr float FightFrom  = 0.15f;
inline constexpr float FightUntil = 0.08f;
inline constexpr float LockFrom   = 0.3f;
inline constexpr float LockTo     = 0.6f;
inline constexpr float FightNear  = 0.6f;
inline constexpr float FightReach = 0.6f;  // His look only shakes in the slit.
inline constexpr float GlarePace  = 6.0f;
inline constexpr float GlareFrom  = 1.4f;  // With 0.6 seconds more the lids are down at the slit for two, and dark.
inline constexpr float GlareTo    = 1.4f;
inline constexpr float AlertTime  = 0.0f;

// What he does when it is shaken.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Pang"}}},
    // What his power shows: mostly the pulse that grows, and now and then the light of his Chakra Mode.
    {On::Tap,             Does::Power, {{"Tide", 3}, {"Glow"}}},
    {On::Finger,          Does::Push},
    {On::AfterFinger,     Does::Nothing},
    {On::ShakeLight,      Does::Unmoved},  // Weakly: nothing.
    {On::AfterShakeLight, Does::Glare},    // After that they stay there without a light.
    {On::ShakeHard,       Does::Fight},    // Hard: one blow breaks it. The lids fall to the slit.
};
// clang-format on

// The lids stay level in it.
inline constexpr float FightSlant  = 0.0f;
inline constexpr float ShakenSlant = 0.0f;
inline constexpr float RestSlant   = 0.0f;

// A finger pushes the iris away, and it comes back slowly: he controls attraction and repulsion.
inline constexpr int Turns         = 0;
inline constexpr float FingerPace  = 9.0f;
inline constexpr float FingerBack  = 1.6f;
inline constexpr float FingerFar   = 1.0f;
inline constexpr float FingerTight = 0.0f;

// Its light.
inline constexpr float GlareGlow     = 0.0f;  // One blow has put the light out.
inline constexpr float GlareLight    = 0.0f;  // So nothing makes the iris lighter after it.
inline constexpr float EmberEvery    = 4.0f;  // Not sooner than so many seconds after the last time,
inline constexpr float EmberFrom     = 0.3f;
inline constexpr float EmberTo       = 0.5f;
inline constexpr float EmberHeldFrom = 2.0f;
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.4f;
inline constexpr float EmberOutTo    = 1.8f;
inline constexpr float EmberNarrow   = 0.0f;  // and the lids do not move for it.
inline constexpr float UprightPace   = 3.0f;

// What he never does: the profile says why.
inline constexpr std::string_view Never[] = {"Farsight", "SoftBeats", "Negative", "looks away", "tires", "turns"};

}  // namespace eyes::feel
