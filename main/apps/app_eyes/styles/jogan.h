/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the Jogan of Boruto, after a still of the anime. It says what it changes, and all else is
// the style of its pack, which is byakugan.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// Its dark ball is not the White of a style. The iris is much smaller than those of its pack, so the ball is a part of
// the drawing, which goes on to the corners of the eye: see tools/eyes/patterns/jogan.py.

// Heavy black lines above and below hold it.
inline constexpr Rgb LidLine        = {16, 16, 16};
inline constexpr float UpperLineIn  = 0.06f;
inline constexpr float UpperLine    = 0.12f;
inline constexpr float UpperLineOut = 0.14f;
inline constexpr float LowerLineIn  = 0.05f;
inline constexpr float LowerLine    = 0.07f;
inline constexpr float LowerLineOut = 0.08f;

inline constexpr Rgb Skin = {216, 184, 160};  // Tanned.

}  // namespace eyes::feel
