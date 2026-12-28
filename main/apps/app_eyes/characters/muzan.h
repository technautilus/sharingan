/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of the eye: Muzan Kibutsuji's, of Demon Slayer. The first demon behind the face of a gentleman: flat,
// far above you, and today as he was a thousand years ago. He looks past you, comes back, holds you for the same time
// every time, blinks, and looks away again: a ritual, as regular as a clock, for he hates change. Nothing in him
// varies, his eye is never quite open for his power, and shaking does not move him. No light. The page of his pack says
// where each of these comes from (packs/kimetsu/README.md). characters/uchiha.h says what each number is.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// What it does next, of a hundred times. He looks away, as often as the engine lets an eye; the other times he holds
// you. No glance, no stare by itself, no light.
inline constexpr int GlanceOf = 0;
inline constexpr int AwayOf   = 90;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// A blink: slow and whole, and every one like the last. It comes after the same time, to a few hundredths of a
// second: so that it is felt, and does not look like a fault.
inline constexpr float LidShut     = 0.14f;  // The lids come down in eight pictures,
inline constexpr float LidHeld     = 0.07f;  // stay shut for four,
inline constexpr float LidOpen     = 0.30f;  // and open in eighteen.
inline constexpr float HoldFrom    = 4.20f;
inline constexpr float HoldTo      = 4.24f;
inline constexpr int TwiceOf       = 1000;
inline constexpr float BlinkVaries = 0.0f;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 0;

// The lids: unhurried, and they never fly open.
inline constexpr float FollowPace = 30.0f;
inline constexpr float SnapPace   = 18.0f;
inline constexpr float LidPace    = 10.0f;
inline constexpr float SettlePace = 4.0f;

// The look. It does not tremble: no tiny jumps. When it comes back to you it does not hurry, and it never blinks for a
// jump. The one glance of an eye that wakes is the same each time.
inline constexpr float JumpLeast    = 0.050f;
inline constexpr float JumpEach     = 0.070f;
inline constexpr float BlinkJump    = 100.0f;
inline constexpr float PauseFrom    = 0.50f;
inline constexpr float PauseTo      = 0.50f;
inline constexpr float SideFrom     = 0.30f;
inline constexpr float SideTo       = 0.30f;
inline constexpr float SideLockFrom = 0.80f;
inline constexpr float SideLockTo   = 0.80f;
inline constexpr float TinyJump     = 0.0f;
// He looks past you: away in the same time and for the same time, each time.
inline constexpr float AwayFrom     = 1.20f;
inline constexpr float AwayTo       = 1.20f;
inline constexpr float AwayHeldFrom = 2.20f;
inline constexpr float AwayHeldTo   = 2.24f;

// The power. He does not hurry for you: the stare before it is long and always as long. His lids do not open for it;
// they narrow, always as far, and he comes nearer and presses. It costs him nothing, and it is as fast each time.
inline constexpr float StareNear  = 0.035f;
inline constexpr float StareTight = 0.050f;
inline constexpr Power Powers[]   = {
    {0.00f, 0.00f, 3.0f, false},
    {0.00f, 0.00f, 3.0f, false},
    {0.00f, 0.00f, 3.0f, false},
    {0.00f, 0.00f, 3.0f, false},
};
inline constexpr float CastHoldFrom = 0.60f;
inline constexpr float CastHoldTo   = 0.60f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 0;
inline constexpr float NarrowWeak   = 0.60f;
inline constexpr float NarrowStrong = 0.60f;
inline constexpr float NarrowLeast  = 1.0f;
inline constexpr float PaceVaries   = 0.0f;
inline constexpr float CastAgain    = 1.0f;  // He does not answer twice.
inline constexpr int FollowOf       = 4;     // One time in so many a second effect follows the first.

// What is around a use of its power: of four of them so many begin with a blink, and so many with a look aside. Of
// three so many end in a blink.
inline constexpr int BlinkBefore     = 1;
inline constexpr int AsideBefore     = 1;
inline constexpr int BlinkAfterPower = 2;

// Shaken. It does not move him. If it goes on and is hard he shuts the eye until it is over: found out in a crowd, he
// flees and does not fight. Then he looks at you for a long time, without a light, and looks away.
// clang-format off
inline constexpr Event Events[] = {
    // A tap shows the four effects that the eyes of the pack share. The effects of its own are not built yet.
    {On::Tap,             Does::Power, {{"Afterimage"}, {"Glow"}, {"Heartbeat"}, {"Negative"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Gaze},
    {On::ShakeHard,       Does::Shut},
};
// clang-format on
inline constexpr float FightFrom   = 0.15f;  // From here on he takes the watch for shaken.
inline constexpr float FightUntil  = 0.08f;
inline constexpr float HardFrom    = 0.60f;
inline constexpr float AfterFrom   = 4.0f;
inline constexpr float AfterTo     = 6.0f;
inline constexpr float GlareLight  = 0.0f;  // No light: his iris is no lighter either when the lids narrow.

// His slit stands, and it is back at once if a change has turned it: nobody turns him.
inline constexpr float UprightPace = 20.0f;

// "What I hate is 'change'": on the way to another eye and back his light goes out, and nobody sees it happen.
inline constexpr Named Changes[] = {{"Kindle"}};

}  // namespace eyes::feel
