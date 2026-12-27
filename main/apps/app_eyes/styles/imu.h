/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the eye of Imu in One Piece, after the cover of volume 116. It says what it changes, and
// all else is the style of its pack, which is hawk.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// A long eye under a heavy lid that lies just above the pupil. The outer corner is the higher one.
// clang-format off
inline constexpr Outline Shape = {-2.29f, 0.56f, 2.28f, -0.66f,
                                  {-0.30f, -2.80f, 1.00f}, {0.40f, 2.60f, 1.00f},
                                  {-0.18f, -1.36f, 0.80f}, {0.18f, 2.48f, 1.00f},
                                  {-0.18f, -0.63f, 0.70f}, {0.18f, 1.78f, 1.00f},
                                  {0.18f, 1.92f, 0.90f}};
// clang-format on

// So far the lids give way when the eye comes nearer: as if all of it had grown.
inline constexpr float UpperWide  = 0.03f;
inline constexpr float LowerWide  = 0.08f;
inline constexpr float ShadowDeep = 0.16f;

// It hardly looks aside.
inline constexpr float LookWide  = 0.52f;
inline constexpr float LookUp    = 0.18f;
inline constexpr float LookDown  = 0.32f;  // It looks down at those who kneel.
inline constexpr float FightUp   = 0.35f;
inline constexpr float FightDown = 0.38f;

// No white is seen in this eye: its ball has the yellow of the outer ring, from corner to corner. The iris ends with
// the amber, and the bold line between amber and yellow is the line around it.
inline constexpr Rgb White     = {248, 216, 8};
inline constexpr float RimLine = 5.5f;

// Bold black lines, as the author inks them, heavier above.
inline constexpr Rgb LidLine        = {0, 0, 0};
inline constexpr float UpperLineIn  = 0.08f;
inline constexpr float UpperLine    = 0.14f;
inline constexpr float UpperLineOut = 0.14f;
inline constexpr float LowerLineIn  = 0.06f;
inline constexpr float LowerLine    = 0.08f;
inline constexpr float LowerLineOut = 0.10f;
inline constexpr float TipIn        = 0.00f;
inline constexpr float TipOut       = 0.06f;

inline constexpr Rgb Skin = {192, 96, 88};  // The red of the face on the cover.

}  // namespace eyes::feel
