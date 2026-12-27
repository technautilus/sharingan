/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: the lids of eye_drawn_unlined.h with a line along them as thin as
// a maker draws it, and a skin in one tone to the rim of the screen. What it costs on the watch is what a pack with both
// has to pay.
#include "eye_drawn_unlined.h"

namespace eyes::feel {

inline constexpr Rgb LidLine        = {40, 20, 24};
inline constexpr float UpperLineIn  = 0.03f;
inline constexpr float UpperLine    = 0.12f;
inline constexpr float UpperLineOut = 0.13f;
inline constexpr float LowerLine    = 0.02f;
inline constexpr float LowerLineOut = 0.05f;
inline constexpr float TipOut       = 0.20f;

}  // namespace eyes::feel
