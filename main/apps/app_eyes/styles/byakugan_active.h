/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the Byakugan at work, after a still of Neji. It says what it changes, and all else is the
// style of its pack, which is byakugan.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// The strain is seen in the line: blacker than at rest, and drawn below as well, from corner to corner.
inline constexpr Rgb LidLine        = {16, 16, 16};
inline constexpr float UpperLineIn  = 0.05f;
inline constexpr float UpperLine    = 0.11f;
inline constexpr float UpperLineOut = 0.12f;
inline constexpr float LowerLineIn  = 0.03f;
inline constexpr float LowerLine    = 0.04f;
inline constexpr float LowerLineOut = 0.05f;

inline constexpr Rgb Skin = {248, 220, 208};  // Rosier than at rest.

// The upper lid rests a little lower than hers, which is colder, and he has a glare: a band across the pupil.
inline constexpr Outline Shape = {-1.62f,
                                  0.34f,
                                  1.64f,
                                  -0.18f,
                                  {0.00f, -2.74f, 1.00f},
                                  {0.10f, 2.16f, 1.00f},
                                  {-0.35f, -1.64f, 0.80f},
                                  {0.25f, 1.84f, 0.90f},
                                  {-0.45f, -0.81f, 0.80f},
                                  {0.30f, 1.25f, 0.90f},
                                  {0.25f, 1.29f, 0.80f}};

// His lids hardly move. In the stare, in his power and in a fight they stand as at rest.
inline constexpr float UpperWide   = 0.22f;
inline constexpr float LowerWide   = 0.38f;
inline constexpr float UpperAlert  = 0.24f;
inline constexpr float LowerAlert  = 0.40f;
inline constexpr float UpperBored  = 0.24f;
inline constexpr float LowerBored  = 0.40f;
inline constexpr float LidFollow   = 0.30f;
inline constexpr float ShadowDeep  = 0.16f;
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float LowerFollow = 0.10f;

// His jumps in a fight are short.
inline constexpr float LookWide  = 0.30f;
inline constexpr float LookDown  = 0.20f;
inline constexpr float FightUp   = 0.28f;
inline constexpr float FightDown = 0.28f;

}  // namespace eyes::feel
