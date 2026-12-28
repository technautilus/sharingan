/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye, an example of a second one: a restless eye. It blinks often and fast, glances about, never
// rests on you for long, and jumps at the least shaking. It is not built unless a pack or the build names
// it. characters/uchiha.h is the character of the watch, and says what the numbers are.
//
// What makes it different from that one:
// - It glances aside and loses interest more often, and stares and glows less: GlanceOf, AwayOf, StareOf, EmberOf.
// - It rests on you for half as long, or less: HoldFrom, HoldTo, BriefOf, LongTo.
// - Its blinks are shorter, more of them are quick, half or double: LidShut to LidOpen, TwiceOf, QuickOf, HalfOf.
// - Lids and look are faster, and a glance goes further and is over sooner: the paces, JumpLeast, SideFrom to
// SideLockTo.
// - Its power costs it more, tears its lids open more often, and comes by itself more often: Powers, OpenOf, CastEvery.
// - It fights at less shaking, glares for a shorter time, and stays awake for longer: FightFrom, GlareFrom, AlertTime.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 45;
inline constexpr int AwayOf   = 20;  // Not while it is still awake after a fight.
inline constexpr int StareOf  = 8;   // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 4;   // Not sooner than EmberEvery.

// A blink.
inline constexpr float LidShut  = 0.068f;  // The lids snap shut in four pictures,
inline constexpr float LidHeld  = 0.034f;  // stay shut for two,
inline constexpr float LidOpen  = 0.15f;   // and open in nine, softly at the end.
inline constexpr float HoldFrom = 0.9f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 2.6f;
inline constexpr int TwiceOf    = 3;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.14f;  // This part more or less time.
inline constexpr int QuickOf       = 40;
inline constexpr float QuickFrom   = 0.55f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.75f;
inline constexpr int SlowOf        = 5;
inline constexpr float SlowFrom    = 1.45f;
inline constexpr float SlowTo      = 2.10f;
inline constexpr int HalfOf        = 20;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 30;
inline constexpr float BriefFrom   = 0.4f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 4;
inline constexpr float LongTo      = 4.5f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 2;     // One of so many blinks after a long look comes twice.

// How fast the lids move. Where they stand is a matter of the shape of the eye: styles/. They come a little after the
// ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 55.0f;
inline constexpr float SnapPace   = 90.0f;  // Lids that fly open,
inline constexpr float LidPace    = 26.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 11.0f;  // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.025f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.035f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 0.60f;   // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.55f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.13f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.15f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.30f;
inline constexpr float SideFrom     = 0.55f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 0.25f;  // and stays there this long.
inline constexpr float SideLockTo   = 0.70f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.050f;  // So far at most,
inline constexpr float TinyFrom = 0.25f;   // after so many seconds.
inline constexpr float TinyTo   = 0.80f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.5f;  // Seconds on the way,
inline constexpr float AwayTo       = 0.9f;
inline constexpr float AwayHeldFrom = 0.3f;  // and there.
inline constexpr float AwayHeldTo   = 0.9f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom  = 0.5f;  // It holds that so long,
inline constexpr float StareTo    = 0.9f;
inline constexpr float StareNear  = 0.025f;  // comes this part nearer,
inline constexpr float StareTight = 0.045f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 30.0f;   // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). It costs this one more than the eye of the watch:
// all but the strongest strain and are tired afterwards.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {1.00f, 0.70f, 6.4f, true},
    {0.80f, 0.50f, 5.4f, true},
    {0.50f, 0.20f, 4.4f, true},
    {0.30f, 0.00f, 3.6f, false},
};
inline constexpr float CastHoldFrom = 0.20f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.50f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 45;
inline constexpr int StillOf        = 25;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.08f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 30.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 2;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 4;      // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.10f;  // From here on the eye fights,
inline constexpr float FightUntil = 0.05f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.08f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.25f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.70f;
inline constexpr float GlarePace = 12.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 0.8f;   // hold the glare for so long,
inline constexpr float GlareTo   = 1.4f;
inline constexpr float AlertTime = 14.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// Whose pattern turns: a finger turns it like a wheel, and its power and a change may turn it. Any
// other eye answers a finger: On::Finger.
inline constexpr bool Turns = true;

// What it does when something happens: engine/kinds/events.h.
// clang-format off
inline constexpr Event Events[] = {
    // Which effects its power shows, each as often as the others.
    {On::Tap,             Does::Power, {{"Turn"}, {"Glow"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Glare},
};
// clang-format on

// The eye glows by itself: in the glare after a fight, and now and then while it rests on you. Then the light is
// never all that the power has.
inline constexpr float GlareGlow     = 0.50f;  // In the glare it glows so much.
inline constexpr float GlareLight    = 0.30f;  // And without a glow too the iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery    = 90.0f;  // By itself not more often than this,
inline constexpr float EmberFrom     = 0.35f;  // so much,
inline constexpr float EmberTo       = 0.60f;
inline constexpr float EmberHeldFrom = 1.0f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 1.8f;
inline constexpr float EmberOutFrom  = 1.0f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 1.6f;
inline constexpr float EmberNarrow   = 0.20f;  // Its lids narrow so far on the way to the glare, at most.

}  // namespace eyes::feel
