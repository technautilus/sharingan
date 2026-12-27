/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of Hinata Hyuga: she cannot hold your look. It slips down and a little aside, the lids go with it, and
// it is back; again and again. When it matters she holds it: after a tap her look stays on you for twice as long as it
// ever does otherwise, quite still. She never stares by herself, never glares, and no light is in her eye. Her profile,
// with its sources, is on the page of the pack byakugan. How far the look goes down and how the lids stand is a matter
// of the shape of her eye: styles/byakugan.h.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next. Of a hundred times, so often it glances aside, loses interest, stares, or glows by itself; the
// other times it rests on you, and blinks.
inline constexpr int GlanceOf = 12;  // Aside only now and then:
inline constexpr int AwayOf   = 50;  // mostly down, with sinking lids.
inline constexpr int StareOf  = 0;   // Never.
inline constexpr int EmberOf  = 0;   // Never.

// A blink, in seconds: the lids shut, stay shut, and open. Then how long it rests on you before the next one.
inline constexpr float LidShut     = 0.11f;
inline constexpr float LidHeld     = 0.06f;
inline constexpr float LidOpen     = 0.3f;
inline constexpr float HoldFrom    = 1.0f;
inline constexpr float HoldTo      = 2.2f;  // With the moment after a slip it is on you for 3.4 seconds at most.
inline constexpr int TwiceOf       = 7;
inline constexpr float BlinkVaries = 0.15f;
inline constexpr int QuickOf       = 0;  // Her blinks are soft: none is quick, and none only half.
inline constexpr float QuickFrom   = 0.8f;
inline constexpr float QuickTo     = 0.9f;
inline constexpr int SlowOf        = 15;
inline constexpr float SlowFrom    = 1.2f;
inline constexpr float SlowTo      = 1.5f;
inline constexpr int HalfOf        = 0;
inline constexpr float HalfFrom    = 0.45f;
inline constexpr float HalfTo      = 0.7f;
inline constexpr int BriefOf       = 0;
inline constexpr float BriefFrom   = 0.8f;
inline constexpr int LongOf        = 0;
inline constexpr float LongTo      = 2.4f;
inline constexpr int LongTwiceOf   = 2;

// How fast the lids move.
inline constexpr float FollowPace = 26.0f;
inline constexpr float SnapPace   = 14.0f;
inline constexpr float LidPace    = 11.0f;
inline constexpr float SettlePace = 8.0f;  // The lids sink as fast as the look slips.

// The look: its jumps, a glance to the side, and the tiny jumps while it holds a point.
inline constexpr float JumpLeast    = 0.05f;
inline constexpr float JumpEach     = 0.09f;
inline constexpr float BlinkJump    = 0.12f;  // Also a small jump may have a dip of the lid,
inline constexpr float BlinkDip     = 0.35f;  // and a small one.
inline constexpr float DipTime      = 0.22f;
inline constexpr float PauseFrom    = 0.3f;
inline constexpr float PauseTo      = 0.6f;
inline constexpr float SideFrom     = 0.6f;
inline constexpr float SideTo       = 1.0f;
inline constexpr float SideLockFrom = 0.4f;
inline constexpr float SideLockTo   = 0.8f;
inline constexpr float TinyJump     = 0.03f;  // She is not still while she looks at you,
inline constexpr float TinyFrom     = 0.35f;  // and does not wait long.
inline constexpr float TinyTo       = 0.9f;

// The look goes away slowly, the lids sink with it, and one jump brings it back.
inline constexpr float AwayFrom     = 0.22f;  // A slip is quick, but no jump.
inline constexpr float AwayTo       = 0.38f;
inline constexpr float AwayHeldFrom = 0.6f;
inline constexpr float AwayHeldTo   = 1.3f;

// The stare.
inline constexpr float StareFrom  = 0.9f;
inline constexpr float StareTo    = 1.2f;
inline constexpr float StareNear  = 0.012f;  // In the look that she holds she comes a little nearer.
inline constexpr float StareTight = 0.0f;
inline constexpr float StareEvery = 3600.0f;

// The power. The four lines are the same: this is one person, whatever kind the eye is of.
inline constexpr Power Powers[] = {
    // The lids go a little wider than at rest, and do not strain.
    {0.55f, 0.0f, 4.4f, false},
    {0.55f, 0.0f, 4.4f, false},
    {0.55f, 0.0f, 4.4f, false},
    {0.55f, 0.0f, 4.4f, false},
};
inline constexpr float CastHoldFrom = 3.7f;  // So long before her heart is felt: 7 seconds with it.
inline constexpr float CastHoldTo   = 4.3f;
inline constexpr int OpenOf         = 100;  // Always this face: she never narrows her lids at you.
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.8f;
inline constexpr float StillMost    = 0.1f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float NarrowWeak   = 0.0f;
inline constexpr float NarrowStrong = 0.0f;
inline constexpr float NarrowLeast  = 0.0f;
inline constexpr float PaceVaries   = 0.06f;
inline constexpr float CastEvery    = 3600.0f;  // Never by herself: only when you ask.
inline constexpr int CastOf         = 1000;
inline constexpr float CastAgain    = 0.3f;

// The watch is shaken: how hard is a number from 0 to 1.
inline constexpr float FightFrom  = 0.12f;  // Weakly shaken, her look flits to and fro already.
inline constexpr float FightUntil = 0.07f;
inline constexpr float LockFrom   = 0.16f;
inline constexpr float LockTo     = 0.34f;
inline constexpr float FightNear  = 0.55f;
inline constexpr float GlarePace  = 1.3f;  // Late: in the glare the engine makes every iris lighter.
inline constexpr float GlareFrom  = 3.4f;  // Then she looks at you again and holds that. No glare: her style has none.
inline constexpr float GlareTo    = 4.2f;
inline constexpr float AlertTime =
    0.0f;  // Her lids are down in a fight (UpperAlert), and up again before this look ends.

// Its light.
inline constexpr float GlareGlow     = 0.0f;     // No light.
inline constexpr float EmberEvery    = 3600.0f;  // Never: EmberOf is 0. So the others down here say nothing.
inline constexpr float EmberFrom     = 0.0f;
inline constexpr float EmberTo       = 0.0f;
inline constexpr float EmberHeldFrom = 1.0f;
inline constexpr float EmberHeldTo   = 1.0f;
inline constexpr float EmberOutFrom  = 1.0f;
inline constexpr float EmberOutTo    = 1.0f;
inline constexpr float EmberNarrow   = 0.0f;
inline constexpr float UprightPace   = 6.0f;

}  // namespace eyes::feel
