/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A round hole in grey metal: the lids are the edge of the hole. The arcs of worry and of anger are given, as those
// that are made from a lid like this one lean to the wrong side.
#include "../../../main/apps/app_eyes/engine/kinds/outline.h"
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Outline Shape     = {-1.22f,
                                      0.0f,
                                      1.22f,
                                      0.0f,
                                      {0.0f, -13.42f, 0.10f},
                                      {0.0f, 13.42f, 0.10f},
                                      {0.0f, -13.2f, 0.10f},
                                      {0.0f, 13.2f, 0.10f},
                                      {0.0f, -12.3f, 0.10f},
                                      {0.0f, 12.3f, 0.10f},
                                      {0.0f, 10.45f, 0.10f},
                                      {},
                                      {},
                                      {-0.8f, -11.0f, 0.10f},
                                      {0.8f, -11.0f, 0.10f}};
inline constexpr float IrisSize    = 0.40f;
inline constexpr float RimLine     = 3.0f;
inline constexpr float UpperRest   = 0.02f;
inline constexpr float LowerRest   = 0.02f;
inline constexpr float LidFollow   = 0.0f;
inline constexpr float LowerFollow = 0.0f;
inline constexpr float ShadowDeep  = 0.08f;
inline constexpr float ShadowOut   = 0.0f;
inline constexpr float ShadowLight = 0.6f;
inline constexpr float LookWide    = 0.16f;
inline constexpr float LookUp      = 0.1f;
inline constexpr float LookDown    = 0.1f;
inline constexpr float FightUp     = 0.16f;
inline constexpr float FightDown   = 0.16f;
inline constexpr float BallDeep    = 4.0f;
inline constexpr float BallBowl    = 0.0f;
inline constexpr Rgb White         = {88, 92, 96};
inline constexpr Rgb LidLine       = {40, 40, 48};
inline constexpr float UpperLine   = 0.06f;
inline constexpr float LowerLine   = 0.06f;
inline constexpr Rgb Skin          = {104, 108, 112};
inline constexpr float SkinFull    = 8.0f;
inline constexpr float SkinEnd     = 8.0f;

}  // namespace eyes::feel
