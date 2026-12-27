/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: the lids of its pack without a line, in a skin that fills the
// whole round screen in one tone.
#include "../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Rgb Skin       = {120, 164, 200};
inline constexpr float SkinFull = 8.0f;
inline constexpr float SkinEnd  = 8.0f;

}  // namespace eyes::feel
