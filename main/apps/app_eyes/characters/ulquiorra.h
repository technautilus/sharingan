/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Ulquiorra's, of Bleach, who feels nothing and sees everything. His look rests on you for a
// long time. About every ten to fifteen seconds it jumps to a point beside you, holds that as if to measure it, and
// jumps back, and the lids stay where they are. He blinks seldom, slowly and once. A tap changes nothing in his face:
// after a pause comes his power, and the lids take no part. Only very hard shaking moves him. packs/espada/README.md
// says where he is known from, and characters/uchiha.h what each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 65;
inline constexpr int AwayOf   = 0;  // Not while it is still awake after a fight.
inline constexpr int StareOf  = 6;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 0;  // Not sooner than EmberEvery.

// A blink.
inline constexpr float LidShut  = 0.130f;  // The lids come down in eight pictures,
inline constexpr float LidHeld  = 0.08f;   // stay shut for five,
inline constexpr float LidOpen  = 0.34f;   // and open in twenty, softly at the end.
inline constexpr float HoldFrom = 6.0f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 11.0f;
inline constexpr int TwiceOf    = 1000;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.08f;  // This part more or less time.
inline constexpr int QuickOf       = 0;
inline constexpr float QuickFrom   = 0.60f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.78f;
inline constexpr int SlowOf        = 55;
inline constexpr float SlowFrom    = 1.30f;
inline constexpr float SlowTo      = 1.90f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.30f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.50f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 3.0f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 15;
inline constexpr float LongTo      = 17.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 1000;   // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 34.0f;
inline constexpr float SnapPace   = 30.0f;  // Lids that fly open,
inline constexpr float LidPace    = 13.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 5.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.040f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.055f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 2.00f;   // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.30f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.15f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.40f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.90f;
inline constexpr float SideFrom     = 0.55f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 0.80f;
inline constexpr float SideLockFrom = 1.50f;  // and stays there this long.
inline constexpr float SideLockTo   = 2.50f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.006f;  // So far at most,
inline constexpr float TinyFrom = 2.00f;   // after so many seconds.
inline constexpr float TinyTo   = 5.00f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 1.4f;  // Seconds on the way,
inline constexpr float AwayTo       = 2.4f;
inline constexpr float AwayHeldFrom = 1.6f;  // and there.
inline constexpr float AwayHeldTo   = 4.0f;
// The stare: suddenly it is on you, and the lids fly wide open. His never do: StareEvery is longer than CastEvery, and
// CastOf is 1, so each stare is the beginning of the power.
inline constexpr float StareFrom  = 0.9f;  // It holds that so long,
inline constexpr float StareTo    = 1.5f;
inline constexpr float StareNear  = 0.008f;  // comes this part nearer: hardly a pixel,
inline constexpr float StareTight = 0.0f;    // and its pattern draws together by this part.
inline constexpr float StareEvery = 60.0f;   // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). The weakest tears them open, strains while the power
// shows, and is tired afterwards; the strongest hardly moves them, and takes its time.
inline constexpr Power Powers[] = {
    // By the kinds of his pack: his first form, and the second release. It has no more than these two.
    {0.00f, 0.00f, 4.0f, false},
    {0.00f, 0.00f, 3.6f, false},
    {0.00f, 0.00f, 3.6f, false},
    {0.00f, 0.00f, 3.6f, false},
};
inline constexpr float CastHoldFrom = 0.70f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 1.30f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.0f;   // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 1.0f;   // and the stare before the power is no shorter for that.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.06f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 30.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 1;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 0;      // One Cero, and nothing after it.

// What is around a use of his power: nothing. No blink and no look aside says that he has noticed, and no blink ends
// it.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// What he does by himself: he looks you over.
inline constexpr int GestureOf      = 18;     // Of a hundred times,
inline constexpr float GestureEvery = 24.0f;  // and not sooner than this after the last one.
inline constexpr Listed Gestures[]  = {{"Appraise"}};

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.15f;  // From here on he takes it for shaking,
inline constexpr float FightUntil = 0.08f;  // until it is weaker than this.
inline constexpr float LockFrom   = 0.45f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.60f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.30f;
inline constexpr float GlarePace = 3.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 1.0f;  // hold the glare for so long,
inline constexpr float GlareTo   = 1.8f;
inline constexpr float AlertTime = 0.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// What it does while the watch is shaken, and when that is over: engine/kinds/answers.h.
// Shaking does not move him, however hard it is. He looks at you, and when it is over he blinks once, slowly.
inline constexpr Shake OnShake     = Shake::Unmoved;
inline constexpr Shake OnShakeHard = Shake::AsWeak;
inline constexpr After AfterShake  = After::SlowBlink;

// The eye glows by itself: in the glare after a fight, and now and then while it rests on you. Then the light is
// never all that the power has.
inline constexpr float GlareGlow = 0.0f;  // In the glare it glows so much.
inline constexpr float GlareLight =
    0.0f;  // And his iris is no lighter with narrow lids: no source shows his eyes shining.
inline constexpr float EmberEvery    = 60.0f;  // By itself not more often than this,
inline constexpr float EmberFrom     = 0.45f;  // so much,
inline constexpr float EmberTo       = 0.75f;
inline constexpr float EmberHeldFrom = 1.4f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.5f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.3f;
inline constexpr float EmberNarrow   = 0.35f;  // Its lids narrow so far on the way to the glare, at most.

// Whether its pattern turns, and what it does under a finger: engine/kinds/answers.h.
// The slit stands. The look goes with the finger, slowly and exactly, and is back on you as soon as it is gone.
inline constexpr bool Turns        = false;
inline constexpr Finger OnFinger   = Finger::Look;
inline constexpr float FingerPace  = 6.0f;   // So fast it goes with the finger,
inline constexpr float FingerBack  = 20.0f;  // and back.
inline constexpr float FingerFar   = 1.0f;   // As far as he looks at most.
inline constexpr float FingerTight = 0.0f;   // He shows nothing when it comes,
inline constexpr bool FingerBlinks = false;  // and nothing when it goes.
inline constexpr bool FingerCasts  = false;

// What his power shows: his Cero, and nothing else.
inline constexpr Listed Effects[] = {{"Cero"}};

}  // namespace eyes::feel
