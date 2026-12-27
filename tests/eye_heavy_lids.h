/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: heavy lids that always lie over a part of the iris, with a light
// line along them, and a dark ball in a skin that is much lighter. So beside the iris there is more to see than the
// white, and on its black rim more than black. The rim is wider than that of any style beside it.
#include "../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr float UpperRest  = 0.36f;
inline constexpr float LowerRest  = 0.44f;
inline constexpr float UpperAlert = 0.32f;
inline constexpr float LowerAlert = 0.40f;

inline constexpr Rgb White      = {56, 40, 64};
inline constexpr float RimLine  = 8.0f;

inline constexpr Rgb LidLine        = {168, 96, 96};
inline constexpr float UpperLineIn  = 0.05f;
inline constexpr float UpperLine    = 0.12f;
inline constexpr float UpperLineOut = 0.10f;
inline constexpr float LowerLine    = 0.05f;

inline constexpr Rgb Skin       = {240, 212, 192};
inline constexpr float SkinFull = 8.0f;
inline constexpr float SkinEnd  = 8.0f;

}  // namespace eyes::feel
