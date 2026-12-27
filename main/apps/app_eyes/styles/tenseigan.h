/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// For single eyes of a pack: the Tenseigan of Toneri, after a still of the film. It says what it changes, and all else
// is the style of its pack, which is byakugan.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// Dark brown lines, as in the gold light of the still.
inline constexpr Rgb LidLine        = {40, 36, 32};
inline constexpr float UpperLineIn  = 0.05f;
inline constexpr float UpperLine    = 0.10f;
inline constexpr float UpperLineOut = 0.12f;
inline constexpr float LowerLineIn  = 0.02f;
inline constexpr float LowerLine    = 0.03f;
inline constexpr float LowerLineOut = 0.04f;

// His face lies in a dark gold light, and so does the ball of his eye: the blue flower stands out against both.
inline constexpr Rgb White = {184, 164, 96};
inline constexpr Rgb Skin  = {136, 120, 64};

// He rests nearly shut: a slit is left, with a band of the iris and the middle of the pupil in it. Wide open the whole
// flower is seen. In the glare after a fight the lids are at the slit as well.
inline constexpr Outline Shape = {-1.62f,
                                  0.34f,
                                  1.64f,
                                  -0.18f,
                                  {0.00f, -2.74f, 1.00f},
                                  {0.10f, 2.16f, 1.00f},
                                  {-0.35f, -0.42f, 0.80f},
                                  {0.25f, 0.67f, 0.90f},
                                  {-0.35f, -0.42f, 0.80f},
                                  {0.25f, 0.67f, 0.90f},
                                  {0.25f, 0.71f, 0.80f}};

// At rest the lids have come so far from wide open. In a fight they fall there, too: UpperAlert is the same.
inline constexpr float UpperRest = 0.48f;
inline constexpr float LowerRest = 0.48f;
// His lids are never torn open: at their height they touch the rim of the iris above and below.
inline constexpr float UpperWide   = 0.11f;
inline constexpr float LowerWide   = 0.10f;
inline constexpr float UpperAlert  = 0.48f;
inline constexpr float LowerAlert  = 0.48f;
inline constexpr float UpperBored  = 0.48f;
inline constexpr float LowerBored  = 0.48f;
inline constexpr float LidFollow   = 0.20f;
inline constexpr float LowerFollow = 0.10f;
inline constexpr float ShadowDeep  = 0.08f;  // In a slit the shadow would take all.
inline constexpr float ShadowOut   = 0.00f;

// He hardly looks anywhere by himself: this is how far a finger pushes his iris. In a fight he goes less far.
inline constexpr float LookWide  = 0.45f;
inline constexpr float LookUp    = 0.12f;
inline constexpr float LookDown  = 0.12f;
inline constexpr float FightUp   = 0.10f;
inline constexpr float FightDown = 0.10f;

}  // namespace eyes::feel
