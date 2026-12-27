/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the Jogan of Boruto, after a still of the anime. It says what it changes, and all else is
// the style of its pack, which is byakugan.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// His iris is much smaller than those of the pack, and the ball around it is dark. All lengths here are in radii of his
// own iris: the corners are where those of the others are.
inline constexpr float IrisSize  = 0.35f;
inline constexpr Rgb White       = {96, 92, 88};
inline constexpr float RimLine   = 0.0f;   // No line: the iris brings its own black ring.
inline constexpr float BallDeep  = 2.57f;  // The ball is as large as those of the others.
inline constexpr float FightUp   = 0.66f;
inline constexpr float FightDown = 0.66f;

// Heavy black lines above and below hold it.
inline constexpr Rgb LidLine        = {16, 16, 16};
inline constexpr float UpperLineIn  = 0.10f;
inline constexpr float UpperLine    = 0.20f;
inline constexpr float UpperLineOut = 0.23f;
inline constexpr float LowerLineIn  = 0.08f;
inline constexpr float LowerLine    = 0.12f;
inline constexpr float LowerLineOut = 0.13f;

inline constexpr Rgb Skin = {216, 184, 160};  // Tanned.

// His lids rest lower than those of the others: the upper one cuts the ring.
inline constexpr Outline Shape = {-2.68f,
                                  0.56f,
                                  2.72f,
                                  -0.30f,
                                  {0.00f, -4.54f, 1.00f},
                                  {0.17f, 3.58f, 1.00f},
                                  {-0.58f, -1.56f, 0.80f},
                                  {0.41f, 3.05f, 0.90f},
                                  {-0.75f, -1.03f, 0.80f},
                                  {0.50f, 2.07f, 0.90f},
                                  {0.41f, 2.14f, 0.80f}};

inline constexpr float UpperAlert = 0.10f;  // Shaken, he is awake.
inline constexpr float LowerAlert = 0.28f;
inline constexpr float UpperBored = 0.30f;
inline constexpr float LowerBored = 0.44f;
inline constexpr float LidFollow  = 0.55f;
inline constexpr float ShadowDeep = 0.27f;
inline constexpr float ShadowOut  = 0.00f;

// His iris is small, so there is room for a look that is far away.
// As far as an iris of this pack may go. The place where he sees something is about half way there.
inline constexpr float LookWide = 1.14f;
inline constexpr float LookUp   = 0.36f;
inline constexpr float LookDown = 0.43f;

}  // namespace eyes::feel
