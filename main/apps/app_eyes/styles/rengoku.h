/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Kyojuro Rengoku in Demon Slayer: Kimetsu no Yaiba, after stills of the anime.
// It says what it changes, and all else is the style of its pack, which is tanjiro.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// Torn open, also at rest: a small iris that stands free in its white, below a lid that climbs from the inner corner to
// the outer one. The eye is larger than those of the others; what is smaller is the iris. In the still, on the
// character page of the arc of Mugen Train, the eye is longer yet, 2.3 radii to the outer corner. But an eye gets its
// own size with its white, and has that of the pack before: with that size too its corners have to lie on the screen.
inline constexpr Outline Shape  = {-1.80f,
                                   0.50f,
                                   1.83f,
                                   -0.40f,
                                   {-0.04f, -4.90f, 0.45f},
                                   {0.16f, 4.60f, 0.45f},
                                   {-0.04f, -3.95f, 0.45f},
                                   {0.16f, 3.80f, 0.45f},
                                   {-0.20f, -2.50f, 0.50f},
                                   {0.16f, 3.00f, 0.45f},
                                   {0.16f, 2.50f, 0.45f}};
inline constexpr float IrisSize = 0.44f;

inline constexpr float UpperRest  = 0.18f;
inline constexpr float LowerRest  = 0.36f;
inline constexpr float UpperAlert = 0.08f;
inline constexpr float LowerAlert = 0.16f;
inline constexpr float UpperBored = 0.28f;
inline constexpr float LowerBored = 0.40f;

inline constexpr float RimLine    = 4.0f;
inline constexpr float ShadowDeep = 0.22f;
inline constexpr float LookWide   = 0.62f;

// The line goes all around the eye, heavy above and at its heaviest towards the outer corner, where it climbs out of
// the eye.
inline constexpr Rgb LidLine        = {56, 16, 16};
inline constexpr float UpperLineIn  = 0.12f;
inline constexpr float UpperLine    = 0.42f;
inline constexpr float UpperLineOut = 0.26f;
inline constexpr float LowerLineIn  = 0.05f;
inline constexpr float LowerLine    = 0.09f;
inline constexpr float LowerLineOut = 0.12f;
inline constexpr float TipOut       = 0.22f;
inline constexpr float TipOutDrop   = -0.26f;

// Mine: near the tone of a small picture of him by day. In the still the light of his fire lies on it.
inline constexpr Rgb Skin = {248, 220, 184};

// The fold: a fine line close above the broad one, from corner to corner but for their last part.
inline constexpr float Fold     = 0.030f;
inline constexpr float FoldAway = 0.30f;
inline constexpr float FoldIn   = 0.40f;
inline constexpr float FoldOut  = 0.30f;

}  // namespace eyes::feel
