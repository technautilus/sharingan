/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: a line along the lids, a skin, and the largest iris that a pack
// can have. Its tables take more of the fast memory of the watch than those of any pack.

namespace eyes::feel {

inline constexpr float IrisSize  = 0.76f;
inline constexpr float UpperLine = 0.40f;
inline constexpr Rgb Skin        = {232, 196, 168};
inline constexpr float SkinFull  = 8.0f;
inline constexpr float SkinEnd   = 8.0f;

}  // namespace eyes::feel
