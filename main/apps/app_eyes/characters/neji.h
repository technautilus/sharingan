/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of Neji Hyuga in the Chunin Exams: he reads you. His look lies on you and never goes aside, for he sees
// nearly all around himself anyway. Now and then it comes a small pull nearer, and his lids do not move for it. His
// blinks are rare, quick and all alike. A tap does not startle him, and weak shaking does nothing. His profile, with
// its sources, is on the page of the pack byakugan.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks.
inline constexpr int GlanceOf = 0;   // Never.
inline constexpr int AwayOf   = 0;   // Never.
inline constexpr int StareOf  = 48;  // He reads you: not sooner than StareEvery after the last time.
inline constexpr int EmberOf  = 0;   // Never.

// A blink, in seconds: the lids shut, stay shut, and open. Then how long it rests on you before the next one.
inline constexpr float LidShut     = 0.055f;  // Shut in three pictures,
inline constexpr float LidHeld     = 0.036f;  // for two,
inline constexpr float LidOpen     = 0.1f;    // and open in six.
inline constexpr float HoldFrom    = 5.0f;
inline constexpr float HoldTo      = 9.0f;
inline constexpr int TwiceOf       = 1000;  // One is enough.
inline constexpr float BlinkVaries = 0.0f;  // Every blink is like the last one.
inline constexpr int QuickOf       = 0;
inline constexpr float QuickFrom   = 1.0f;
inline constexpr float QuickTo     = 1.0f;
inline constexpr int SlowOf        = 0;
inline constexpr float SlowFrom    = 1.0f;
inline constexpr float SlowTo      = 1.0f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;
inline constexpr float HalfTo      = 0.7f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 6.0f;
inline constexpr int LongOf        = 25;
inline constexpr float LongTo      = 14.0f;
inline constexpr int LongTwiceOf   = 1000;

// How fast the lids move.
inline constexpr float FollowPace = 50.0f;
inline constexpr float SnapPace   = 24.0f;
inline constexpr float LidPace    = 20.0f;
inline constexpr float SettlePace = 6.0f;

// The look: its jumps, a glance to the side, and the tiny jumps while it holds a point.
inline constexpr float JumpLeast    = 0.024f;
inline constexpr float JumpEach     = 0.03f;
inline constexpr float BlinkJump    = 100.0f;  // No jump is so far: his lids do not move with his look.
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float DipTime      = 0.1f;
inline constexpr float PauseFrom    = 0.3f;
inline constexpr float PauseTo      = 0.5f;
inline constexpr float SideFrom     = 0.0f;  // The glance after the first blink of an eye goes nowhere, too.
inline constexpr float SideTo       = 0.0f;
inline constexpr float SideLockFrom = 0.2f;
inline constexpr float SideLockTo   = 0.3f;
inline constexpr float TinyJump     = 0.02f;  // All that moves while he looks at you. Without it he would be a picture.
inline constexpr float TinyFrom     = 1.1f;
inline constexpr float TinyTo       = 2.6f;

// The look goes away slowly, the lids sink with it, and one jump brings it back.
inline constexpr float AwayFrom     = 1.0f;
inline constexpr float AwayTo       = 1.0f;
inline constexpr float AwayHeldFrom = 1.0f;
inline constexpr float AwayHeldTo   = 1.0f;

// The stare.
inline constexpr float StareFrom = 1.6f;
inline constexpr float StareTo   = 2.6f;
inline constexpr float StareNear =
    0.055f;  // One small pull nearer. The lids stay: UpperWide of his style is as at rest.
inline constexpr float StareTight = 0.02f;
inline constexpr float StareEvery = 13.0f;

// The power. The four lines are the same: this is one person, whatever kind the eye is of.
inline constexpr Power Powers[] = {
    // The lids do nothing for his power.
    {0.0f, 0.0f, 5.0f, false},
    {0.0f, 0.0f, 5.0f, false},
    {0.0f, 0.0f, 5.0f, false},
    {0.0f, 0.0f, 5.0f, false},
};
inline constexpr float CastHoldFrom = 0.25f;  // He does not need long.
inline constexpr float CastHoldTo   = 0.45f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float OpenLeast    = 0.0f;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float NarrowWeak   = 0.0f;
inline constexpr float NarrowStrong = 0.0f;
inline constexpr float NarrowLeast  = 0.0f;
inline constexpr float PaceVaries   = 0.02f;
inline constexpr float CastEvery    = 60.0f;  // By himself now and then: he looks through you.
inline constexpr int CastOf         = 3;
inline constexpr float CastAgain    = 0.2f;
inline constexpr int FollowOf       = 0;  // One effect is all that he has.

// What is around a use of his power: nothing. He neither looks aside nor blinks, before it or after it.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// What he does by himself now and then: he has read you, and judges.
inline constexpr int GestureOf      = 14;     // Of a hundred next things so many are this one,
inline constexpr float GestureEvery = 35.0f;  // and not sooner than this after the last one.
inline constexpr Listed Gestures[]  = {{"Verdict"}};

// How far his lids go with it: a cold line, and no rage. He does not smile since his father died, and does not worry.
inline constexpr float SmileMost = 0.0f;
inline constexpr float LaughMost = 0.0f;
inline constexpr float WorryMost = 0.0f;
inline constexpr float AngerMost = 0.45f;

// The watch is shaken: how hard is a number from 0 to 1.
inline constexpr float FightFrom  = 0.15f;
inline constexpr float FightUntil = 0.08f;
inline constexpr float LockFrom   = 0.1f;  // Then short, exact jumps, one for each blow.
inline constexpr float LockTo     = 0.24f;
inline constexpr float FightNear  = 0.7f;
// His eye is nearly as long as its iris: so each jump goes further than his style says, or nobody would see it. The lids
// and the ball only twitch with it. The jump is what counts: short in time, and exact.
inline constexpr float FightReach = 1.8f;
inline constexpr float FightLids  = 0.08f;
inline constexpr float FightBall  = 0.02f;
inline constexpr float GlarePace  = 14.0f;
inline constexpr float GlareFrom  = 1.2f;  // He has you again at once.
inline constexpr float GlareTo    = 1.8f;
inline constexpr float AlertTime  = 0.0f;

// What he does when it is shaken.
inline constexpr Shake OnShake     = Shake::Unmoved;  // Weakly: nothing.
inline constexpr Shake OnShakeHard = Shake::Fight;    // Hard: short, exact jumps, one for each blow.
inline constexpr After AfterShake  = After::Blink;    // After weak shaking one quick blink.

// After hard shaking he has you again: a cold glare, without a light.
inline constexpr After AfterShakeHard = After::Glare;

// His lids are as cold in it as when he judges, from the first blow on.
inline constexpr float FightSlant  = 1.0f;
inline constexpr float ShakenSlant = 0.0f;
inline constexpr float RestSlant   = 0.0f;

// A finger does nothing. He has seen it coming.
inline constexpr int Turns         = 0;
inline constexpr Finger OnFinger   = Finger::Nothing;
inline constexpr float FingerPace  = 14.0f;  // With Nothing these say nothing.
inline constexpr float FingerBack  = 8.0f;
inline constexpr float FingerFar   = 0.0f;
inline constexpr float FingerTight = 0.0f;
inline constexpr int FingerBlinks  = 0;
inline constexpr int FingerCasts   = 0;

// Its light.
inline constexpr float GlareGlow     = 0.0f;     // No light.
inline constexpr float GlareLight    = 0.0f;     // Not in his glare either.
inline constexpr float EmberEvery    = 3600.0f;  // Never: EmberOf is 0. So the others down here say nothing.
inline constexpr float EmberFrom     = 0.0f;
inline constexpr float EmberTo       = 0.0f;
inline constexpr float EmberHeldFrom = 1.0f;
inline constexpr float EmberHeldTo   = 1.0f;
inline constexpr float EmberOutFrom  = 1.0f;
inline constexpr float EmberOutTo    = 1.0f;
inline constexpr float EmberNarrow   = 0.0f;
inline constexpr float UprightPace   = 9.0f;  // His pupil is upright again soon.

// What his power shows: he sees far, and nothing else. No light, ever.
inline constexpr Listed Effects[] = {{"Farsight"}};

// What he never does: the profile says why.
inline constexpr std::string_view Never[] = {"SoftBeats", "Glow", "Negative", "light", "looks away", "tires", "turns"};

}  // namespace eyes::feel
