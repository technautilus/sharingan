/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A wide, level eye in brown fur, with a ball that is nearly black and a black line around the iris.
#include "../../../main/apps/app_eyes/engine/kinds/outline.h"
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Outline Shape     = {-1.95f,
                                      0.12f,
                                      1.95f,
                                      0.12f,
                                      {0.0f, -2.76f, 1.0f},
                                      {0.0f, 2.48f, 1.0f},
                                      {0.0f, -1.56f, 1.0f},
                                      {0.0f, 1.60f, 1.0f},
                                      {0.0f, -0.96f, 1.0f},
                                      {0.0f, 1.12f, 1.0f},
                                      {0.0f, 1.28f, 1.0f}};
inline constexpr float IrisSize    = 0.36f;
inline constexpr float RimLine     = 4.0f;
inline constexpr float UpperRest   = 0.3f;
inline constexpr float LowerRest   = 0.4f;
inline constexpr float LidFollow   = 0.5f;
inline constexpr float LowerFollow = 0.2f;
inline constexpr float ShadowDeep  = 0.14f;
inline constexpr float ShadowOut   = 0.0f;
inline constexpr float ShadowLight = 0.6f;
inline constexpr float LookWide    = 0.85f;
inline constexpr float LookUp      = 0.18f;
inline constexpr float LookDown    = 0.26f;
inline constexpr float FightUp     = 0.3f;
inline constexpr float FightDown   = 0.3f;
inline constexpr float BallDeep    = 1.7f;
inline constexpr float BallBowl    = -0.1f;
inline constexpr Rgb White         = {48, 32, 16};
inline constexpr Rgb LidLine       = {32, 20, 8};
inline constexpr float UpperLine   = 0.13f;
inline constexpr float LowerLine   = 0.06f;
inline constexpr Rgb Skin          = {152, 112, 72};
inline constexpr float SkinFull    = 8.0f;
inline constexpr float SkinEnd     = 8.0f;

}  // namespace eyes::feel
