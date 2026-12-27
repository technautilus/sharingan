/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The eye of a hawk, after Mihawk in One Piece: a very long slit that rises to the outer corner. The upper lid is
// nearly one straight line and cuts the iris just above the pupil; the lower one is a wide bow, and white is seen under
// the iris. Not built unless a pack or the build names it. styles/uchiha.h says what each number is, and what every
// style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// clang-format off
inline constexpr Outline Shape = {-2.20f, 0.84f, 2.22f, -0.92f,
                                  {-0.10f, -2.50f, 1.00f}, {0.40f, 2.77f, 1.00f},
                                  {-0.40f, -0.56f, 0.80f}, {0.40f, 2.40f, 1.00f},
                                  {-0.30f, -0.18f, 0.70f}, {0.40f, 1.77f, 1.00f},
                                  {0.40f, 1.90f, 0.85f}};
// clang-format on
inline constexpr float IrisSize = 0.40f;  // Small, so that there is room for so long an eye.

// Where the lids stand: from 0, wide open, to 1, shut. They move little.
inline constexpr float UpperRest   = 0.19f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.15f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.37f;
inline constexpr float UpperBored  = 0.39f;  // When it has lost interest: down to the middle of the pupil.
inline constexpr float LowerBored  = 0.44f;
inline constexpr float LidFollow   = 0.45f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.20f;

// The shadow of the upper lid. A thin, hard one.
inline constexpr float ShadowDeep  = 0.17f;
inline constexpr float ShadowOut   = 0.00f;  // Must be 0 for the mirror.
inline constexpr float ShadowLight = 0.50f;

// How far the look goes. It moves its look, not its lids.
inline constexpr float LookWide  = 0.85f;
inline constexpr float LookUp    = 0.24f;
inline constexpr float LookDown  = 0.28f;
inline constexpr float FightUp   = 0.46f;
inline constexpr float FightDown = 0.44f;

// Bright and cool, as the anime paints it.
// One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White     = {224, 228, 240};
inline constexpr float RimLine = 4.5f;  // Pixels of the black line around the iris.

// The line along the lids, as the anime draws it: black, a heavy bar above, a fifth of the radius of the iris in the
// still, and thin below.
inline constexpr Rgb LidLine         = {0, 0, 0};
inline constexpr float UpperLineIn   = 0.15f;
inline constexpr float UpperLine     = 0.19f;
inline constexpr float UpperLineOut  = 0.17f;
inline constexpr float LowerLineIn   = 0.04f;
inline constexpr float LowerLine     = 0.06f;
inline constexpr float LowerLineOut  = 0.07f;
inline constexpr float LowerLineShut = 0.40f;  // Shut, it is one stroke and no slab.
inline constexpr float TipIn         = 0.20f;  // Its points run on to the rim of the screen.
inline constexpr float TipOut        = 0.20f;
inline constexpr float TipOutDrop    = 0.00f;

// The skin of his face in the shadow of his hat: one tone to the rim of the screen, which the eye nearly reaches.
inline constexpr Rgb Skin       = {128, 76, 80};
inline constexpr float SkinFull = 8.00f;
inline constexpr float SkinEnd  = 8.00f;

inline constexpr bool WholeEye = true;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep  = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.030f;
inline constexpr float PressDrop = 1.2f;

}  // namespace eyes::feel
