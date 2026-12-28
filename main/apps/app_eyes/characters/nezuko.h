/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Nezuko Kamado's, of Demon Slayer. A drowsy child who is a demon: far away most of the time,
// wide awake when she is called, and asleep again soon after. Her blinks are slow and long and often stop half way, her
// look drifts off and stays there, and a tap tears her lids open. Shaking rocks her to sleep, and only hard shaking
// makes her fight. The power tires her. The page of her pack says where each of these comes from
// (packs/kimetsu/README.md). characters/uchiha.h says what each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next, of a hundred times. Mostly her look drifts away; a glance is rare. She does not stare, and her
// fire does not come by itself.
inline constexpr int GlanceOf = 6;
inline constexpr int AwayOf   = 44;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// A blink: slow, long, and often only half.
inline constexpr float LidShut     = 0.15f;  // The lids come down in nine pictures,
inline constexpr float LidHeld     = 0.13f;  // stay shut for eight,
inline constexpr float LidOpen     = 0.40f;  // and open in twenty-four.
inline constexpr float HoldFrom    = 2.0f;   // She rests on you for two to four seconds.
inline constexpr float HoldTo      = 4.0f;
inline constexpr int TwiceOf       = 8;
inline constexpr float BlinkVaries = 0.22f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 40;
inline constexpr float SlowFrom    = 1.40f;
inline constexpr float SlowTo      = 2.30f;
inline constexpr int HalfOf        = 42;
inline constexpr float HalfFrom    = 0.50f;
inline constexpr float HalfTo      = 0.85f;
inline constexpr int BriefOf       = 22;  // Often the next blink comes after a moment: she is dropping off.
inline constexpr float BriefFrom   = 0.8f;
inline constexpr int LongOf        = 0;  // She never looks at anything for long.

// The lids. They follow the ball lazily and sink back slowly, but when she is called they fly open.
inline constexpr float FollowPace = 22.0f;
inline constexpr float SnapPace   = 95.0f;
inline constexpr float LidPace    = 9.0f;
inline constexpr float SettlePace = 2.5f;

// The look. Slow jumps, and where it goes it stays for a while.
inline constexpr float JumpLeast    = 0.055f;
inline constexpr float JumpEach     = 0.085f;
inline constexpr float BlinkJump    = 0.60f;
inline constexpr float BlinkDip     = 0.70f;
inline constexpr float DipTime      = 0.26f;
inline constexpr float PauseFrom    = 0.60f;
inline constexpr float PauseTo      = 1.30f;
inline constexpr float SideFrom     = 0.25f;
inline constexpr float SideTo       = 0.55f;
inline constexpr float SideLockFrom = 1.00f;
inline constexpr float SideLockTo   = 2.20f;
inline constexpr float TinyJump     = 0.018f;
inline constexpr float TinyFrom     = 1.20f;
inline constexpr float TinyTo       = 3.00f;
// She is far away: the look goes slowly, and stays.
inline constexpr float AwayFrom     = 1.8f;
inline constexpr float AwayTo       = 3.0f;
inline constexpr float AwayHeldFrom = 2.0f;
inline constexpr float AwayHeldTo   = 4.5f;

// The power. She is called and is awake at once: the lids fly open all the way and she comes nearer, as she grows to
// her full size for a fight. Afterwards she is tired, and the lids sink.
inline constexpr float StareNear  = 0.050f;
inline constexpr float StareTight = 0.030f;
inline constexpr Power Powers[]   = {
    {1.00f, 0.00f, 5.0f, true},
    {1.00f, 0.00f, 5.0f, true},
    {1.00f, 0.00f, 5.0f, true},
    {1.00f, 0.00f, 5.0f, true},
};
inline constexpr float CastHoldFrom = 0.15f;
inline constexpr float CastHoldTo   = 0.30f;
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.90f;
inline constexpr float PaceVaries   = 0.10f;
inline constexpr float CastAgain    = 0.25f;
inline constexpr int FollowOf       = 4;  // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// Shaken. Weakly it rocks her to sleep: she is carried in a box on a back, and to her it is every day. Hard, she wakes
// and fights with quick jumps from side to side. Then she sleeps.
// clang-format off
inline constexpr Event Events[] = {
    // A tap shows the four effects that the eyes of the pack share. The effects of its own are not built yet.
    {On::Tap,             Does::Power, {{"Afterimage"}, {"Glow"}, {"Heartbeat"}, {"Negative"}}},
    {On::ShakeLight,      Does::Rocked},
    {On::AfterShakeLight, Does::Sleep},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on
inline constexpr float AfterFrom   = 2.5f;
inline constexpr float AfterTo     = 4.0f;
inline constexpr float FightSlant  = 0.0f;  // Her lids are not angry, as those of her brother are.
inline constexpr float FightFrom   = 0.15f;
inline constexpr float FightUntil  = 0.08f;
inline constexpr float HardFrom    = 0.60f;
inline constexpr float FightReach  = 2.2f;
inline constexpr float FightLids   = 0.15f;
inline constexpr float FightBall   = 0.06f;
inline constexpr int FightHome     = 0;
inline constexpr float LockFrom    = 0.09f;
inline constexpr float LockTo      = 0.20f;
inline constexpr float FightNear   = 0.70f;
inline constexpr float GlareLight  = 0.30f;  // Her iris is so much lighter when the lids narrow: her fire.

// Her eye has an above and a below, and she comes back to it slowly.
inline constexpr float UprightPace = 3.0f;

}  // namespace eyes::feel
