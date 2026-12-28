/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Makima's, of Chainsaw Man. A gentle superior with nothing gentle behind it. She rests her
// eyes on you for as long as she likes and is never the first to look away; her blinks are few, slow and whole;
// nothing startles her, her lids do not move for her power, and shaking does not move her either. No light.
// The page of her pack says where each of these comes from (packs/chainsaw/README.md). characters/uchiha.h says what
// each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next, of a hundred times. Nearly always she rests on you. She does not lose interest, does not stare
// by herself, and her eye does not glow.
inline constexpr int GlanceOf = 3;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// A blink: few, slow and whole.
inline constexpr float LidShut     = 0.12f;  // The lids come down in seven pictures,
inline constexpr float LidHeld     = 0.06f;  // stay shut for three or four,
inline constexpr float LidOpen     = 0.28f;  // and open in seventeen.
inline constexpr float HoldFrom    = 6.0f;   // She rests on you for six to twelve seconds,
inline constexpr float HoldTo      = 12.0f;
inline constexpr int TwiceOf       = 1000;  // Never twice.
inline constexpr float BlinkVaries = 0.10f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 30;
inline constexpr float SlowFrom    = 1.30f;
inline constexpr float SlowTo      = 1.80f;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 30;  // and often for much longer.
inline constexpr float LongTo      = 16.0f;
inline constexpr int LongTwiceOf   = 1000;

// The lids: slow in everything, and they never fly open.
inline constexpr float FollowPace = 30.0f;
inline constexpr float SnapPace   = 15.0f;
inline constexpr float LidPace    = 9.0f;
inline constexpr float SettlePace = 3.5f;

// The look. It hardly moves: the rare glance is small and slow, and she never blinks for a jump.
inline constexpr float JumpLeast    = 0.050f;
inline constexpr float JumpEach     = 0.080f;
inline constexpr float BlinkJump    = 100.0f;
inline constexpr float PauseFrom    = 0.80f;
inline constexpr float PauseTo      = 1.40f;
inline constexpr float SideFrom     = 0.15f;
inline constexpr float SideTo       = 0.35f;
inline constexpr float SideLockFrom = 0.50f;
inline constexpr float SideLockTo   = 1.00f;
inline constexpr float TinyJump     = 0.020f;
inline constexpr float TinyFrom     = 1.50f;
inline constexpr float TinyTo       = 4.00f;

// The power. She was looking at you already: before it nothing moves, not the ball, not the pattern and not the lids,
// and it comes after the same time and at the same speed each time. It costs her nothing.
inline constexpr float StareNear  = 0.0f;
inline constexpr float StareTight = 0.0f;
inline constexpr Power Powers[]   = {
    {0.00f, 0.00f, 3.4f, false},
    {0.00f, 0.00f, 3.4f, false},
    {0.00f, 0.00f, 3.4f, false},
    {0.00f, 0.00f, 3.4f, false},
};
inline constexpr float CastHoldFrom = 0.40f;
inline constexpr float CastHoldTo   = 0.40f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
inline constexpr float PaceVaries   = 0.0f;
inline constexpr float CastAgain    = 0.60f;
inline constexpr int FollowOf       = 4;  // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// Shaken. However hard it is, it does not move her: shot in episode 8, she "denies getting shot at all". One slow blink
// comes when it is over.
// clang-format off
inline constexpr Event Events[] = {
    // A tap shows every effect of the pack that the eye can show. The effects of its own are not built yet.
    {On::Tap,             Does::Power, {{"every"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
};
// clang-format on
inline constexpr float GlareLight = 0.0f;  // No light: her iris is no lighter either when the lids narrow.

// Her eye is rings: nothing in it has an above and a below, so how fast it would stand upright again is not said here.

}  // namespace eyes::feel
