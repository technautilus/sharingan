/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Kyojuro Rengoku's, of Demon Slayer, the Flame Hashira. Bright, loud and sure. His lids are
// wide and never sink; he looks straight ahead, then far aside and back at once; his blinks are few and quick. Now and
// then his eye glows a little by itself. He answers a tap at once, fights at the lightest shaking, and nothing tires
// him. The page of his pack says where each of these comes from (packs/kimetsu/README.md). characters/uchiha.h says
// what each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next, of a hundred times. His look jumps away and back after nearly every rest; he does not lose
// interest slowly. Now and then he is suddenly on you, and now and then the eye glows by itself: it burns.
inline constexpr int GlanceOf = 70;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 10;
inline constexpr int EmberOf  = 5;

// A blink: quick and whole, and not often.
inline constexpr float LidShut     = 0.050f;  // The lids come down in three pictures,
inline constexpr float LidHeld     = 0.034f;  // stay shut for two,
inline constexpr float LidOpen     = 0.11f;   // and are open again in seven.
inline constexpr float HoldFrom    = 5.0f;    // He looks straight at you for five to eight seconds.
inline constexpr float HoldTo      = 8.0f;
inline constexpr int TwiceOf       = 1000;  // Never twice.
inline constexpr float BlinkVaries = 0.08f;
inline constexpr int QuickOf       = 60;
inline constexpr float QuickFrom   = 0.60f;
inline constexpr float QuickTo     = 0.80f;
inline constexpr int SlowOf        = 0;  // No slow blink and none that stops half way: his lids never hang.
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 20;
inline constexpr float LongTo      = 12.0f;
inline constexpr int LongTwiceOf   = 1000;

// The lids: fast in everything.
inline constexpr float FollowPace = 70.0f;
inline constexpr float SnapPace   = 120.0f;
inline constexpr float LidPace    = 32.0f;
inline constexpr float SettlePace = 10.0f;

// The look. Fast jumps, far aside, and back at once: talk with him jumps. He does not blink for a jump.
inline constexpr float JumpLeast    = 0.022f;
inline constexpr float JumpEach     = 0.028f;
inline constexpr float BlinkJump    = 100.0f;
inline constexpr float PauseFrom    = 0.15f;
inline constexpr float PauseTo      = 0.35f;
inline constexpr float SideFrom     = 0.70f;
inline constexpr float SideTo       = 1.00f;
inline constexpr float SideLockFrom = 0.15f;
inline constexpr float SideLockTo   = 0.45f;
inline constexpr float TinyJump     = 0.040f;
inline constexpr float TinyFrom     = 0.30f;
inline constexpr float TinyTo       = 0.90f;
// The stare: suddenly he is on you. The ball comes nearer; the pattern does not draw together.
inline constexpr float StareFrom  = 0.8f;
inline constexpr float StareTo    = 1.4f;
inline constexpr float StareNear  = 0.040f;
inline constexpr float StareTight = 0.0f;
inline constexpr float StareEvery = 20.0f;

// The power. It comes at once, the lids open for it every time, and it costs him nothing. Now and then he uses it by
// himself.
inline constexpr Power Powers[] = {
    {0.70f, 0.00f, 5.8f, false},
    {0.70f, 0.00f, 5.8f, false},
    {0.70f, 0.00f, 5.8f, false},
    {0.70f, 0.00f, 5.8f, false},
};
inline constexpr float CastHoldFrom = 0.10f;
inline constexpr float CastHoldTo   = 0.25f;
inline constexpr int OpenOf         = 100;
inline constexpr int StillOf        = 0;
inline constexpr float OpenLeast    = 0.70f;
inline constexpr float PaceVaries   = 0.06f;
inline constexpr float CastEvery    = 60.0f;
inline constexpr int CastOf         = 3;
inline constexpr float CastAgain    = 0.15f;
inline constexpr int FollowOf       = 4;  // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// The fight. He fights at the lightest shaking of the four, fast and far, and stays awake for long afterwards. On the
// train he held five cars. Each blow is seen in his lids and in the ball. He is never knocked out: `AsWeak` says so,
// because a line that this file leaves out is that of Tanjiro, whose character is that of the pack. So his lids say too
// that they are not angry. When it is over he beams at you, with light in the look.
// clang-format off
inline constexpr Event Events[] = {
    // A tap shows the four effects that the eyes of the pack share. The effects of its own are not built yet.
    {On::Tap,             Does::Power, {{"Afterimage"}, {"Glow"}, {"Heartbeat"}, {"Negative"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeLight, Does::Gesture, {{"Beam"}}},
    {On::ShakeHard,       Does::AsLight},
};
// clang-format on
inline constexpr float SmileMost   = 0.7f;
inline constexpr float AngerMost   = 0.0f;
inline constexpr float FightSlant  = 0.0f;
inline constexpr float FightFrom   = 0.08f;
inline constexpr float FightUntil  = 0.04f;
inline constexpr float FightReach  = 2.4f;
inline constexpr float FightLids   = 0.22f;
inline constexpr float FightBall   = 0.08f;
inline constexpr int FightHome     = 0;
inline constexpr float LockFrom   = 0.07f;
inline constexpr float LockTo     = 0.22f;
inline constexpr float FightNear  = 0.80f;
inline constexpr float GlarePace  = 14.0f;
inline constexpr float GlareFrom  = 0.8f;
inline constexpr float GlareTo    = 1.4f;
inline constexpr float AlertTime  = 14.0f;

// The light. The gesture after a fight brings its own; by itself a low ember, seldom, and his lids do not narrow for
// it.
inline constexpr float GlareGlow     = 0.85f;
inline constexpr float GlareLight    = 0.30f;  // The iris is so much lighter when the lids narrow.
inline constexpr float EmberEvery    = 45.0f;
inline constexpr float EmberFrom     = 0.20f;
inline constexpr float EmberTo       = 0.40f;
inline constexpr float EmberHeldFrom = 1.6f;
inline constexpr float EmberHeldTo   = 3.0f;
inline constexpr float EmberOutFrom  = 0.8f;
inline constexpr float EmberOutTo    = 1.6f;
inline constexpr float EmberNarrow   = 0.0f;

// Nothing in his eye has an above and a below, so how fast it would stand upright again is not said here.

}  // namespace eyes::feel
