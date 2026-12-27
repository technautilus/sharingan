/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Naruto Uzumaki in Sage Mode, after stills of the anime. It says what it
// changes, and all else is the style of its pack, which is naruto.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// Narrower lids than those of his own eye: the upper one is lower and straighter, and hides the top fifth of the iris.
inline constexpr Outline Shape = {-1.62f,
                                  0.70f,
                                  1.40f,
                                  -0.48f,
                                  {-0.20f, -3.25f, 0.80f},
                                  {0.62f, 1.72f, 1.60f},
                                  {-0.10f, -1.62f, 0.70f},
                                  {0.70f, 1.50f, 1.60f},
                                  {0.40f, -0.98f, 0.70f},
                                  {0.75f, 1.28f, 1.60f},
                                  {0.15f, 0.85f, 1.10f}};

inline constexpr float ShadowOut  = 0.00f;  // As in the style of the pack: these lids are drawn for it.
inline constexpr float UpperBored = 0.36f;  // From so low a rest a shorter way is enough.

// The heaviest outline of the four, as in the stills: a broad bow above, and below a line that grows towards the outer
// corner, where it is nearly as wide.
inline constexpr Rgb LidLine        = {16, 8, 0};
inline constexpr float UpperLineIn  = 0.14f;
inline constexpr float UpperLine    = 0.40f;
inline constexpr float UpperLineOut = 0.40f;
inline constexpr float LowerLineIn  = 0.06f;
inline constexpr float LowerLine    = 0.12f;
inline constexpr float LowerLineOut = 0.30f;
inline constexpr float TipOut       = 0.14f;
inline constexpr float TipOutDrop   = 0.00f;

// The orange paint of the toads: a patch around the outer half of the eye, widest beyond the outer corner, where it
// goes on to the rim of the screen. At the inner corner there is his ordinary skin, which is that of the pack.
inline constexpr Rgb LidShade        = {216, 96, 0};
inline constexpr float UpperShadeIn  = 0.00f;
inline constexpr float UpperShade    = 0.05f;
inline constexpr float UpperShadeOut = 0.56f;
inline constexpr float LowerShadeIn  = 0.00f;
inline constexpr float LowerShade    = 0.00f;
inline constexpr float LowerShadeOut = 0.34f;
inline constexpr float ShadeOut      = 1.65f;

}  // namespace eyes::feel
