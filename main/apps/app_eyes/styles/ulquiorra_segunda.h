/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: Ulquiorra's in his second release, in Bleach. The lids
// are his, drawn a little more aslant, and what is white in others is a deep
// green. It is not built unless a pack or the build names it. styles/uchiha.h
// says what each number is, and what every style must keep.
#include "../engine/kinds/outline.h"
#include "../engine/model/eye_design.h"

namespace eyes::feel {

// The shoulder of the upper lid is made by an arc that is pulled hard, and
// close to the inner corner.
// clang-format off
inline constexpr Outline Shape = {-1.72f, 0.52f, 1.86f, -0.52f,
                                  {-0.80f, -2.04f, 1.20f}, {0.20f, 2.19f, 1.35f},
                                  {-0.80f, -0.38f, 1.80f}, {0.16f, 2.10f, 1.50f},
                                  {-0.70f, -0.06f, 1.70f}, {0.20f, 1.65f, 1.50f},
                                  {0.10f, 1.10f, 1.50f}};
// clang-format on
inline constexpr float IrisSize = 0.46f;  // The iris takes this part of the screen.

// Where the lids stand: from 0, wide open, to 1, shut. At the number of its
// rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.36f;
inline constexpr float LowerRest   = 0.20f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.26f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.16f;
inline constexpr float UpperBored  = 0.46f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.28f;
inline constexpr float LidFollow   = 0.20f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.15f;

// The shadow of the upper lid.
inline constexpr float ShadowDeep  = 0.14f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.72f;

// How far the look goes.
inline constexpr float LookWide  = 0.54f;
inline constexpr float LookUp    = 0.18f;
inline constexpr float LookDown  = 0.22f;
inline constexpr float FightUp   = 0.34f;
inline constexpr float FightDown = 0.34f;

// The green ball. One colour of the panel: red and blue in steps of 8, green in
// steps of 4.
inline constexpr Rgb White     = {48, 108, 80};
inline constexpr float RimLine = 0.0f;  // No line: the iris brings its own.
inline constexpr bool WholeEye = true;

// The line along the lids: his heavy black one, and heavier below than in his
// first form.
inline constexpr Rgb LidLine         = {0, 0, 0};
inline constexpr float UpperLineIn   = 0.22f;
inline constexpr float UpperLine     = 0.46f;
inline constexpr float UpperLineOut  = 0.26f;
inline constexpr float LowerLineIn   = 0.08f;
inline constexpr float LowerLine     = 0.10f;
inline constexpr float LowerLineOut  = 0.14f;
inline constexpr float TipIn         = 0.14f;
inline constexpr float TipOut        = 0.22f;
inline constexpr float TipOutDrop    = 0.00f;
inline constexpr float LowerLineShut = 0.00f;  // Shut, one stroke is left, as in a drawing.

// His face is white, and no longer like chalk. One tone to the rim of the
// round screen: 8 is beyond it, and a skin that fades costs more.
inline constexpr Rgb Skin       = {240, 240, 232};
inline constexpr float SkinFull = 8.00f;
inline constexpr float SkinEnd  = 8.00f;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep  = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.030f;
inline constexpr float PressDrop = 1.2f;

}  // namespace eyes::feel
