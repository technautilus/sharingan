/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: that of its pack without what is painted on the skin. The pack
// is tests/packs/painted, whose style is eye_painted.h.
#include "../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Rgb Skin            = {120, 164, 200};
inline constexpr float UpperShadeIn  = 0.0f;
inline constexpr float UpperShade    = 0.0f;
inline constexpr float UpperShadeOut = 0.0f;
inline constexpr float LowerShadeIn  = 0.0f;
inline constexpr float LowerShade    = 0.0f;
inline constexpr float LowerShadeOut = 0.0f;
inline constexpr float Fold          = 0.0f;

}  // namespace eyes::feel
