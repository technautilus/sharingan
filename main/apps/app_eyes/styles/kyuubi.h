/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Naruto Uzumaki when the Nine-Tails breaks out in him, after stills of the
// anime. It says what it changes, and all else is the style of its pack, which is naruto.
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// Torn open, his lids go only half as far as those of the others: they go as far when his iris draws tight by itself,
// and there he holds it back.
inline constexpr float UpperWide = 0.10f;
inline constexpr float LowerWide = 0.20f;

// Black rims all around the eye, as a fox has them: nearly as heavy below as above, and pointed at both corners. The
// outer point climbs.
inline constexpr Rgb LidLine        = {0, 0, 0};
inline constexpr float UpperLineIn  = 0.18f;
inline constexpr float UpperLine    = 0.32f;
inline constexpr float UpperLineOut = 0.36f;
inline constexpr float LowerLineIn  = 0.18f;
inline constexpr float LowerLine    = 0.26f;
inline constexpr float LowerLineOut = 0.32f;
inline constexpr float TipIn        = 0.15f;
inline constexpr float TipOut       = 0.25f;
inline constexpr float TipOutDrop   = -0.10f;

// The skin of a boy, not fur, and red with the chakra that lies over it: as in the still of the cloak with one tail.
inline constexpr Rgb Skin = {208, 124, 96};

}  // namespace eyes::feel
