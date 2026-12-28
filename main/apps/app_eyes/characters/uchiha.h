/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: what it does, how often, and how fast. This is the one of the watch as it comes: an
// eye that rests on you, calm and sure of itself, and now and then does something sudden. A pack that names no character
// has plain.h. To make your own, copy this file, change the numbers and name it in a pack. characters/restless.h shows how.
//
// Times are in seconds, and lengths in radii of the iris. "One of so many" and "of a hundred" are what the dice are
// asked. Where the lids stand is a matter of the shape of the eye (styles/), and what shows the power has its numbers
// in its own file (effects/). A picture of the panel takes 0.0168 seconds: where a comment counts pictures, it counts
// them for the number beside it. The rest before the first blink, in which the eye is only a pattern, is no matter of
// character: engine/model/feel.h.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 30;
inline constexpr int AwayOf   = 15;  // Not while it is still awake after a fight.
inline constexpr int AwayMost     = 0;   // It does not get more bored when nobody comes,
inline constexpr float BoredAfter = 120.0f;  // which would take so many seconds.
inline constexpr int StareOf  = 15;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 8;   // Not sooner than EmberEvery.

// A blink.
inline constexpr float LidShut  = 0.085f;  // The lids snap shut in five pictures,
inline constexpr float LidHeld  = 0.05f;   // stay shut for three (a quick blink for less, but for one or more),
inline constexpr float LidOpen  = 0.20f;   // and open in twelve, softly at the end.
inline constexpr float HoldFrom = 2.2f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 5.5f;
inline constexpr int TwiceOf    = 6;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.14f;  // This part more or less time.
inline constexpr int QuickOf       = 20;
inline constexpr float QuickFrom   = 0.60f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.78f;
inline constexpr int SlowOf        = 16;
inline constexpr float SlowFrom    = 1.45f;
inline constexpr float SlowTo      = 2.10f;
inline constexpr int HalfOf        = 12;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 16;
inline constexpr float BriefFrom   = 0.7f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 14;
inline constexpr float LongTo      = 9.5f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 2;     // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 45.0f;
inline constexpr float SnapPace   = 80.0f;  // Lids that fly open,
inline constexpr float LidPace    = 20.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 7.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.030f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.040f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 0.80f;   // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.55f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.15f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.25f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.50f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 0.90f;
inline constexpr float SideLockFrom = 0.40f;  // and stays there this long.
inline constexpr float SideLockTo   = 1.10f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.035f;  // So far at most,
inline constexpr float TinyFrom = 0.45f;   // after so many seconds.
inline constexpr float TinyTo   = 1.40f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.9f;  // Seconds on the way,
inline constexpr float AwayTo       = 1.5f;
inline constexpr float AwayHeldFrom = 0.6f;  // and there.
inline constexpr float AwayHeldTo   = 1.8f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom  = 0.9f;  // It holds that so long,
inline constexpr float StareTo    = 1.5f;
inline constexpr float StareNear  = 0.025f;  // comes this part nearer,
inline constexpr float StareTight = 0.045f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 18.0f;   // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). The weakest tears them open, strains while the power
// shows, and is tired afterwards; the strongest hardly moves them, and takes its time.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {1.00f, 0.55f, 5.6f, true},
    {0.62f, 0.35f, 4.6f, true},
    {0.37f, 0.00f, 3.8f, false},
    {0.16f, 0.00f, 3.2f, false},
};
inline constexpr float CastHoldFrom = 0.30f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.80f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 20;
inline constexpr int StillOf        = 45;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.08f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 45.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 2;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 4;      // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;
// All that it does ends in a blink, and none comes like a clock.
inline constexpr int BlinkOf       = 100;   // Of a hundred rests,
inline constexpr int BlinkEnds     = 100;   // and of a hundred stares, glows and glares.
inline constexpr float BlinkEvery  = 0.0f;  // Above 0: once in this time, and at none of those,
inline constexpr float BlinkSpread = 0.0f;  // so much sooner or later at most.
// After a tap it does not let you wait, and its look jumps to you, and not to the place of the tap first.
inline constexpr float TapWaitFrom = 0.0f;
inline constexpr float TapWaitTo   = 0.0f;
inline constexpr float TapComes    = 0.0f;
inline constexpr float TapLook     = 0.0f;
// Between all that it does, its look rests on you.
inline constexpr float HomeX = 0.0f;
inline constexpr float HomeY = 0.0f;

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.15f;  // From here on the eye fights,
inline constexpr float FightUntil = 0.08f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.10f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.35f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.55f;
// For an eye that is hardly longer than its iris there are four numbers more, as such a fight is hardly seen in it. This
// one is long, and needs none of them.
inline constexpr float FightReach   = 1.0f;  // The look goes so many times as far as in the calm eye.
inline constexpr float FightLids    = 0.0f;  // With each jump the lids come together by this part,
inline constexpr float FightBall    = 0.0f;  // and the ball comes nearer by this part.
inline constexpr uint32_t FightHome = 0;     // Of a hundred jumps so many go back to the middle.
inline constexpr float GlarePace = 8.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 1.4f;  // hold the glare for so long,
inline constexpr float GlareTo   = 2.4f;
inline constexpr float AlertTime = 9.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// Whose pattern turns: a finger turns it like a wheel, and its power and a change may turn it. Else:
// engine/kinds/answers.h.
inline constexpr bool Turns        = true;
inline constexpr Finger OnFinger   = Finger::Look;  // All of this is only for an eye whose pattern does not turn:
inline constexpr float FingerPace  = 14.0f;         // how fast it goes with the finger,
inline constexpr float FingerBack  = 8.0f;          // how fast it comes back,
inline constexpr float FingerFar   = 0.9f;          // how far it goes at most, as a part of how far it looks,
inline constexpr float FingerTight = 0.015f;        // how much its pattern draws together,
inline constexpr bool FingerBlinks = false;         // and what it does when the finger has gone.
inline constexpr bool FingerCasts  = false;

// How far its lids go with a face that an effect gives them, 0 to 1. An Uchiha shows none.
inline constexpr float SmileMost = 0.0f;
inline constexpr float WorryMost = 0.0f;
inline constexpr float AngerMost = 0.0f;
inline constexpr float LaughMost = 0.0f;  // A smile with shut lids.
// And so much of that worry, below 0, or of that anger it has without an effect:
inline constexpr float FightSlant  = 0.0f;  // while it fights, until it has answered to the end,
inline constexpr float ShakenSlant = 0.0f;  // while shaking makes it dizzy or disturbs it, as long,
inline constexpr float RestSlant   = 0.0f;  // and at any other time.
inline constexpr float RestSmile   = 0.0f;  // At such a time it may also smile, by this part of SmileMost.

// What it does while the watch is shaken, and when that is over: engine/kinds/answers.h.
inline constexpr Shake OnShake     = Shake::Fight;
inline constexpr Shake OnShakeHard = Shake::AsWeak;  // However hard it is.
inline constexpr float HardFrom    = 0.60f;          // It would be hard when so much of it has got to the eye.
inline constexpr After AfterShake  = After::Glare;
inline constexpr After AfterShakeHard = After::AsWeak;  // And after hard shaking.
inline constexpr float AfterFrom   = 2.0f;  // Only who gazes or sleeps after it does so for so long,
inline constexpr float AfterTo     = 3.5f;  // to so long.
// Only who gets dizzy, or is knocked out, has a sign in the place of the pattern:
inline constexpr Sign Daze       = Sign::Spiral;  // this one turns while it is dizzy,
inline constexpr float SpinPace  = 1.7f;          // so many times in a second at most,
inline constexpr Sign KnockOut   = Sign::Cross;   // and this one stands there when it is knocked out,
inline constexpr float KnockHeld = 0.9f;          // for so long.
// Only who does not fight has something of these three when the shaking becomes hard.
inline constexpr float SpringOpen  = 0.0f;   // The lids spring open once, so far on the way to wide open,
inline constexpr float SpringHeld  = 0.35f;  // and stay so for so long.
inline constexpr float BlowTight   = 0.0f;   // Unmoved, each blow draws the pattern in by this part,
inline constexpr float BlowGathers = 0.0f;   // and this part of that stays until it is over.

// The eye glows by itself: in the glare after a fight, and now and then while it rests on you. Then the light is
// never all that the power has.
inline constexpr float GlareGlow     = 0.60f;  // In the glare it glows so much.
inline constexpr float GlareLight    = 0.30f;  // And without a glow too the iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery    = 60.0f;  // By itself not more often than this,
inline constexpr float EmberFrom     = 0.45f;  // so much,
inline constexpr float EmberTo       = 0.75f;
inline constexpr float EmberHeldFrom = 1.4f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.5f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.3f;
inline constexpr float EmberNarrow   = 0.35f;  // Its lids narrow so far on the way to the glare, at most.
// How fast the light comes and goes when it glows by itself or in the glare: at 5 most of it is there in half a second.
inline constexpr float GlowIn  = 5.0f;
inline constexpr float GlowOut = 2.2f;

// Only for an eye that is drawn to stand upright (upright in its drawing): how fast it swings back when the finger has
// gone. At 6 a quarter turn takes about a second until the eye sees it stand, at 12 a little more than half of that.
inline constexpr float UprightPace = 6.0f;

// Its upper lid stands where the style says, and hangs no lower.
inline constexpr float Droop = 0.0f;
// Of a lid that hangs so much goes away: 1 takes it all the way up, 0 leaves it where it hangs.
inline constexpr float LiftAtTap   = 1.0f;  // At a tap, until the power shows,
inline constexpr float LiftAtPower = 1.0f;  // while it shows its power, and for AlertTime after it,
inline constexpr float LiftInFight = 1.0f;  // and in a fight and its glare.

// Small things that it does by itself, now and then: it has none.
inline constexpr int GestureOf      = 0;      // Of a hundred times,
inline constexpr float GestureEvery = 20.0f;  // and not sooner than this after the last one.
inline constexpr Listed Gestures[]  = {{"none"}};

// Which effects its power shows: every one that its pack builds and the eye can show, each as often as the others.
inline constexpr Listed Effects[] = {{"every"}};

// Its change into the next eye: none of its own. The pack says it by the kinds of the two eyes.
inline constexpr Named Changes[] = {{"none"}};

}  // namespace eyes::feel
