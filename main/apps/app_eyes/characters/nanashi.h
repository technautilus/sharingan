/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Nanashi: guarded. She was used as a weapon, and does not trust you yet.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// When you have looked for long, she looks away. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 12;
inline constexpr int AwayOf         = 28;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 5;
inline constexpr float AwayFrom     = 0.5f;
inline constexpr float AwayTo       = 0.9f;
inline constexpr float AwayHeldFrom = 1.0f;
inline constexpr float AwayHeldTo   = 2.6f;

// Ordinary blinks.
inline constexpr float HoldFrom = 2.8f;
inline constexpr float HoldTo   = 6.0f;
// She looks at you from under a lid that is a little lowered, also when you tap her: the look is distrustful. It goes
// up with the power, and sinks again right after it.
inline constexpr float Droop     = 0.16f;
inline constexpr float LiftAtTap = 0.0f;
inline constexpr float AlertTime = 0.0f;
inline constexpr int TwiceOf     = 40;
inline constexpr int QuickOf     = 10;
inline constexpr int SlowOf      = 14;
inline constexpr int BriefOf     = 6;
inline constexpr int LongOf      = 8;

// A short, distrustful look, and then one slow turn.
inline constexpr Power Powers[] = {
    {0.20f, 0.00f, 2.4f, true}, {0.20f, 0.00f, 2.4f, true}, {0.20f, 0.00f, 2.4f, true}, {0.20f, 0.00f, 2.4f, true}};
inline constexpr float CastHoldFrom = 0.35f;
inline constexpr float CastHoldTo   = 0.6f;
// It holds you: no blink and no look aside before it, and nothing follows it.
inline constexpr int BlinkBefore    = 0;
inline constexpr int AsideBefore    = 0;
inline constexpr int FollowOf       = 0;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 0;
inline constexpr float NarrowWeak   = 0.6f;
inline constexpr float NarrowStrong = 0.6f;
inline constexpr float NarrowLeast  = 0.8f;

// Weak shaking only makes her lids sink a little. In a hard one she fights, and closes her eyes for a moment after it.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,             Does::Power, {{"Turn", 7}, {.effect = "Negative", .closes_of = 5}, {"Glow"}}},
    {On::ShakeLight,      Does::Disturbed},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on
inline constexpr float FightNear   = 0.6f;


}  // namespace eyes::feel
