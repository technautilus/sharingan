/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The white, the line and the skin have one colour: whatever lies between them where it should not is seen.
#include "../../../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr float Round      = 1.0f;
inline constexpr float ShadowDeep = 0.0f;

inline constexpr Rgb White          = {200, 200, 200};
inline constexpr Rgb LidLine        = White;
inline constexpr Rgb Skin           = White;
inline constexpr float UpperLineIn  = 0.06f;
inline constexpr float UpperLine    = 0.12f;
inline constexpr float UpperLineOut = 0.02f;
inline constexpr float LowerLineIn  = 0.02f;
inline constexpr float LowerLine    = 0.05f;
inline constexpr float LowerLineOut = 0.05f;
inline constexpr float SkinFull     = 4.0f;
inline constexpr float SkinEnd      = 4.0f;

}  // namespace eyes::feel
