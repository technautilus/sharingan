/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The eye of eye_drawn.h without its line: beside it a watch says what the line costs. The numbers of its lids are
// those that styles/kimetsu.h had when it had no line and no skin. They stand here for themselves, so that what is
// measured with them stays the same when a style of the app changes.
#include "../main/apps/app_eyes/engine/model/eye_design.h"
#include "../main/apps/app_eyes/engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape = {-1.42f, 0.20f, 1.42f, -0.04f,
                                  {-0.08f, -4.78f, 0.35f}, {0.10f, 4.09f, 0.35f},
                                  {-0.08f, -4.09f, 0.35f}, {0.10f, 3.55f, 0.35f},
                                  {-0.30f, -1.47f, 0.45f}, {0.10f, 2.93f, 0.35f},
                                  {0.10f, 3.17f, 0.35f}};
inline constexpr float IrisSize    = 0.54f;
inline constexpr float UpperRest   = 0.24f;
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.12f;
inline constexpr float LowerAlert  = 0.22f;
inline constexpr float UpperBored  = 0.40f;
inline constexpr float LowerBored  = 0.44f;
inline constexpr float LidFollow   = 0.45f;
inline constexpr float LowerFollow = 0.20f;
inline constexpr float ShadowDeep  = 0.10f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.80f;
inline constexpr float LookWide    = 0.36f;
inline constexpr float LookUp      = 0.16f;
inline constexpr float LookDown    = 0.18f;
inline constexpr float FightUp     = 0.30f;
inline constexpr float FightDown   = 0.30f;
inline constexpr Rgb White      = {240, 236, 232};
inline constexpr float RimLine  = 5.0f;
inline constexpr bool WholeEye  = true;
inline constexpr float BallDeep = 1.55f;
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;
inline constexpr float PressMost = 0.030f;
inline constexpr float PressDrop = 1.2f;

inline constexpr Rgb Skin       = {240, 200, 176};
inline constexpr float SkinFull = 8.0f;
inline constexpr float SkinEnd  = 8.0f;

}  // namespace eyes::feel
