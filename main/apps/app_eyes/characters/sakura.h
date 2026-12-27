/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of Sakura: open, warm, and worried about others. She looks aside often and briefly, to one side and to
// the other, as if to see how somebody is, and is back with you; now and then she is worried, and then smiles. Her
// blinks are light and soft, one at a time. A tap startles her: the lids go up, and the lower one comes back firmly
// while her power shows. The least shaking worries her, and she looks quickly to all sides; then she blinks, and looks
// at you. Who she is, with the sources: packs/orochimaru/README.md, "Profiles". characters/uchiha.h is the character of
// the watch, and says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What the eye does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself;
// the other times it rests on you, and blinks. She does not lose interest, and does not glow. Her stare is short: wide,
// worried lids.
inline constexpr int GlanceOf = 44;
inline constexpr int AwayOf   = 0;   // Not while it is still awake after a fight.
inline constexpr int StareOf  = 12;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 0;   // Not sooner than EmberEvery.
// Somebody is on her mind: she looks aside, worried, and is relieved.
inline constexpr int GestureOf      = 16;     // Of a hundred times, so often it does something small of its own,
inline constexpr float GestureEvery = 25.0f;  // not sooner than so long after the last one.
inline constexpr Listed Gestures[]  = {{"Concern"}};
// She worries and decides with all that lids can do, and smiles by a half.
inline constexpr float SmileMost = 0.5f;
inline constexpr float LaughMost = 0.0f;
inline constexpr float WorryMost = 1.0f;
inline constexpr float AngerMost = 1.0f;

// A blink.
inline constexpr float LidShut  = 0.08f;   // Seconds in which the lids shut,
inline constexpr float LidHeld  = 0.045f;  // stay shut (a quick blink for less),
inline constexpr float LidOpen  = 0.24f;   // and open, softly at the end.
inline constexpr float HoldFrom = 1.6f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 4.0f;
inline constexpr int TwiceOf    = 40;  // and one of so many blinks comes twice.
// Her blinks are light, and nearly always come alone. None is only half: she does not look at you from under her lids.
// Now and then she blinks again after a moment.
inline constexpr float BlinkVaries = 0.14f;  // This part more or less time.
inline constexpr int QuickOf       = 20;
inline constexpr float QuickFrom   = 0.65f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.8f;
inline constexpr int SlowOf        = 8;
inline constexpr float SlowFrom    = 1.3f;
inline constexpr float SlowTo      = 1.6f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 24;
inline constexpr float BriefFrom   = 0.6f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 4;
inline constexpr float LongTo      = 6.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 40;    // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 45.0f;
inline constexpr float SnapPace   = 80.0f;  // Lids that fly open,
inline constexpr float LidPace    = 18.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 8.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.028f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.035f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 1.1f;    // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.55f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.15f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.25f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.45f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.25f;  // and stays there this long.
inline constexpr float SideLockTo   = 0.9f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.04f;  // So far at most,
inline constexpr float TinyFrom = 0.35f;  // after so many seconds.
inline constexpr float TinyTo   = 1.1f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.7f;  // Seconds on the way,
inline constexpr float AwayTo       = 1.2f;
inline constexpr float AwayHeldFrom = 0.5f;  // and there.
inline constexpr float AwayHeldTo   = 1.4f;
// The stare: she is worried. The lids go up for a moment. She does not come nearer for it as others do.
inline constexpr float StareFrom  = 0.7f;  // It lasts so long,
inline constexpr float StareTo    = 1.4f;
inline constexpr float StareNear  = 0.01f;  // comes this part nearer,
inline constexpr float StareTight = 0.02f;  // and its pattern draws together by this part.
inline constexpr float StareEvery = 12.0f;  // Not more often than this.

// The power. A tap startles her: the lids go up every time. While the power shows, the lower lid comes back all the
// way: she has decided. It does not tire her. The four lines are for the four kinds of eye: she is the same in each.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {1.00f, 1.00f, 5.6f, false},
    {1.00f, 1.00f, 5.6f, false},
    {1.00f, 1.00f, 5.6f, false},
    {1.00f, 1.00f, 5.6f, false},
};
inline constexpr float CastHoldFrom = 0.35f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.75f;
inline constexpr float TapComes     = 0.0f;  // Her look comes to you in this time. 0: it jumps, she is startled.
// Of a hundred times, so often the lids open for it, and so often they hardly move. The other times they narrow.
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.7f;   // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.80f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.22f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.08f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 60.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 4;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 0;      // One time in so many a second effect follows the first. 0: never.

// What is around a use of her power: of four of them so many begin with a blink, and so many with a look aside. The
// look aside is a part of what her power shows, and the tap opens her lids. Of three so many end in a blink.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 2;

// A finger does not turn the eye. She looks at it and stays with it.
inline constexpr Finger OnFinger  = Finger::Look;
inline constexpr float FingerPace = 14.0f;
inline constexpr float FingerBack = 8.0f;

// The fight. How hard the watch is shaken is a number from 0 to 1.
// Shaking worries her, also a little of it: quick looks to all sides, near ones, and further when it is harder. When
// it is hard she gets dizzy: the look swims, and a spiral turns in her eye until she blinks it away.
inline constexpr float FightFrom  = 0.08f;  // From here on the eye fights,
inline constexpr float FightUntil = 0.04f;  // until the shaking is weaker than this.
inline constexpr float LockFrom   = 0.08f;  // The look stays locked on a point this long when the shaking is hardest,
inline constexpr float LockTo     = 0.3f;   // and this long when it is weakest.
// Then the jumps go this part of the way to the corners, and all of it when the shaking is hardest.
inline constexpr float FightNear  = 0.35f;
inline constexpr float FightReach = 1.5f;   // The corners of the calm look are near: a fright goes further than that.
inline constexpr float FightLids  = 0.25f;  // With each jump the lids come together by this part and fly open, wide,
inline constexpr float FightBall  = 0.03f;  // and the ball comes nearer by this part.
inline constexpr float GlarePace  = 9.0f;  // After the fight the eye has found you: the lids narrow slowly,
inline constexpr float GlareFrom = 0.8f;  // hold the glare for so long,
inline constexpr float GlareTo   = 1.3f;
inline constexpr float AlertTime = 12.0f;  // So long after a fight the eye stays more awake: wider, and less patient.

// What it does while the watch is shaken, and when that is over: engine/kinds/answers.h.
inline constexpr Shake OnShake        = Shake::Fight;
inline constexpr Shake OnShakeHard    = Shake::Dizzy;
inline constexpr After AfterShake     = After::Blink;
inline constexpr After AfterShakeHard = After::AsWeak;
inline constexpr float SpringOpen     = 0.0f;   // Her lids do not spring open when it gets hard.
inline constexpr float FightSlant     = -1.0f;  // Her lids are worried by this part of WorryMost while it is weak.

// No light, neither in the glare after a fight nor by itself: her power lies in her hands.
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

// What her power shows: a decision and one blow. Less often her heart beats: she fears for somebody.
inline constexpr Listed Effects[]         = {{"SingleBlow", 3}, {"Heartbeat"}};
inline constexpr std::string_view Never[] = {"Strike", "Glow", "Negative", "light", "turns"};

}  // namespace eyes::feel
