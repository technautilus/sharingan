/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Itachi: he rests on you, his lids do not move for his power, and only hard shaking moves him.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Hardly a look aside. It never stares: a stare tears the lids open. So its power comes at a tap, and by itself it only
// glows.
inline constexpr int GlanceOf = 8;
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;

// Few blinks, more of them slow than quick, never two in a row. Now and then the lid only sinks a little: he is tired.
inline constexpr float LidShut   = 0.11f;
inline constexpr float LidOpen   = 0.3f;
inline constexpr float HoldFrom  = 4.5f;
inline constexpr float HoldTo    = 9.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 5;
inline constexpr int SlowOf      = 45;
inline constexpr int HalfOf      = 14;
inline constexpr float HalfFrom  = 0.25f;
inline constexpr float HalfTo    = 0.42f;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 30;
inline constexpr float LongTo    = 15.0f;
inline constexpr int LongTwiceOf = 1000;

// The look is still.
inline constexpr float TinyJump = 0.012f;

// The power: a stillness first, lids that stay where they are, and a slow turn.
inline constexpr Power Powers[] = {
    {0.00f, 0.00f, 3.0f, false}, {0.00f, 0.00f, 3.0f, false}, {0.00f, 0.00f, 3.0f, false}, {0.00f, 0.00f, 3.0f, false}};
inline constexpr float CastHoldFrom = 0.9f;
inline constexpr float CastHoldTo   = 1.3f;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float StillHold    = 1.0f;
// No blink and no look aside comes before it, and the lids are where they were when it is over.
inline constexpr int BlinkBefore     = 0;
inline constexpr int AsideBefore     = 0;
inline constexpr int BlinkAfterPower = 0;

// Weak shaking does not move him. In a hard one his eye follows, as every Sharingan does, with few, exact jumps. No
// glare comes after it, but one slow blink.
// clang-format off
inline constexpr Event Events[] = {
    // Tsukuyomi: a turn that ends in the negative, every second time. Amaterasu: blood, seldom.
    {On::Tap,             Does::Power, {{"Turn"}, {.effect = "Negative", .closes_of = 2}, {.effect = "Blood", .closes_of = 6}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::SlowBlink},
    {On::ShakeHard,       Does::Fight},
};
// clang-format on
inline constexpr float LockFrom    = 0.35f;
inline constexpr float LockTo      = 0.70f;
inline constexpr float FightNear   = 0.8f;

}  // namespace eyes::feel
