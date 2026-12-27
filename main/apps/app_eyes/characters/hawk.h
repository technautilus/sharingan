/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: the best swordsman of the world, after Mihawk in One Piece. It watches like a hawk: it sits
// on you without a blink for a long time, and when it looks elsewhere it is there with one jump. Nothing here is worth
// its blade, so now and then it is bored: its look drifts off, its lids sink, and it comes back in no hurry. It blinks
// seldom and very fast, as a bird does, and never half. It is never startled: its lids hardly move for anything. Not
// built unless a pack or the build names it.
//
// The glow by itself (Ember...) narrows the lids nearly to the glare, and its light begins at almost nothing: so it is
// the look that takes your measure. The rest is made from characters/veteran.h, and characters/uchiha.h says what the
// numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 34;
inline constexpr int AwayOf   = 13;  // Nobody here is a match for it.
inline constexpr int StareOf  = 14;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 22;  // Not sooner than EmberEvery.

// A blink.
inline constexpr float LidShut  = 0.040f;  // The lids snap shut in two or three pictures,
inline constexpr float LidHeld  = 0.030f;  // stay shut for two, or one if it is quick: never less,
inline constexpr float LidOpen  = 0.09f;   // and open in five.
inline constexpr float HoldFrom = 5.0f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 14.0f;
inline constexpr int TwiceOf    = 12;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.10f;  // This part more or less time.
inline constexpr int QuickOf       = 35;
inline constexpr float QuickFrom   = 0.65f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.85f;
inline constexpr int SlowOf        = 0;
inline constexpr float SlowFrom    = 1.10f;
inline constexpr float SlowTo      = 1.30f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 12;
inline constexpr float BriefFrom   = 3.0f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 20;
inline constexpr float LongTo      = 21.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 5;      // One of so many blinks after a long look comes twice.

// How fast the lids move. Where they stand is a matter of the shape of the eye: styles/. They come a little after the
// ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 60.0f;
inline constexpr float SnapPace   = 70.0f;  // Lids that fly open,
inline constexpr float LidPace    = 24.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 9.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.020f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.028f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 2.00f;   // No jump is so far: the lids do not move with it.
inline constexpr float BlinkDip     = 0.30f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.10f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.10f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.25f;
inline constexpr float SideFrom     = 0.45f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 0.30f;  // and stays there this long.
inline constexpr float SideLockTo   = 1.60f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.014f;  // So far at most,
inline constexpr float TinyFrom = 1.20f;   // after so many seconds.
inline constexpr float TinyTo   = 3.50f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 1.1f;  // Seconds on the way,
inline constexpr float AwayTo       = 2.0f;
inline constexpr float AwayHeldFrom = 1.0f;  // and there.
inline constexpr float AwayHeldTo   = 3.2f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom  = 0.9f;  // It holds that so long,
inline constexpr float StareTo    = 1.5f;
inline constexpr float StareNear  = 0.025f;  // comes this part nearer,
inline constexpr float StareTight = 0.045f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 40.0f;   // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). It costs this one nothing that it would show: the
// lids hardly move, nothing strains, and none of them is tired afterwards.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {0.40f, 0.10f, 5.4f, false},
    {0.28f, 0.00f, 4.6f, false},
    {0.18f, 0.00f, 3.8f, false},
    {0.08f, 0.00f, 3.2f, false},
};
inline constexpr float CastHoldFrom = 0.20f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.60f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 4;
inline constexpr int StillOf        = 56;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.75f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.40f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.55f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.05f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 22.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 1;      // and then every stare goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 4;      // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of three
// so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.10f;  // From here on the eye fights,
inline constexpr float FightUntil = 0.05f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.10f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.24f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.75f;
inline constexpr float GlarePace = 14.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 2.4f;   // hold the glare for so long,
inline constexpr float GlareTo   = 4.2f;
inline constexpr float AlertTime = 20.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// What it does while the watch is shaken, and when that is over: engine/kinds/answers.h.
inline constexpr Shake OnShake    = Shake::Fight;
inline constexpr After AfterShake = After::Glare;

// The eye glows by itself: in the glare after a fight, and now and then while it rests on you. Then the light is
// never all that the power has.
inline constexpr float GlareGlow     = 0.85f;  // In the glare it glows so much.
inline constexpr float GlareLight    = 0.30f;  // And without a glow too the iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery    = 18.0f;  // By itself not more often than this,
inline constexpr float EmberFrom     = 0.03f;  // so much,
inline constexpr float EmberTo       = 0.50f;
inline constexpr float EmberHeldFrom = 1.4f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 3.8f;
inline constexpr float EmberOutFrom  = 1.5f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 3.0f;
inline constexpr float EmberNarrow   = 0.85f;  // Its lids narrow so far on the way to the glare, at most.

// Which effects its power shows, each as often as the others.
inline constexpr Listed Effects[] = {{"HawkStrike"}, {"RingWave"}, {"Clench"}, {"Glow"}, {"Negative"}};

}  // namespace eyes::feel
