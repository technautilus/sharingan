/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: a sleepy one. Its lids are heavy. They sink half way and hang there, or shut, and stay shut
// for a moment as if it had dropped off, and come up again slowly. Its look drifts away and forgets to come back. It
// seldom stares, seldom uses its power by itself, and a tap has to wake it first. Not built unless a pack names it.
//
// How the lids get heavy: a blink is long, most blinks go only half way, and the eye hardly waits for the next one.
// Where the lids rest is left to the shape of the eye (styles/): Droop would lower the upper one there, too.
// characters/uchiha.h is the character of the watch, and says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 11;
inline constexpr int AwayOf   = 22;  // Not while it is still awake after a fight.
inline constexpr int StareOf  = 4;   // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 5;   // Not sooner than EmberEvery.

// A blink.
inline constexpr float LidShut  = 0.34f;  // The lids sink shut in a third of a second,
inline constexpr float LidHeld  = 1.00f;  // stay down for a second,
inline constexpr float LidOpen  = 1.30f;  // and come up slowly, the last of the way as if it cost them something.
inline constexpr float HoldFrom = 0.5f;   // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 1.6f;
inline constexpr int TwiceOf    = 12;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.45f;  // This part more or less time.
inline constexpr int QuickOf       = 20;
inline constexpr float QuickFrom   = 0.22f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.45f;
inline constexpr int SlowOf        = 4;
inline constexpr float SlowFrom    = 1.40f;
inline constexpr float SlowTo      = 1.90f;
inline constexpr int HalfOf        = 74;     // The heavy lids: they hang there for as long as shut ones stay shut.
inline constexpr float HalfFrom    = 0.34f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.64f;
inline constexpr int BriefOf       = 25;
inline constexpr float BriefFrom   = 0.2f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 9;
inline constexpr float LongTo      = 5.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 2;     // One of so many blinks after a long look comes twice.

// How fast the lids move. Where they stand is a matter of the shape of the eye: styles/. They come a little after the
// ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 16.0f;
inline constexpr float SnapPace   = 16.0f;  // Lids that fly open,
inline constexpr float LidPace    = 9.0f;   // that change in the ordinary way,
inline constexpr float SettlePace = 6.0f;   // and that sink. Below 6 the rings of a Rinnegan swing out too far.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.070f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.160f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 0.30f;   // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.60f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.55f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.40f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.90f;
inline constexpr float SideFrom     = 0.30f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 0.65f;
inline constexpr float SideLockFrom = 0.80f;  // and stays there this long.
inline constexpr float SideLockTo   = 2.00f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.025f;  // So far at most,
inline constexpr float TinyFrom = 1.40f;   // after so many seconds.
inline constexpr float TinyTo   = 3.60f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 1.6f;  // Seconds on the way,
inline constexpr float AwayTo       = 2.8f;
inline constexpr float AwayHeldFrom = 1.2f;  // and there.
inline constexpr float AwayHeldTo   = 3.8f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom  = 0.7f;  // It holds that so long,
inline constexpr float StareTo    = 1.2f;
inline constexpr float StareNear  = 0.015f;  // comes this part nearer,
inline constexpr float StareTight = 0.030f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 70.0f;   // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). It costs this one much: all kinds of it strain, take
// their time, and are tired afterwards.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {0.60f, 0.70f, 4.0f, true},
    {0.40f, 0.55f, 3.5f, true},
    {0.25f, 0.40f, 3.0f, true},
    {0.12f, 0.25f, 2.6f, true},
};
inline constexpr float CastHoldFrom = 0.50f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 1.10f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 14;
inline constexpr int StillOf        = 36;
inline constexpr float OpenLeast    = 0.30f;   // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;   // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.6f;    // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;   // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.40f;   // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.50f;   // and this part of it or more.
inline constexpr float PaceVaries   = 0.12f;   // The eye is this part faster or slower.
inline constexpr float CastEvery    = 150.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 2;       // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;   // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 4;       // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.19f;  // From here on the eye fights,
inline constexpr float FightUntil = 0.10f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.16f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.55f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.40f;
inline constexpr float GlarePace = 4.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 0.9f;  // hold the glare for so long,
inline constexpr float GlareTo   = 1.6f;
inline constexpr float AlertTime = 3.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// Whose pattern turns: a finger turns it like a wheel, and its power and a change may turn it. Any
// other eye answers a finger: On::Finger.
inline constexpr bool Turns = true;

// What it does when something happens: engine/kinds/events.h.
// clang-format off
inline constexpr Event Events[] = {
    // Which effects its power shows: every one that its pack builds and the eye can show, each as often as the others.
    {On::Tap,             Does::Power, {{"every"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Glare},
};
// clang-format on

// The eye glows by itself: in the glare after a fight, and now and then while it rests on you. Then the light is
// never all that the power has.
inline constexpr float GlareGlow     = 0.35f;   // In the glare it glows so much.
inline constexpr float GlareLight    = 0.30f;  // And without a glow too the iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery    = 110.0f;  // By itself not more often than this,
inline constexpr float EmberFrom     = 0.25f;   // so much,
inline constexpr float EmberTo       = 0.45f;
inline constexpr float EmberHeldFrom = 2.0f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 3.6f;
inline constexpr float EmberOutFrom  = 1.8f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.8f;
inline constexpr float EmberNarrow   = 0.60f;  // Its lids narrow so far on the way to the glare, at most.

}  // namespace eyes::feel
