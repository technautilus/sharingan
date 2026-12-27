/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the Tenseigan of Toneri, after a still of the film. It says what it changes, and all else
// is the style of its pack, which is byakugan.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// Dark brown lines, as in the gold light of the still.
inline constexpr Rgb LidLine        = {40, 36, 32};
inline constexpr float UpperLineIn  = 0.05f;
inline constexpr float UpperLine    = 0.10f;
inline constexpr float UpperLineOut = 0.12f;
inline constexpr float LowerLineIn  = 0.02f;
inline constexpr float LowerLine    = 0.03f;
inline constexpr float LowerLineOut = 0.04f;

// His face lies in a dark gold light, and so does the ball of his eye: the blue flower stands out against both.
inline constexpr Rgb White = {184, 164, 96};
inline constexpr Rgb Skin  = {136, 120, 64};

}  // namespace eyes::feel
