/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: a small creature that is falling asleep on the desk and will not admit it. Its lid sinks
// slowly, half way or all the way, and jerks open: it nods off and starts awake. Then it often looks aside, as if to
// see whether anybody noticed. A tap startles it: its lids fly up, or it narrows them, offended. Not built unless a
// pack names it.
//
// The nod is the blink turned round: other eyes shut fast and open slowly, this one shuts slowly and opens at once.
// characters/uchiha.h is the character of the watch, and says what the numbers are.
#include "character.h"

namespace eyes::feel {

// What it does next, of a hundred times. The other times it rests on you, and nods.
inline constexpr int GlanceOf = 22;
inline constexpr int AwayOf   = 16;  // It drifts off.
inline constexpr int StareOf  = 9;
inline constexpr int EmberOf  = 0;  // It never glows by itself.

// A blink, which here is a nod.
inline constexpr float LidShut  = 0.62f;  // The lid sinks in more than half a second,
inline constexpr float LidHeld  = 0.50f;  // stays down as long,
inline constexpr float LidOpen  = 0.15f;  // and is up again in nine pictures: it was not asleep!
inline constexpr float HoldFrom = 0.9f;   // Seconds that the eye rests on you before that,
inline constexpr float HoldTo   = 3.2f;
inline constexpr int TwiceOf    = 7;
// Some blinks are ordinary ones, short enough to be awake. Some are heavy: it has dropped off. And many go only a part
// of the way before it catches itself.
inline constexpr float BlinkVaries = 0.35f;
inline constexpr int QuickOf       = 26;
inline constexpr float QuickFrom   = 0.15f;
inline constexpr float QuickTo     = 0.26f;
inline constexpr int SlowOf        = 14;
inline constexpr float SlowFrom    = 1.60f;
inline constexpr float SlowTo      = 2.70f;
inline constexpr int HalfOf        = 46;
inline constexpr float HalfFrom    = 0.35f;
inline constexpr float HalfTo      = 0.80f;
inline constexpr int BriefOf       = 20;
inline constexpr float BriefFrom   = 0.3f;
inline constexpr int LongOf        = 8;
inline constexpr float LongTo      = 6.5f;
inline constexpr int LongTwiceOf   = 2;

// How fast the lids move.
inline constexpr float FollowPace = 30.0f;
inline constexpr float SnapPace   = 60.0f;  // Startled.
inline constexpr float LidPace    = 11.0f;
inline constexpr float SettlePace = 4.5f;  // They sink again, slowly.

// The look. Awake it is quick, like that of a small animal.
inline constexpr float JumpLeast    = 0.045f;
inline constexpr float JumpEach     = 0.090f;
inline constexpr float BlinkJump    = 0.50f;
inline constexpr float BlinkDip     = 0.50f;
inline constexpr float DipTime      = 0.24f;
inline constexpr float PauseFrom    = 0.15f;  // Between a nod and the look aside after it.
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.45f;
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 0.35f;
inline constexpr float SideLockTo   = 1.50f;
inline constexpr float TinyJump     = 0.030f;
inline constexpr float TinyFrom     = 0.90f;
inline constexpr float TinyTo       = 3.00f;
// It drifts off: the look slides away and the lids sink with it, until it finds you again with one jump.
inline constexpr float AwayFrom     = 1.4f;
inline constexpr float AwayTo       = 2.6f;
inline constexpr float AwayHeldFrom = 0.7f;
inline constexpr float AwayHeldTo   = 2.6f;
// Now and then it is suddenly wide awake, for no reason.
inline constexpr float StareFrom  = 0.6f;
inline constexpr float StareTo    = 1.4f;
inline constexpr float StareNear  = 0.030f;
inline constexpr float StareTight = 0.030f;
inline constexpr float StareEvery = 22.0f;

// The power, which is what a tap does to it. The eye with nothing on its mind is startled most, the dreaming one
// least. All of them are tired afterwards.
inline constexpr Power Powers[] = {
    // By level: tomoe, Mangekyo, the Eternal one, Rinnegan.
    {1.00f, 0.25f, 5.2f, true},
    {0.80f, 0.25f, 4.6f, true},
    {0.55f, 0.20f, 3.6f, true},
    {0.30f, 0.10f, 3.2f, true},
};
inline constexpr float CastHoldFrom = 0.22f;
inline constexpr float CastHoldTo   = 0.70f;
inline constexpr int OpenOf         = 62;  // Startled.
inline constexpr int StillOf        = 10;  // It hardly noticed. The other times it is offended.
inline constexpr float OpenLeast    = 0.50f;
inline constexpr float StillMost    = 0.10f;
inline constexpr float StillHold    = 0.5f;
inline constexpr float NarrowWeak   = 0.90f;
inline constexpr float NarrowStrong = 0.60f;
inline constexpr float NarrowLeast  = 0.60f;
inline constexpr float PaceVaries   = 0.14f;
inline constexpr float CastEvery    = 60.0f;
inline constexpr int CastOf         = 3;
inline constexpr float CastAgain    = 0.20f;

// The fight: somebody has picked it up and shakes it.
inline constexpr float FightFrom  = 0.17f;
inline constexpr float FightUntil = 0.09f;
inline constexpr float LockFrom   = 0.10f;
inline constexpr float LockTo     = 0.42f;
inline constexpr float FightNear  = 0.55f;
inline constexpr float GlarePace  = 5.0f;  // Then it sulks at you, for longer than others glare,
inline constexpr float GlareFrom  = 1.1f;
inline constexpr float GlareTo    = 2.2f;
inline constexpr float AlertTime  = 9.0f;  // and it takes a while until it is sleepy again.

// It never glows: not when it sulks, and not by itself. EmberOf alone does not say that, as a stare that is not due yet
// becomes a glow: so EmberEvery is longer than any battery. The other numbers of the ember are not used.
inline constexpr float GlareGlow     = 0.0f;
inline constexpr float EmberEvery    = 1.0e6f;
inline constexpr float EmberFrom     = 0.20f;
inline constexpr float EmberTo       = 0.30f;
inline constexpr float EmberHeldFrom = 1.4f;
inline constexpr float EmberHeldTo   = 2.6f;
inline constexpr float EmberOutFrom  = 1.5f;
inline constexpr float EmberOutTo    = 2.3f;
inline constexpr float EmberNarrow   = 0.00f;

}  // namespace eyes::feel
