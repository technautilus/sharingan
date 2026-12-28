/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: Grimmjow, of Bleach, a big cat at ease that jumps. It says what it changes, and all else
// is the character of its pack, which is hollow_ichigo. He lies still where the Hollow fidgets: he watches you for
// long, looks elsewhere with sinking lids, impatient, and is back at once. When he stares, his lids fly open and he
// leaps. In a fight he picks his points and holds them, and he glares for long.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf       = 14;
inline constexpr int AwayOf         = 22;
inline constexpr int StareOf        = 20;
inline constexpr float HoldFrom     = 4.0f;
inline constexpr float HoldTo       = 7.0f;
inline constexpr int TwiceOf        = 1000;  // One blink is enough.
inline constexpr int LongTwiceOf    = 1000;
inline constexpr float BlinkVaries  = 0.14f;
inline constexpr int QuickOf        = 70;
inline constexpr int HalfOf         = 0;
inline constexpr int BriefOf        = 0;
inline constexpr int LongOf         = 0;
inline constexpr float TinyJump     = 0.004f;  // He lies still,
inline constexpr float TinyFrom     = 1.20f;
inline constexpr float TinyTo       = 3.50f;
inline constexpr float SideLockFrom = 0.60f;
inline constexpr float SideLockTo   = 1.40f;
inline constexpr float AwayFrom     = 0.6f;  // has enough of you,
inline constexpr float AwayTo       = 1.0f;
inline constexpr float AwayHeldFrom = 0.5f;  // and not for long.
inline constexpr float AwayHeldTo   = 1.1f;
inline constexpr float StareEvery   = 26.0f;  // Each stare is a jump: it comes less often than the power may.
inline constexpr float CastEvery    = 18.0f;
inline constexpr int CastOf         = 1;
inline constexpr float CastHoldFrom = 0.06f;
inline constexpr float CastHoldTo   = 0.16f;
inline constexpr int OpenOf         = 0;  // The leap opens the lids: until then they are low.
inline constexpr int StillOf        = 100;
// Shaken weakly he does not move, and then his lids narrow: a warning. Shaken hard he fights.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Smirk"}}},
    // What his power shows: he leaps.
    {On::Tap,             Does::Power, {{"Pounce"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Glare},
    {On::ShakeHard,       Does::Fight},
    {On::AfterShakeHard,  Does::AsLight},
};
// clang-format on
inline constexpr float HardFrom    = 0.40f;  // A hand of 1.5 g gets there in under two seconds, one of 1 g does not.
inline constexpr float FightFrom   = 0.15f;
inline constexpr float FightUntil  = 0.08f;
inline constexpr float FightNear   = 0.0f;
inline constexpr float LockFrom    = 0.16f;
inline constexpr float LockTo      = 0.42f;
inline constexpr float GlarePace   = 4.0f;
inline constexpr float GlareFrom   = 3.4f;
inline constexpr float GlareTo     = 5.6f;
// His look follows the finger as a cat's does, and tears itself away when the finger goes. That he has enough of it
// while it is still there is not possible yet.
inline constexpr float FingerPace  = 16.0f;
inline constexpr float FingerBack  = 30.0f;
inline constexpr float FingerFar   = 0.9f;
inline constexpr float FingerTight = 0.0f;

// Nothing comes before the leap: no blink, for he does not let you out of his sight, and no look aside. Now and then a
// blink ends it.
inline constexpr int FollowOf        = 0;
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 1;
// What he does by himself: he grins with lowered lids.
inline constexpr float Droop   = 0.14f;  // From under lowered lids. After a leap or a fight they stay up for AlertTime.
inline constexpr int GestureOf = 20;
inline constexpr float GestureEvery = 22.0f;
inline constexpr float SmileMost    = 0.45f;
inline constexpr float LaughMost    = 0.0f;  // He does not laugh with shut eyes: he watches you.
inline constexpr float AngerMost    = 0.60f;
inline constexpr float FightSlant   = 1.0f;

}  // namespace eyes::feel
