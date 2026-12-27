/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of Orochimaru: a snake that waits, and enjoys it. He rests on you for a long time and the look does not
// wander. Now and then he smiles a little with narrowed eyes, and lets go; every blink is slow. When he looks aside he
// glides there, and glides back to you. A tap does not startle him: he narrows, and lets you wait before he strikes.
// Shaking does not move him. Who he is, with the sources: packs/orochimaru/README.md, "Profiles".
// characters/uchiha.h is the character of the watch, and says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What the eye does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself;
// the other times it rests on you, and blinks. He never loses interest. His stare is the beginning of his power, every
// time: so it comes by itself, but not often. His pleasure is a gesture: the lids narrow, stay so, and let go.
inline constexpr int GlanceOf       = 12;
inline constexpr int AwayOf         = 0;      // Not while it is still awake after a fight.
inline constexpr int StareOf        = 8;      // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf        = 0;      // Not sooner than EmberEvery.
inline constexpr int GestureOf      = 40;     // Of a hundred times, so often it does something small of its own,
inline constexpr float GestureEvery = 20.0f;  // not sooner than so long after the last one.
inline constexpr Listed Gestures[]  = {{"Relish"}};
// He smiles by a third of what lids can do. They do not worry, and what he does in anger was not looked for.
inline constexpr float SmileMost = 0.33f;
inline constexpr float LaughMost = 0.0f;
inline constexpr float WorryMost = 0.0f;
inline constexpr float AngerMost = 0.0f;

// A blink.
inline constexpr float LidShut  = 0.22f;  // Seconds in which the lids shut,
inline constexpr float LidHeld  = 0.12f;  // stay shut (a quick blink for less),
inline constexpr float LidOpen  = 0.7f;   // and open, softly at the end.
inline constexpr float HoldFrom = 8.0f;   // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 16.0f;
inline constexpr int TwiceOf    = 1000;  // and one of so many blinks comes twice.
// Every blink is a slow one. Of a hundred, so many are slower still, and so many are only half: the lids sink and come
// up again. None is quick, and he never blinks twice, or again after a moment. More often than others he looks at you
// for a long time without a blink.
inline constexpr float BlinkVaries = 0.1f;  // This part more or less time.
inline constexpr int QuickOf       = 0;
inline constexpr float QuickFrom   = 0.60f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.78f;
inline constexpr int SlowOf        = 40;
inline constexpr float SlowFrom    = 1.2f;
inline constexpr float SlowTo      = 1.6f;
inline constexpr int HalfOf        = 30;
inline constexpr float HalfFrom    = 0.35f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.6f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 0.7f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 35;
inline constexpr float LongTo      = 28.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 1000;   // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 45.0f;
inline constexpr float SnapPace   = 12.0f;  // Lids that fly open,
inline constexpr float LidPace    = 8.0f;   // that change in the ordinary way,
inline constexpr float SettlePace = 3.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.2f;    // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.55f;   // and so many more for each radius.
inline constexpr float BlinkJump    = 100.0f;  // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.55f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.15f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.25f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.35f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 0.8f;
inline constexpr float SideLockFrom = 1.5f;  // and stays there this long.
inline constexpr float SideLockTo   = 4.0f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.006f;  // So far at most,
inline constexpr float TinyFrom = 3.0f;    // after so many seconds.
inline constexpr float TinyTo   = 8.0f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.9f;  // Seconds on the way,
inline constexpr float AwayTo       = 1.5f;
inline constexpr float AwayHeldFrom = 0.6f;  // and there.
inline constexpr float AwayHeldTo   = 1.8f;
// The stare is the beginning of his power (CastOf), so his lids narrow for it and do not fly open.
inline constexpr float StareFrom  = 1.2f;  // It lasts so long,
inline constexpr float StareTo    = 2.0f;
inline constexpr float StareNear  = 0.035f;  // comes this part nearer,
inline constexpr float StareTight = 0.0f;    // and its pattern draws together by this part: not here, but in his power.
inline constexpr float StareEvery = 60.0f;   // Not more often than this.

// The power. His lids narrow for it every time, and he waits longer than you expect before he strikes. It costs him
// nothing. The four lines are for the four kinds of eye: he is the same in each.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {0.00f, 0.00f, 3.4f, false},
    {0.00f, 0.00f, 3.4f, false},
    {0.00f, 0.00f, 3.4f, false},
    {0.00f, 0.00f, 3.4f, false},
};
inline constexpr float CastHoldFrom = 1.0f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 2.2f;
inline constexpr float TapComes     = 0.5f;  // A tap does not startle him: his look glides to you in this time.
// Of a hundred times, so often the lids open for it, and so often they hardly move. The other times they narrow.
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.75f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.75f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.6f;   // and this part of it or more.
inline constexpr float PaceVaries   = 0.15f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 45.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 1;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 0;      // One time in so many a second effect follows the first. 0: never.

// Nothing is around a use of his power: no blink and no look aside before it, and no blink after it.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// A finger does not turn the eye. He follows it with his look, slowly, as a snake follows what moves.
inline constexpr Finger OnFinger  = Finger::Look;
inline constexpr float FingerPace = 3.0f;
inline constexpr float FingerBack = 2.0f;

// The fight. How hard the watch is shaken is a number from 0 to 1.
// He does not fight: shaking does not move him, and a slow blink is all that he has for it afterwards. When it gets
// hard his lids spring open once, and the look stays on you.
inline constexpr float FightFrom  = 0.15f;  // From here on the eye takes the watch as shaken,
inline constexpr float FightUntil = 0.08f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.4f;   // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.8f;   // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear = 0.25f;
inline constexpr float GlarePace = 3.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 2.5f;  // hold the glare for so long,
inline constexpr float GlareTo   = 4.5f;
inline constexpr float AlertTime = 0.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// What it does while the watch is shaken, and when that is over: engine/kinds/answers.h.
inline constexpr Shake OnShake        = Shake::Unmoved;
inline constexpr Shake OnShakeHard    = Shake::AsWeak;
inline constexpr After AfterShake     = After::SlowBlink;
inline constexpr After AfterShakeHard = After::Gesture;  // And he smiles with narrowed eyes again.
inline constexpr float SpringOpen     = 0.8f;            // So far on the way to wide open,
inline constexpr float SpringHeld     = 0.6f;            // for so many seconds.

// No light, neither in the glare after a fight nor by itself: nothing in his story shows one in his eyes.
inline constexpr float GlareGlow  = 0.0f;   // In the glare it glows so much.
inline constexpr float GlareLight = 0.0f;   // And without a glow too the iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery = 14.0f;  // By itself not more often than this,
inline constexpr float EmberFrom  = 0.0f;   // so much,
inline constexpr float EmberTo    = 0.0f;
inline constexpr float EmberHeldFrom = 2.5f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 5.0f;
inline constexpr float EmberOutFrom  = 1.0f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.0f;
inline constexpr float EmberNarrow   = 0.75f;  // Its lids narrow so far on the way to the glare, at most.

// What his power shows: the strike of the snake, and less often he only fixes you. His heart does not beat for anybody.
inline constexpr Listed Effects[]         = {{"Strike", 3}, {"KillingIntent"}};
inline constexpr std::string_view Never[] = {"Heartbeat", "Glow", "Negative", "light", "turns"};

}  // namespace eyes::feel
