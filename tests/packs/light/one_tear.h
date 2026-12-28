/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A smaller eye with a single streak, a little left of its middle. Its light breathes twice as fast and deep, the rim
// before the middle, and a glow changes neither the iris nor the white: it is seen in the night alone.

namespace eyes::feel {

inline constexpr float IrisSize       = 0.34f;
inline constexpr float BreathTime     = 2.6f;
inline constexpr float BreathDeep     = 0.5f;
inline constexpr float BreathLag      = -0.25f;
inline constexpr float GlowLight      = 0.0f;
inline constexpr float GlowHeat       = 0.0f;
inline constexpr float HaloLight      = 0.0f;
inline constexpr float HaloTint       = 0.0f;
inline constexpr float HaloNight      = 0.8f;
inline constexpr int BloodStreaks     = 1;
inline constexpr float BloodRight     = -0.30f;
inline constexpr float BloodRightWide = 0.50f;

}  // namespace eyes::feel
