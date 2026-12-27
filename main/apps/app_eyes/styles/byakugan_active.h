/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the Byakugan at work, after a still of Neji. It says what it changes, and all else is the
// style of its pack, which is byakugan.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// The strain is seen in the line: blacker than at rest, and drawn below as well, from corner to corner.
inline constexpr Rgb LidLine        = {16, 16, 16};
inline constexpr float UpperLineIn  = 0.05f;
inline constexpr float UpperLine    = 0.11f;
inline constexpr float UpperLineOut = 0.12f;
inline constexpr float LowerLineIn  = 0.03f;
inline constexpr float LowerLine    = 0.04f;
inline constexpr float LowerLineOut = 0.05f;

inline constexpr Rgb Skin = {248, 220, 208};  // Rosier than at rest.

}  // namespace eyes::feel
