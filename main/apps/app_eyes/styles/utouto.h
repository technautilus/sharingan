/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: that of a small round creature that can hardly keep it open. Wide awake it is nearly a circle.
// At rest the upper lid lies across it like a lid on a pot, straight and just above the lights of the pupil, so that
// the eye is a half moon. Not built unless a pack or the build names it. styles/uchiha.h says what each number is, and
// what every style must keep.
#include "../model/eye_design.h"
#include "outline.h"

namespace eyes::feel {

// The points that pull the lids are far away and pull little: so every arc is nearly a piece of an oval, and the
// corners are almost round. They stand high, not far below the resting lid: so that lid is nearly straight, and the
// lower one hangs like a bowl. Shut, both hang like a smile. In the glare the upper lid sags on the inner side: it
// sulks. Its point must not lie nearer to the corner in x: the lid would leave the corner more steeply than the lower
// one, and beyond the corner a white spike would stand between the two.
// clang-format off
inline constexpr Outline Shape = {-1.47f, -0.24f, 1.49f, -0.16f,
                                  {-0.03f, -4.43f, 0.36f}, {-0.03f, 5.28f, 0.36f},
                                  {-0.03f, -1.52f, 0.36f}, {-0.03f, 4.48f, 0.36f},
                                  {-0.85f, 0.03f, 0.36f}, {-0.03f, 3.80f, 0.36f},
                                  {-0.03f, 3.50f, 0.36f}};
// clang-format on
inline constexpr float IrisSize = 0.50f;  // The iris takes half of the screen: the creature is small, its eye is not.

// Where the lids stand: from 0, wide open, to 1, shut.
inline constexpr float UpperRest   = 0.34f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // Startled: the whole iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.12f;  // In a fight, and for a while after it: it is awake now.
inline constexpr float LowerAlert  = 0.24f;
inline constexpr float UpperBored  = 0.46f;  // When it drifts off.
inline constexpr float LowerBored  = 0.46f;
inline constexpr float LidFollow   = 0.50f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.20f;

// The shadow of the upper lid: narrow and light, the creature is soft.
inline constexpr float ShadowDeep  = 0.15f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.72f;

// How far the look goes.
inline constexpr float LookWide  = 0.42f;  // The eye is short: here the iris is in the corner.
inline constexpr float LookUp    = 0.20f;
inline constexpr float LookDown  = 0.24f;
inline constexpr float FightUp   = 0.36f;
inline constexpr float FightDown = 0.34f;

// Warm, like cream. One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White     = {232, 224, 208};
inline constexpr float RimLine = 5.0f;  // Pixels of the black line around the iris.
inline constexpr bool WholeEye = true;

// The ball behind the iris: as in uchiha.h, but it is soft, and a shut lid presses it more.
inline constexpr float BallDeep  = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.045f;
inline constexpr float PressDrop = 1.2f;

}  // namespace eyes::feel
