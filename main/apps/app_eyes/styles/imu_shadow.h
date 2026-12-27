/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Imu as a shadow on the throne, in One Piece. It says what it changes, and all
// else is the style of its pack, which is hawk.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// The iris is nearly the whole eye: both lids cut it, and what is seen of the white is a small triangle in each corner.
// clang-format off
inline constexpr Outline Shape = {-1.31f, 0.32f, 1.33f, -0.38f,
                                  {-0.25f, -4.20f, 0.45f}, {0.20f, 3.60f, 0.55f},
                                  {-0.10f, -0.78f, 0.80f}, {0.10f, 1.42f, 1.00f},
                                  {-0.10f, -0.36f, 0.70f}, {0.10f, 1.02f, 1.00f},
                                  {0.10f, 1.10f, 0.90f}};
// clang-format on

// So far the lids give way when the eye comes nearer: as if all of it had grown.
inline constexpr float UpperWide  = 0.11f;
inline constexpr float LowerWide  = 0.22f;
inline constexpr float ShadowDeep = 0.09f;

// It hardly looks aside.
inline constexpr float LookWide  = 0.30f;
inline constexpr float LookUp    = 0.10f;
inline constexpr float LookDown  = 0.24f;  // It looks down at those who kneel.
inline constexpr float FightUp   = 0.20f;
inline constexpr float FightDown = 0.22f;

inline constexpr float RimLine = 0.0f;  // Red and white meet without a line.

// A black figure with an eye: the night begins at the lids. No line, and no skin.
inline constexpr float UpperLineIn  = 0.00f;
inline constexpr float UpperLine    = 0.00f;
inline constexpr float UpperLineOut = 0.00f;
inline constexpr float LowerLineIn  = 0.00f;
inline constexpr float LowerLine    = 0.00f;
inline constexpr float LowerLineOut = 0.00f;
inline constexpr float TipIn        = 0.00f;
inline constexpr float TipOut       = 0.00f;
inline constexpr float SkinFull     = 0.00f;
inline constexpr float SkinEnd      = 0.00f;

}  // namespace eyes::feel
