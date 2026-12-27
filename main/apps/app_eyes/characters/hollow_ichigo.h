/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: that of the Hollow in Ichigo, of Bleach. He has no rest and no rhythm: he looks at you for
// less than two seconds, his look darts to a corner and is back before you expect it, he blinks fast and unevenly,
// sometimes twice, and now and then he laughs with nobody near. A tap is what he has been waiting for. Shake him and he
// likes it: he hardly glares afterwards. packs/hollow/README.md says where he is known from, and characters/uchiha.h
// what each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 52;
inline constexpr int AwayOf   = 0;   // He never loses interest.
inline constexpr int StareOf  = 24;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 0;   // Not sooner than EmberEvery.

// A blink.
inline constexpr float LidShut  = 0.060f;  // The lids snap shut in four pictures,
inline constexpr float LidHeld  = 0.035f;  // stay shut for two (a quick blink for one),
inline constexpr float LidOpen  = 0.13f;   // and open in eight.
inline constexpr float HoldFrom = 0.6f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 1.9f;
inline constexpr int TwiceOf    = 6;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.38f;  // This part more or less time.
inline constexpr int QuickOf       = 55;
inline constexpr float QuickFrom   = 0.62f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.85f;
inline constexpr int SlowOf        = 0;
inline constexpr float SlowFrom    = 1.30f;
inline constexpr float SlowTo      = 1.70f;
inline constexpr int HalfOf        = 14;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 28;
inline constexpr float BriefFrom   = 0.25f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 0;
inline constexpr float LongTo      = 13.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 2;      // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 60.0f;
inline constexpr float SnapPace   = 95.0f;  // Lids that fly open,
inline constexpr float LidPace    = 26.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 6.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.020f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.028f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 2.00f;   // No jump is so far: the lids do not move with it.
inline constexpr float BlinkDip     = 0.30f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.10f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.10f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.30f;
inline constexpr float SideFrom     = 0.80f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 0.10f;  // and stays there this long.
inline constexpr float SideLockTo   = 0.55f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.060f;  // So far at most,
inline constexpr float TinyFrom = 0.25f;   // after so many seconds.
inline constexpr float TinyTo   = 1.10f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.9f;  // Seconds on the way,
inline constexpr float AwayTo       = 1.5f;
inline constexpr float AwayHeldFrom = 0.6f;  // and there.
inline constexpr float AwayHeldTo   = 1.8f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom  = 1.0f;  // It holds that so long,
inline constexpr float StareTo    = 2.6f;
inline constexpr float StareNear  = 0.045f;  // comes this part nearer,
inline constexpr float StareTight = 0.070f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 7.0f;    // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). The weakest tears them open, strains while the power
// shows, and is tired afterwards; the strongest hardly moves them, and takes its time.
inline constexpr Power Powers[] = {
    // His pack has one kind of eye, so the first line counts.
    {0.95f, 0.50f, 5.4f, false},
    {0.95f, 0.50f, 5.4f, false},
    {0.95f, 0.50f, 5.4f, false},
    {0.95f, 0.50f, 5.4f, false},
};
inline constexpr float CastHoldFrom = 0.04f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.20f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float OpenLeast    = 0.75f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.0f;   // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.08f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 18.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 2;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 0;      // One laugh, and he is there.

// What is around a use of his power: nothing before it, for he has waited for the tap. Of three so many end in a blink.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 1;

// What he does by himself: he laughs with nobody near. He does it too when the shaking is over.
inline constexpr int GestureOf      = 12;     // Of a hundred times,
inline constexpr float GestureEvery = 16.0f;  // and not sooner than this after the last one.
inline constexpr Listed Gestures[]  = {{"Snicker"}};

// How far his lids go with a face: engine/play/track.h. He grins and laughs, and in a fight he rages.
inline constexpr float SmileMost = 0.50f;  // Higher, and the lid is over his pupil.
inline constexpr float LaughMost = 1.00f;
inline constexpr float WorryMost = 0.00f;
inline constexpr float AngerMost = 0.70f;

// The fight. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.12f;  // From here on the eye fights,
inline constexpr float FightUntil = 0.06f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.05f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.18f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.90f;
inline constexpr float GlarePace = 11.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 0.2f;   // hold the glare for so long,
inline constexpr float GlareTo   = 0.7f;
inline constexpr float AlertTime = 14.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// What it does while the watch is shaken, and when that is over: engine/kinds/answers.h.
// Shaken weakly he likes it, and laughs for as long as it lasts. Shaken hard he fights, and laughs when it is over.
inline constexpr Shake OnShake        = Shake::Gesture;
inline constexpr Shake OnShakeHard    = Shake::Fight;
inline constexpr float HardFrom       = 0.60f;
inline constexpr After AfterShake     = After::Blink;
inline constexpr After AfterShakeHard = After::Gesture;
inline constexpr float FightSlant  = 1.0f;

// The eye glows by itself: in the glare after a fight, and now and then while it rests on you. Then the light is
// never all that the power has.
inline constexpr float GlareGlow  = 0.0f;   // In the glare it glows so much.
inline constexpr float GlareLight = 0.0f;   // And his iris is no lighter with narrow lids: no source gives him a light.
inline constexpr float EmberEvery = 35.0f;  // By itself not more often than this,
inline constexpr float EmberFrom  = 0.45f;  // so much,
inline constexpr float EmberTo    = 0.75f;
inline constexpr float EmberHeldFrom = 1.4f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.5f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.3f;
inline constexpr float EmberNarrow   = 0.35f;  // Its lids narrow so far on the way to the glare, at most.

// Whether its pattern turns, and what it does under a finger: engine/kinds/answers.h.
// He shakes and does not spin. A finger does not lead him: the look is there before you expect it. That it runs ahead
// of the finger and waits for it is not possible yet.
inline constexpr bool Turns        = false;
inline constexpr Finger OnFinger   = Finger::Look;
inline constexpr float FingerPace  = 45.0f;  // So fast it goes with the finger,
inline constexpr float FingerBack  = 30.0f;  // and back.
inline constexpr float FingerFar   = 1.0f;   // As far as he looks at most.
inline constexpr float FingerTight = 0.03f;  // His iris jumps together when it comes.
inline constexpr bool FingerBlinks = false;
inline constexpr bool FingerCasts  = false;

// What his power shows: he laughs, and then he is there.
inline constexpr Listed Effects[] = {{"Laugh"}};

}  // namespace eyes::feel
