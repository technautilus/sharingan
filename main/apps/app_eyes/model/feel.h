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

// The wheel that a finger turns.
inline constexpr float RunTime  = 1.5f;   // Friction that grows with the speed: a third of it is left after this.
inline constexpr float Drag     = 0.45f;  // Friction that is always the same, for each second. It ends the run.
inline constexpr float TopSpeed = 28.0f;  // More than four turns a second.
inline constexpr float LeastRun = 0.35f;  // A finger that lifts slower than this only lets go.
inline constexpr float Momentum = 0.7f;   // What the next flick in the same direction keeps of the speed.

// The spin from one eye to the next.
inline constexpr float Pace   = 9.6f;    // Higher is faster: it reaches the end after about 2.8 / Pace.
inline constexpr float Bounce = 0.046f;  // Part of the way that it runs past the end, once, before it comes back.

}  // namespace eyes::feel
