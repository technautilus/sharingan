/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The character of a single eye: Naruto Uzumaki in Six Paths Sage Mode, calm, awake and certain. He rests on you with
// open lids and blinks evenly. When he has sensed something, his look jumps to a far point, up and aside, holds it, and
// jumps back. It never glides, and never wanders. Shaking does not move him. The profile on the page of the pack naruto
// says why.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf = 0;  // His look aside is his gesture, below.
inline constexpr int AwayOf   = 0;
inline constexpr int StareOf  = 0;
inline constexpr int EmberOf  = 0;

// Every blink is whole and like the last one, neither fast nor heavy.
inline constexpr float LidShut     = 0.090f;
inline constexpr float LidHeld     = 0.045f;
inline constexpr float LidOpen     = 0.22f;
inline constexpr float HoldFrom    = 3.6f;
inline constexpr float HoldTo      = 5.2f;
inline constexpr float BlinkVaries = 0.04f;
inline constexpr int TwiceOf       = 1000;
inline constexpr int LongTwiceOf   = 1000;
inline constexpr int QuickOf       = 0;
inline constexpr int SlowOf        = 0;
inline constexpr int HalfOf        = 0;
inline constexpr int BriefOf       = 0;
inline constexpr int LongOf        = 0;

// No plain glance, and none after the first blink either: that one goes to both sides. How far his gesture looks is
// said there, and that it lies above the level by his style: LookUp, LookDown.
inline constexpr float JumpEach     = 0.028f;
inline constexpr float BlinkJump    = 100.0f;  // No blink on the way.
inline constexpr float SideFrom     = 0.0f;
inline constexpr float SideTo       = 0.0f;
inline constexpr float SideLockFrom = 0.0f;
inline constexpr float SideLockTo   = 0.0f;
inline constexpr float TinyJump     = 0.006f;

// A tap does not startle him: the effect moves the lids, and begins almost at once. It costs him nothing. How long he
// holds the look aside is thrown with the pace.
inline constexpr Power Powers[] = {
    {0.60f, 0.00f, 3.2f, false},
    {0.60f, 0.00f, 3.2f, false},
    {0.60f, 0.00f, 3.2f, false},
    {0.60f, 0.00f, 3.2f, false},
};
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 100;
inline constexpr float StillMost    = 0.0f;
inline constexpr float SnapPace     = 24.0f;
inline constexpr float SettlePace   = 4.0f;
inline constexpr float StareNear    = 0.0f;
inline constexpr float StareTight   = 0.0f;
inline constexpr float CastHoldFrom = 0.10f;
inline constexpr float CastHoldTo   = 0.30f;
inline constexpr float PaceVaries   = 0.15f;

// Shaking does not move him, weak or hard. When it is over he blinks, and after hard shaking he looks aside once,
// to something that he has sensed.
// clang-format off
inline constexpr Event Events[] = {
    {On::Rest,            Does::Gesture, {{"Notice"}}},
    // He senses what nobody sees. Then the chakra of the Sage of Six Paths wells up in him, once and evenly.
    {On::Tap,             Does::Power, {{"Sense"}}},
    {On::ShakeLight,      Does::Unmoved},
    {On::AfterShakeLight, Does::Blink},
    {On::ShakeHard,       Does::AsLight},
    {On::AfterShakeHard,  Does::Gesture},
};
// clang-format on
inline constexpr float FightFrom      = 0.15f;
inline constexpr float FightUntil     = 0.08f;
inline constexpr float GlareGlow      = 0.0f;
inline constexpr float RestSmile      = 0.0f;  // The smile at rest is that of Naruto himself.

// He has sensed a tap before it comes. No blink before it, and no look aside: that is how his power begins.
inline constexpr int BlinkBefore = 0;
inline constexpr int AsideBefore = 0;
// When his look leaves you by itself it is this: up and aside, to one side, with lids that narrow a little.
inline constexpr int GestureOf      = 85;
inline constexpr float GestureEvery = 0.0f;

}  // namespace eyes::feel
