/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of Gaara, who does not sleep: the beast in him would take his body. He rests on you and nothing moves.
// His lids never sink, and he never blinks. Seldom his look is somewhere else at once, and stays there: now and then it
// is up at the moon. At a tap nothing happens at first; then his power comes, without haste and without his lids. Weak
// shaking does not reach him. Hard shaking does, and it takes him long to be calm again. Who he is, with the sources:
// packs/gaara/README.md, "Profile". characters/uchiha.h is the character of the watch, and says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What the eye does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself;
// the other times it rests on you. He never loses interest, and does not glow. His stare is the beginning
// of his power, every time: so his sand comes by itself, but not often.
inline constexpr int GlanceOf = 10;
inline constexpr int AwayOf   = 0;   // Not while it is still awake after a fight.
inline constexpr int StareOf  = 14;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 0;   // Not sooner than EmberEvery.
// At night he sits awake and looks at the moon.
inline constexpr int GestureOf      = 30;     // Of a hundred times, so often it does something small of its own,
inline constexpr float GestureEvery = 45.0f;  // not sooner than so long after the last one.

// He never blinks: he does not sleep, and no blink opens the eye either. The times of a blink are those of a quick one.
inline constexpr int BlinkOf       = 0;       // Of a hundred rests so many end in a blink,
inline constexpr int BlinkEnds     = 0;       // and of a hundred stares and glares.
inline constexpr float LidShut     = 0.034f;  // Seconds in which the lids shut,
inline constexpr float LidHeld     = 0.03f;   // stay shut (a quick blink for less),
inline constexpr float LidOpen     = 0.07f;   // and open, softly at the end.
inline constexpr float HoldFrom    = 16.0f;   // Seconds that the eye rests on you before it does something else,
inline constexpr float HoldTo      = 22.0f;
inline constexpr int TwiceOf       = 1000;  // and one of so many blinks comes twice.
inline constexpr float BlinkVaries = 0.1f;  // This part more or less time.
inline constexpr int QuickOf       = 100;
inline constexpr float QuickFrom   = 0.6f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.7f;
inline constexpr int SlowOf        = 0;
inline constexpr float SlowFrom    = 1.45f;
inline constexpr float SlowTo      = 1.8f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 0.7f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 0;
inline constexpr float LongTo      = 22.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 1000;   // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 45.0f;
inline constexpr float SnapPace   = 80.0f;  // Lids that fly open,
inline constexpr float LidPace    = 20.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 3.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.017f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.012f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 100.0f;  // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.0f;    // which closes the lid this far,
inline constexpr float DipTime      = 0.15f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.25f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.6f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 2.5f;  // and stays there this long.
inline constexpr float SideLockTo   = 5.0f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.004f;  // So far at most,
inline constexpr float TinyFrom = 3.0f;    // after so many seconds.
inline constexpr float TinyTo   = 9.0f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.9f;  // Seconds on the way,
inline constexpr float AwayTo       = 1.5f;
inline constexpr float AwayHeldFrom = 0.6f;  // and there.
inline constexpr float AwayHeldTo   = 1.8f;
// The stare is the beginning of his power (CastOf), and his lids do not move for it.
inline constexpr float StareFrom  = 2.0f;  // It lasts so long,
inline constexpr float StareTo    = 4.0f;
inline constexpr float StareNear  = 0.0f;   // never comes nearer,
inline constexpr float StareTight = 0.02f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 60.0f;  // Not more often than this.

// The power. The lids take no part in it. Nothing happens at first, and then it comes slowly. It does not tire him.
// The four lines are for the four kinds of eye: he is the same in each.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {0.00f, 0.00f, 2.6f, false},
    {0.00f, 0.00f, 2.6f, false},
    {0.00f, 0.00f, 2.6f, false},
    {0.00f, 0.00f, 2.6f, false},
};
inline constexpr float TapWaitFrom =
    0.4f;  // After a tap nothing happens yet for so long: also his look stays where it is.
inline constexpr float TapWaitTo    = 0.8f;
inline constexpr float CastHoldFrom = 0.8f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 1.2f;
// Of a hundred times, so often the lids open for it, and so often they hardly move. The other times they narrow.
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float OpenLeast    = 0.25f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.0f;   // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 1.0f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.1f;   // The eye is this part faster or slower.
inline constexpr float CastEvery    = 45.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 1;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 0;      // One time in so many a second effect follows the first. 0: never.

// Nothing is around a use of his power: no blink and no look aside before it, and no blink after it.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// A finger does not turn the eye, and he does not look at it. The sand holds it off: the iris draws in a little.
inline constexpr float FingerTight = 0.10f;

// The fight. How hard the watch is shaken is a number from 0 to 1.
// Weak shaking does not reach him: the sand holds it off, and he is not alarmed afterwards either. So it counts only
// from where shaking is hard (HardFrom). That the sand is seen to close then is not possible yet. Hard shaking tears
// him open: the lids fly wide (UpperAlert of styles/gaara.h), and the look trembles on the spot. They stay wide for
// long after it. The glare is what keeps him awake, and it is so short and slow that his lids do not narrow for it.
inline constexpr float FightFrom  = 0.60f;  // From here on the eye takes the watch as shaken,
inline constexpr float HardFrom   = 0.60f;  // and as hard shaking when so much of it has got to him,
inline constexpr float FightUntil = 0.08f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.07f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.12f;  // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear  = 0.3f;
inline constexpr float FightReach = 0.2f;  // And the corners are so near here that he does not look about: he trembles.
inline constexpr float GlarePace  = 1.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom  = 0.0f;  // hold the glare for so long,
inline constexpr float GlareTo    = 0.0f;
inline constexpr float AlertTime  = 30.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// What it does when something happens: engine/kinds/events.h.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"MoonGaze"}}},
    // What his power shows: the sand, and seldom the beast in him, held back.
    {On::Tap,             Does::Power, {{"SandCoffin", 5}, {"Clench"}}},
    {On::Finger,          Does::Nothing},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Glare},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on

// No light, neither in the glare after a fight nor by itself.
inline constexpr float GlareGlow  = 0.0f;   // In the glare it glows so much.
inline constexpr float GlareLight = 0.0f;   // And without a glow too the iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery = 60.0f;  // By itself not more often than this,
inline constexpr float EmberFrom  = 0.0f;   // so much,
inline constexpr float EmberTo    = 0.0f;
inline constexpr float EmberHeldFrom = 1.4f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.5f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.3f;
inline constexpr float EmberNarrow   = 0.0f;  // Its lids narrow so far on the way to the glare, at most.

inline constexpr std::string_view Never[] = {"Heartbeat", "Negative", "light", "tires", "looks away", "turns"};

}  // namespace eyes::feel
