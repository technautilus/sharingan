/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The eye of Imu on the empty throne, in One Piece: the iris is so large that both lids cut it, and what is seen of the
// white is a small triangle in each corner. It hardly looks aside, as there is no room for it. Not built unless a pack
// or the build names it. styles/uchiha.h says what each number is, and what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// clang-format off
inline constexpr Outline Shape = {-1.31f, 0.32f, 1.33f, -0.38f,
                                  {-0.25f, -4.20f, 0.45f}, {0.20f, 3.60f, 0.55f},
                                  {-0.10f, -0.78f, 0.80f}, {0.10f, 1.42f, 1.00f},
                                  {-0.10f, -0.36f, 0.70f}, {0.10f, 1.02f, 1.00f},
                                  {0.10f, 1.10f, 0.90f}};
// clang-format on
inline constexpr float IrisSize = 0.70f;  // The iris is nearly the whole eye.

// Where the lids stand: from 0, wide open, to 1, shut. They move little and are heavy.
inline constexpr float UpperRest   = 0.19f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.15f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.37f;
inline constexpr float UpperBored  = 0.27f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.44f;
inline constexpr float LidFollow   = 0.45f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.20f;

// The shadow of the upper lid. A thin one: the lid lies on the eye.
inline constexpr float ShadowDeep  = 0.09f;
inline constexpr float ShadowOut   = 0.00f;  // Must be 0 for the mirror.
inline constexpr float ShadowLight = 0.50f;

// How far the look goes: IrisSize times (1 + LookWide) must stay below 1.
inline constexpr float LookWide  = 0.30f;
inline constexpr float LookUp    = 0.10f;
inline constexpr float LookDown  = 0.12f;
inline constexpr float FightUp   = 0.20f;
inline constexpr float FightDown = 0.22f;

// Cool, as the cover paints it.
// One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White     = {216, 220, 240};
inline constexpr float RimLine = 6.0f;  // Pixels of the black line around the iris.
inline constexpr bool WholeEye = true;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep  = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.030f;
inline constexpr float PressDrop = 1.2f;

}  // namespace eyes::feel
