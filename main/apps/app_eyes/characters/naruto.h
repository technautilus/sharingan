/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Naruto Uzumaki himself, warm, loud and never at rest. He looks around quickly and right
// back at you, blinks fast, and is glad of a tap: his eyes fly wide open. He is never bored and never cold, his eye is
// no light, and shaken he gets dizzy. The other three eyes of his pack have characters of their own: kyuubi.h, sennin.h
// and rikudo_sennin.h. The profiles on the page of the pack say why. It is not built unless a pack or the build names
// it. characters/uchiha.h is the character of the watch, and says what the numbers are.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks. It never does the same twice, apart from resting on you.
inline constexpr int GlanceOf = 46;
inline constexpr int AwayOf   = 0;   // He is never bored.
inline constexpr int StareOf  = 20;  // Not sooner than StareEvery after the last one.
inline constexpr int EmberOf  = 0;   // No source speaks of a light in his eye.

// A blink.
inline constexpr float LidShut  = 0.055f;  // The lids close in four pictures,
inline constexpr float LidHeld  = 0.034f;  // stay shut for two (a quick blink for less, but for one or more),
inline constexpr float LidOpen  = 0.16f;   // and open in ten.
inline constexpr float HoldFrom = 0.8f;    // Seconds that the eye rests on you before it blinks,
inline constexpr float HoldTo   = 2.6f;
inline constexpr int TwiceOf    = 4;  // and one of so many blinks comes twice.
// No two blinks are the same, and they do not come like a clock. Each takes a little more or less time. Of a hundred,
// so many are quick ones, so many are slow and heavy, and so many are only half: the lid comes down a part of the way
// and goes up again. And of a hundred times that the eye rests on you, so often it blinks again after a moment, and
// so often it looks for a long time without a blink; after that it mostly blinks twice.
inline constexpr float BlinkVaries = 0.16f;  // This part more or less time.
inline constexpr int QuickOf       = 70;
inline constexpr float QuickFrom   = 0.60f;  // Times the time of a blink,
inline constexpr float QuickTo     = 0.78f;
inline constexpr int SlowOf        = 0;
inline constexpr float SlowFrom    = 1.35f;
inline constexpr float SlowTo      = 1.80f;
inline constexpr int HalfOf        = 6;
inline constexpr float HalfFrom    = 0.45f;  // So far the lid comes down, of the way to shut.
inline constexpr float HalfTo      = 0.72f;
inline constexpr int BriefOf       = 30;
inline constexpr float BriefFrom   = 0.4f;  // Seconds, up to HoldFrom.
inline constexpr int LongOf        = 4;
inline constexpr float LongTo      = 5.0f;  // Seconds, from HoldTo on.
inline constexpr int LongTwiceOf   = 2;     // One of so many blinks after a long look comes twice.

// How fast the lids move, and with them what else comes and goes: a glow that a tap or a fight cuts short goes out at
// LidPace, and after a stare or a push of the rings the ball goes back at SettlePace. Where the lids stand is a matter
// of the shape of the eye: styles/. They come a little after the ball: a pace of 47 arrives in a tenth of a second.
inline constexpr float FollowPace = 45.0f;
inline constexpr float SnapPace   = 60.0f;  // Lids that fly open,
inline constexpr float LidPace    = 20.0f;  // that change in the ordinary way,
inline constexpr float SettlePace = 6.0f;   // and that come back from the stare, slowly.

// The look. It jumps; how long a jump takes belongs to how far it goes.
inline constexpr float JumpLeast    = 0.030f;  // Seconds for the smallest jump,
inline constexpr float JumpEach     = 0.050f;  // and so many more for each radius.
inline constexpr float BlinkJump    = 0.80f;   // A jump from here on may have a small blink at its start,
inline constexpr float BlinkDip     = 0.55f;   // which closes the lid this far,
inline constexpr float DipTime      = 0.15f;   // in this time, down and up.
inline constexpr float PauseFrom    = 0.25f;   // Between a blink and the glance after it.
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.30f;  // A calm glance goes this part of the way to the corner,
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 0.20f;  // and stays there this long.
inline constexpr float SideLockTo   = 0.75f;
// While the look holds a point it is never quite still: now and then a tiny jump.
inline constexpr float TinyJump = 0.045f;  // So far at most,
inline constexpr float TinyFrom = 0.25f;   // after so many seconds.
inline constexpr float TinyTo   = 0.90f;
// It loses interest: the look goes away slowly and the lids sink. Then it is back on you with one jump.
inline constexpr float AwayFrom     = 0.9f;  // Seconds on the way,
inline constexpr float AwayTo       = 1.5f;
inline constexpr float AwayHeldFrom = 0.5f;  // and there: not long.
inline constexpr float AwayHeldTo   = 1.3f;
// The stare: suddenly it is on you, and the lids fly wide open.
inline constexpr float StareFrom  = 1.0f;  // It holds that so long,
inline constexpr float StareTo    = 2.0f;
inline constexpr float StareNear  = 0.050f;  // comes this part nearer,
inline constexpr float StareTight = 0.03f;   // and its pattern draws together by this part.
inline constexpr float StareEvery = 7.0f;    // Not more often than this.

// The power. Now and then the eye uses it, and a tap makes it do so at once. First it is on you, and holds that.
// Then something shows the power: an effect.
// What the power costs an eye is seen in its lids (character.h). The weakest tears them open, strains while the power
// shows, and is tired afterwards; the strongest hardly moves them, and takes its time.
inline constexpr Power Powers[] = {
    // By the kind of an eye: tomoe, Mangekyo, the Eternal one, Rinnegan. His own eye is of the first. All of him goes
    // into it, and it does not tire him: he has more strength than anybody.
    {0.95f, 0.30f, 5.4f, false},
    {0.95f, 0.30f, 5.4f, false},
    {0.95f, 0.30f, 5.4f, false},
    {0.95f, 0.30f, 5.4f, false},
};
// How far his lids go with a face that an effect gives them. He smiles with all of his eye, laughs with shut lids, and
// is angry or worried by a half.
inline constexpr float SmileMost = 1.0f;
inline constexpr float LaughMost = 1.0f;
inline constexpr float WorryMost = 0.5f;
inline constexpr float AngerMost = 0.5f;
// When nothing happens a little of the smile is there. Shaking and his power take it away.
inline constexpr float RestSmile = 0.15f;
inline constexpr float CastHoldFrom = 0.25f;  // The stare before the power, in seconds.
inline constexpr float CastHoldTo   = 0.70f;
// No two times are the same. The kinds of eye stay apart all the same: the strongest opens its lids least, and is
// the slowest, every time.
// Nor does it look at you for it the same way every time. Of a hundred times, only so often its lids open: a little,
// or all the way that its kind of eye opens them. So often they hardly move at all, and the power comes at once. The
// other times they narrow instead.
inline constexpr int OpenOf         = 100;  // His lids fly open, every time: he is glad of it.
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.70f;  // Open, this part of what the eye opens them at most, or more.
inline constexpr float StillMost    = 0.10f;  // Hardly moving, this part of it at most,
inline constexpr float StillHold    = 0.5f;   // and the stare before the power is so much shorter.
inline constexpr float NarrowWeak   = 0.55f;  // Narrowed: so far on the way to the glare for the weakest eye at most,
inline constexpr float NarrowStrong = 0.35f;  // and for one that opens nothing,
inline constexpr float NarrowLeast  = 0.45f;  // and this part of it or more.
inline constexpr float PaceVaries   = 0.12f;  // The eye is this part faster or slower.
inline constexpr float CastEvery    = 30.0f;  // By itself not more often than this,
inline constexpr int CastOf         = 2;      // and then one of so many stares goes on to it.
inline constexpr float CastAgain    = 0.20f;  // A tap counts again so long after the power has been used.
inline constexpr int FollowOf       = 4;      // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// Shaken. How hard the watch is shaken is a number from 0 to 1.
inline constexpr float FightFrom  = 0.15f;  // From here on the eye answers,
inline constexpr float FightUntil = 0.08f;  // until the shaking is weaker than this.
// He gets dizzy: the look swims, then a spiral turns in his eye. Shaken hard he is knocked out for a moment, with an X.
// No cold look at the end: he blinks it away, laughs, and is himself again: his gesture.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Cheer"}}},
    // He grins, and then he means it. Less often the great strength of his own body wells up.
    {On::Tap,             Does::Power, {{"Grin", 3}, {"ChakraSurge"}}},
    {On::ShakeLight,      Does::Dizzy},
    {On::AfterShakeLight, Does::Gesture},
    {On::ShakeHard,       Does::KnockedOut},
};
// clang-format on
inline constexpr Sign Daze         = Sign::Spiral;
inline constexpr Sign KnockOut     = Sign::Cross;
inline constexpr float HardFrom    = 0.72f;

// He wants to be noticed. So now and then, when nobody has touched him, he blinks, laughs and grins at you.
inline constexpr int GestureOf      = 14;     // Of a hundred next things so many are this one,
inline constexpr float GestureEvery = 20.0f;  // and not sooner than this after the last one.

// The eye glows by itself now and then while it rests on you. The light is never all that the power has.
inline constexpr float GlareGlow     = 0.0f;   // In the glare it glows so much.
inline constexpr float GlareLight    = 0.0f;   // And the iris is no lighter: none of the four has a light in the glare.
inline constexpr float EmberEvery    = 28.0f;  // By itself not more often than this,
inline constexpr float EmberFrom     = 0.35f;  // so much,
inline constexpr float EmberTo       = 0.60f;
inline constexpr float EmberHeldFrom = 1.4f;  // for so many seconds, with the time in which it comes,
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.5f;  // and so long after that the blink comes that ends it.
inline constexpr float EmberOutTo    = 2.3f;
inline constexpr float EmberNarrow   = 0.35f;  // Its lids narrow so far on the way to the glare, at most.

}  // namespace eyes::feel
