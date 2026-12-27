/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Sakura Haruno, measured from frames of the series: tall and round, with a high
// arch, and a large iris that the upper lid just touches. It says what it changes, and all else is the style of its
// pack, which is orochimaru.
#include "../engine/kinds/outline.h"
#include "../engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-1.86f,
                                  0.36f,
                                  1.98f,
                                  -0.36f,
                                  {-0.10f, -2.40f, 1.15f},
                                  {0.25f, 2.42f, 1.20f},
                                  {-0.05f, -1.86f, 1.20f},
                                  {0.30f, 2.24f, 1.20f},
                                  {-0.30f, -0.62f, 0.90f},
                                  {0.25f, 1.50f, 1.20f},
                                  {0.25f, 1.75f, 1.20f}};

inline constexpr float UpperBored  = 0.31f;
inline constexpr float LowerBored  = 0.46f;
inline constexpr float LidFollow   = 0.60f;
inline constexpr float LowerFollow = 0.30f;

// A light shadow: she looks at you with open eyes.
inline constexpr float ShadowDeep  = 0.20f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.80f;

inline constexpr float LookWide  = 0.66f;
inline constexpr float LookUp    = 0.28f;
inline constexpr float LookDown  = 0.30f;
inline constexpr float FightUp   = 0.46f;
inline constexpr float FightDown = 0.46f;

inline constexpr Rgb White     = {240, 244, 240};
inline constexpr float RimLine = 4.0f;

// One bold bow above, and below only a thin line, from under the iris to the outer corner: that bow makes it her eye.
inline constexpr Rgb LidLine        = {32, 24, 24};
inline constexpr float UpperLineIn  = 0.05f;  // At the inner corner,
inline constexpr float UpperLine    = 0.12f;  // half way between the corners,
inline constexpr float UpperLineOut = 0.12f;  // and at the outer corner.
inline constexpr float LowerLineIn  = 0.00f;
inline constexpr float LowerLine    = 0.04f;
inline constexpr float LowerLineOut = 0.05f;
inline constexpr float TipIn        = 0.00f;
inline constexpr float TipOut       = 0.15f;  // The point ends before the rim of the screen.
inline constexpr float TipOutDrop   = -0.05f;

// One tone up to the rim of the screen: a skin that fades costs more time.
inline constexpr Rgb Skin       = {240, 224, 208};
inline constexpr float SkinFull = 8.00f;
inline constexpr float SkinEnd  = 8.00f;

}  // namespace eyes::feel
