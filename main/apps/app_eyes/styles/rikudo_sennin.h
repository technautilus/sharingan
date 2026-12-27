/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Naruto Uzumaki in Six Paths Sage Mode, after stills of the anime. It says what it
// changes, and all else is the style of its pack, which is naruto.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// His cloak is so bright that no line in the picture is black: the outline of the eye is a greyish brown, here a little
// darker than in the still, so that it reads at arm's length. It is broad above, and hardly there below.
inline constexpr Rgb LidLine        = {104, 84, 56};
inline constexpr float UpperLineIn  = 0.15f;
inline constexpr float UpperLine    = 0.26f;
inline constexpr float UpperLineOut = 0.26f;
inline constexpr float LowerLineIn  = 0.02f;
inline constexpr float LowerLine    = 0.03f;
inline constexpr float LowerLineOut = 0.04f;
inline constexpr float TipOut       = 0.10f;
inline constexpr float TipOutDrop   = 0.00f;

// The skin is nearly as light as a white, so the white is lighter here, and a little cooler.
inline constexpr Rgb White = {248, 252, 248};

inline constexpr Rgb Skin = {248, 228, 200};  // His face without paint and without a glow, in the light of his cloak.

}  // namespace eyes::feel
