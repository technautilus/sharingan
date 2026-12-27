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

// Its dark ball is not the White of a style. The iris is much smaller than those of its pack, so the ball is a part of
// the drawing, which goes on to the corners of the eye: see tools/eyes/patterns/jogan.py.

// Heavy black lines above and below hold it.
inline constexpr Rgb LidLine        = {16, 16, 16};
inline constexpr float UpperLineIn  = 0.06f;
inline constexpr float UpperLine    = 0.12f;
inline constexpr float UpperLineOut = 0.14f;
inline constexpr float LowerLineIn  = 0.05f;
inline constexpr float LowerLine    = 0.07f;
inline constexpr float LowerLineOut = 0.08f;

inline constexpr Rgb Skin = {216, 184, 160};  // Tanned.

// His lids rest lower than those of the others: the upper one cuts the ring.
inline constexpr Outline Shape = {-1.62f,
                                  0.34f,
                                  1.64f,
                                  -0.18f,
                                  {0.00f, -2.74f, 1.00f},
                                  {0.10f, 2.16f, 1.00f},
                                  {-0.35f, -0.94f, 0.80f},
                                  {0.25f, 1.84f, 0.90f},
                                  {-0.45f, -0.62f, 0.80f},
                                  {0.30f, 1.25f, 0.90f},
                                  {0.25f, 1.29f, 0.80f}};

inline constexpr float UpperAlert = 0.10f;  // Shaken, he is awake.
inline constexpr float LowerAlert = 0.28f;
inline constexpr float UpperBored = 0.30f;
inline constexpr float LowerBored = 0.44f;
inline constexpr float LidFollow  = 0.55f;
inline constexpr float ShadowDeep = 0.16f;
inline constexpr float ShadowOut  = 0.00f;

// His iris is small, so there is room for a look that is far away.
// As far as an iris of this pack may go. The place where he sees something is about half way there.
inline constexpr float LookWide = 0.69f;
inline constexpr float LookUp   = 0.22f;
inline constexpr float LookDown = 0.26f;

}  // namespace eyes::feel
