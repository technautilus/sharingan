/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

/**
 * @brief How the eye feels when it moves: all the numbers to adjust. Angles are in radians, times in seconds.
 */
namespace eyes::feel {

// The wheel that a finger turns. This is a disc with a weight, gripped where the finger touches it.
// With Grip off it is the wheel as it was first: a hard limit of 28, no Lead, no Circles, and slower after a short flick.
inline constexpr bool Grip      = true;
inline constexpr float RunTime  = 1.5f;    // Friction that grows with the speed: a third of it is left after this.
inline constexpr float Drag     = 0.45f;   // Friction that is always the same, for each second. It ends the run.
inline constexpr float LeastRun = 0.35f;   // A finger that lifts slower than this only lets go.
inline constexpr float FreeTop  = 20.0f;   // Up to here the wheel gets all the speed of the finger.
inline constexpr float TopSpeed = 45.0f;   // Faster flicks come nearer and nearer to this: seven turns a second.
inline constexpr float Momentum = 0.7f;    // What a quick next flick in the same direction keeps of the speed,
inline constexpr float Brake    = 0.35f;   // and what one in the other direction has to work against.
inline constexpr float Lead     = 0.024f;  // The picture is seen a little later: so far the wheel goes ahead of the finger.
inline constexpr bool Circles   = true;    // Small circles beside the middle turn the wheel, too.

// The spin from one eye to the next.
inline constexpr float Pace   = 9.6f;    // Higher is faster: it reaches the end after about 2.8 / Pace.
inline constexpr float Bounce = 0.046f;  // Part of the way that it runs past the end, once, before it comes back.

}  // namespace eyes::feel
