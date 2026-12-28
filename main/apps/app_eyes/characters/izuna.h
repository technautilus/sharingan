/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Izuna: he does not trust you, and keeps you in sight.
// The profile is in packs/uchiha/README.md. What is not said here is as in the character of the pack.
#include "../engine/kinds/character.h"

namespace eyes::feel {

// It is a Sharingan: the pattern turns under a finger and at a key, and with the power where an effect says so.
inline constexpr bool Turns = true;

// Hardly a look aside, and that is short and ends exactly on you. It never stares: a stare tears the lids open. So its
// power comes at a tap, and by itself it only glows.
inline constexpr int GlanceOf       = 9;
inline constexpr int AwayOf         = 0;
inline constexpr int StareOf        = 0;
inline constexpr int EmberOf        = 4;
inline constexpr float SideFrom     = 0.35f;
inline constexpr float SideTo       = 0.65f;
inline constexpr float SideLockFrom = 0.12f;
inline constexpr float SideLockTo   = 0.3f;
inline constexpr float BlinkDip     = 0.0f;
inline constexpr float TinyJump     = 0.01f;

// Quick, whole blinks with long pauses between them: he does not want to miss anything.
inline constexpr float HoldFrom = 5.0f;
inline constexpr float HoldTo   = 9.5f;
// His upper lid is a little low all the time, also with his power and in a fight.
inline constexpr float Droop       = 0.12f;
inline constexpr float LiftAtTap   = 0.0f;
inline constexpr float LiftAtPower = 0.0f;
inline constexpr float LiftInFight = 0.0f;
inline constexpr float AlertTime   = 0.0f;
inline constexpr int TwiceOf     = 1000;
inline constexpr int QuickOf     = 80;
inline constexpr int SlowOf      = 0;
inline constexpr int HalfOf      = 0;
inline constexpr int BriefOf     = 0;
inline constexpr int LongOf      = 30;
inline constexpr float LongTo    = 14.0f;
inline constexpr int LongTwiceOf = 1000;

// The lids draw together to a slit and the look stays on you, longer than is pleasant. Then a quick turn.
inline constexpr Power Powers[] = {
    {0.30f, 0.00f, 7.5f, false}, {0.30f, 0.00f, 7.5f, false}, {0.30f, 0.00f, 7.5f, false}, {0.30f, 0.00f, 7.5f, false}};
inline constexpr float CastHoldFrom = 1.5f;
inline constexpr float CastHoldTo   = 2.3f;
// The look stays on you: no blink and no look aside before it.
inline constexpr int BlinkBefore    = 0;
inline constexpr int AsideBefore    = 0;
inline constexpr int OpenOf         = 0;
inline constexpr int StillOf        = 0;
inline constexpr float NarrowWeak   = 1.0f;
inline constexpr float NarrowStrong = 1.0f;
inline constexpr float NarrowLeast  = 0.95f;

// Weak shaking does not take his look from you. In a hard one he fights closely, with small, quick jumps, and then
// stays on you, narrow and without a light, until he is sure.
// clang-format off
inline constexpr Event Events[] = {
    {On::Tap,        Does::Power, {{"Turn", 6}, {"Afterimage"}}},
    {On::ShakeLight, Does::Unmoved},
    {On::ShakeHard,  Does::Fight},
};
// clang-format on
inline constexpr float LockFrom    = 0.04f;
inline constexpr float LockTo      = 0.12f;
inline constexpr float FightNear   = 0.35f;
inline constexpr float GlareFrom   = 4.0f;
inline constexpr float GlareTo     = 6.0f;
inline constexpr float GlareGlow   = 0.0f;
inline constexpr float GlareLight  = 0.0f;
inline constexpr float EmberNarrow = 0.9f;


}  // namespace eyes::feel
