/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: that of a Hollow in Bleach that wears a human face.
// Narrow and sharp, drawn up to the outer corner, and black where others have a
// white. It is not built unless a pack or the build names it. styles/uchiha.h
// says what each number is, and what every style must keep.
#include "../engine/kinds/outline.h"
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// Both corners are points, and the outer one lies high.
// clang-format off
inline constexpr Outline Shape = {-2.46f, 0.92f, 2.56f, -1.02f,
                                  {-1.40f, -1.63f, 1.40f}, {1.40f, 1.67f, 1.35f},
                                  {-0.80f, -1.30f, 1.25f}, {1.10f, 1.62f, 1.20f},
                                  {-0.30f, -0.45f, 1.20f}, {0.80f, 0.95f, 1.10f},
                                  {0.80f, 1.15f, 1.10f}};
// clang-format on
// The iris takes this part of the screen. In the stills it is 0.34. This is the
// size between his and that of Grimmjow, whose pack he shares.
inline constexpr float IrisSize = 0.325f;

// Where the lids stand: from 0, wide open, to 1, shut. At the number of its
// rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.30f;
inline constexpr float LowerRest   = 0.34f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.18f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.24f;
inline constexpr float UpperBored  = 0.42f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.42f;
inline constexpr float LidFollow   = 0.35f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.15f;

// The shadow of the upper lid.
inline constexpr float ShadowDeep  = 0.12f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.60f;

// How far the look goes.
inline constexpr float LookWide  = 0.70f;
inline constexpr float LookUp    = 0.18f;
inline constexpr float LookDown  = 0.22f;
inline constexpr float FightUp   = 0.34f;
inline constexpr float FightDown = 0.34f;

// Black, but not as black as the night, so that the outline of the eye is read.
// One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White     = {40, 36, 40};
inline constexpr float RimLine = 3.0f;
inline constexpr bool WholeEye = true;

// The line along the lids: a hair in the black of the ball. Open, it is lost in
// it: the black ball on the white skin is the drawing. It is there for the
// blink, which would leave nothing but skin.
inline constexpr Rgb LidLine        = {40, 36, 40};
inline constexpr float UpperLineIn  = 0.02f;
inline constexpr float UpperLine    = 0.06f;
inline constexpr float UpperLineOut = 0.03f;

// White. One tone to the rim of the round screen: 8 is beyond it, and a skin
// that fades costs more.
inline constexpr Rgb Skin       = {232, 232, 224};
inline constexpr float SkinFull = 8.00f;
inline constexpr float SkinEnd  = 8.00f;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep  = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.030f;
inline constexpr float PressDrop = 1.2f;

}  // namespace eyes::feel
