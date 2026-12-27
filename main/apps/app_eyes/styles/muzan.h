/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Muzan Kibutsuji in Demon Slayer: Kimetsu no Yaiba, after stills of the anime.
// It says what it changes, and all else is the style of its pack, which is tanjiro.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// A long, narrow eye under a heavy lid, which hides the top quarter of the iris; the lower one lies on its bottom.
// White is seen only at the sides, and it is in the shadow of the brow. In the still, his calm face from the front in
// the arc of the Hashira training, the lid hides even more, nearly half of the iris: here the slit has to be seen.
inline constexpr Outline Shape  = {-1.78f,
                                   0.44f,
                                   1.84f,
                                   -0.25f,
                                   {-0.30f, -3.40f, 0.60f},
                                   {0.30f, 2.75f, 0.60f},
                                   {-0.10f, -1.28f, 0.70f},
                                   {0.30f, 2.05f, 0.60f},
                                   {0.00f, -0.62f, 0.70f},
                                   {0.30f, 1.66f, 0.60f},
                                   {0.30f, 1.50f, 0.60f}};
inline constexpr float IrisSize = 0.44f;

inline constexpr float UpperRest  = 0.30f;
inline constexpr float LowerRest  = 0.40f;
inline constexpr float UpperAlert = 0.20f;
inline constexpr float LowerAlert = 0.30f;
inline constexpr float UpperBored = 0.42f;
inline constexpr float LowerBored = 0.46f;

inline constexpr float RimLine     = 4.0f;
inline constexpr float ShadowDeep  = 0.20f;
inline constexpr float ShadowLight = 0.60f;
inline constexpr float LookWide    = 0.66f;

inline constexpr Rgb White = {216, 204, 200};  // A white in the shade, lighter than the skin.

// Above a black band, half a radius wide over the iris. It runs out beyond both corners. Below a line of a tenth from
// corner to corner. The other eyes have none that goes all the way round, but for Rengoku's.
inline constexpr Rgb LidLine        = {32, 8, 8};
inline constexpr float UpperLineIn  = 0.20f;
inline constexpr float UpperLine    = 0.48f;
inline constexpr float UpperLineOut = 0.30f;
inline constexpr float LowerLineIn  = 0.06f;
inline constexpr float LowerLine    = 0.12f;
inline constexpr float LowerLineOut = 0.10f;
inline constexpr float TipIn        = 0.24f;
inline constexpr float TipOut       = 0.18f;
inline constexpr float TipOutDrop   = -0.16f;

// His face is pale, and lies in the shade in all of the stills: this is a tone between the two.
inline constexpr Rgb Skin = {200, 172, 152};

// The fold, high above the line, as he stands calm: from above the inner corner to the outer one.
inline constexpr float Fold     = 0.030f;
inline constexpr float FoldAway = 0.56f;
inline constexpr float FoldIn   = 0.20f;
inline constexpr float FoldOut  = 0.10f;

// The dark violet around his eyes, on both lids and wider below, as in the still in which he stands in the fire.
inline constexpr Rgb LidShade        = {128, 88, 104};
inline constexpr float UpperShadeIn  = 0.16f;
inline constexpr float UpperShade    = 0.26f;
inline constexpr float UpperShadeOut = 0.20f;
inline constexpr float LowerShadeIn  = 0.20f;
inline constexpr float LowerShade    = 0.36f;
inline constexpr float LowerShadeOut = 0.26f;
inline constexpr float ShadeIn       = 0.44f;
inline constexpr float ShadeOut      = 0.44f;

// With this shade his calm pictures take up to 18.4 ms on the watch, and a refresh has 16.8: so he has an even 30
// pictures a second in all that he does.
inline constexpr bool Even30 = true;

}  // namespace eyes::feel
