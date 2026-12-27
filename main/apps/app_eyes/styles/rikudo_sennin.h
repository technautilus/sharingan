/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Naruto Uzumaki in Six Paths Sage Mode, after stills of the anime. It says what
// it changes, and all else is the style of its pack, which is naruto.
#include "../engine/kinds/outline.h"
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// The open lid is what tells him at rest: the upper one stands clear of the iris, half way from its rest in the other
// eyes to wide open. All else of the outline is that of styles/naruto.h.
inline constexpr Outline Shape = {-1.62f,
                                  0.70f,
                                  1.40f,
                                  -0.48f,
                                  {-0.20f, -3.25f, 0.80f},
                                  {0.62f, 1.72f, 1.60f},
                                  {-0.22f, -2.82f, 0.80f},
                                  {0.70f, 1.50f, 1.60f},
                                  {0.50f, -1.25f, 0.80f},
                                  {0.75f, 1.28f, 1.60f},
                                  {0.70f, 1.22f, 1.10f}};

inline constexpr float ShadowOut = 0.00f;  // As in the style of the pack: these lids are drawn for it.

// When he looks aside, he looks above the level, and never below it.
inline constexpr float LookUp   = 0.80f;
inline constexpr float LookDown = 0.00f;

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
