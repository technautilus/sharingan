/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The lids stand beyond the rim of the screen, at rest too. No white, no line, no skin.
#include "../../../main/apps/app_eyes/engine/kinds/outline.h"
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Outline Shape     = {-2.4f,
                                      0.0f,
                                      2.4f,
                                      0.0f,
                                      {0.0f, -13.8f, 0.25f},
                                      {0.0f, 13.8f, 0.25f},
                                      {0.0f, -13.3f, 0.25f},
                                      {0.0f, 13.3f, 0.25f},
                                      {0.0f, -13.0f, 0.25f},
                                      {0.0f, 13.0f, 0.25f},
                                      {0.0f, 5.0f, 0.25f}};
inline constexpr float IrisSize    = 0.40f;
inline constexpr float UpperRest   = 0.02f;
inline constexpr float LowerRest   = 0.02f;
inline constexpr float LidFollow   = 0.0f;
inline constexpr float LowerFollow = 0.0f;
inline constexpr float ShadowDeep  = 0.0f;
inline constexpr float LookWide    = 0.7f;
inline constexpr float LookUp      = 0.55f;
inline constexpr float LookDown    = 0.55f;
inline constexpr float FightUp     = 0.6f;
inline constexpr float FightDown   = 0.6f;
inline constexpr float BallDeep    = 4.0f;
inline constexpr Rgb White         = {0, 0, 0};

}  // namespace eyes::feel
