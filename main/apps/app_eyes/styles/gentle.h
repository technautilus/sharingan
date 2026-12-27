/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A gentle, young eye: tall and round, with an outer corner that hangs lower than the inner one. Nearly all of the iris
// is seen. uchiha.h says what each number is, and what every style must keep.
#include "../model/eye_design.h"
#include "mirror.h"
#include "outline.h"

namespace eyes::feel {

// The upper lid is a high arch with its top on the inner side, and falls in one long bow to the outer corner. The lower
// one is round and just touches the iris.
inline constexpr Outline LeftEye = {-1.98f, 0.14f, 2.04f, 0.42f,
                                    {-0.12f, -4.05f, 0.75f}, {0.35f, 2.95f, 0.75f},
                                    {-0.40f, -2.55f, 0.70f}, {0.35f, 1.95f, 0.75f},
                                    {-0.30f, -0.95f, 0.80f}, {0.40f, 1.45f, 0.80f},
                                    {0.35f, 1.70f, 0.75f}};
#ifdef EYES_RIGHT_EYE
inline constexpr Outline Shape = mirrored(LeftEye);
#else
inline constexpr Outline Shape = LeftEye;
#endif
inline constexpr float IrisSize    = 0.42f;  // As in uchiha.h.

// Where the lids stand: from 0, wide open, to 1, shut.
inline constexpr float UpperRest   = 0.19f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.11f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.30f;
inline constexpr float UpperBored  = 0.36f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.46f;
inline constexpr float LidFollow   = 0.60f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.30f;

// The shadow of the upper lid.
inline constexpr float ShadowDeep  = 0.20f;
inline constexpr float ShadowOut   = 0.00f;  // Must be 0 for the mirror.
inline constexpr float ShadowLight = 0.75f;

// How far the look goes. The eye is shorter, so the look goes less far.
inline constexpr float LookWide    = 0.72f;
inline constexpr float LookUp      = 0.28f;
inline constexpr float LookDown    = 0.30f;
inline constexpr float FightUp     = 0.50f;
inline constexpr float FightDown   = 0.46f;

// Light and a little warm.
// One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White         = {216, 208, 200};
inline constexpr float RimLine     = 4.5f;  // Pixels of the black line around the iris.
inline constexpr bool WholeEye     = true;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep    = 1.55f;
inline constexpr float BallBowl    = -0.10f;
inline constexpr float BallMost    = 0.82f;
inline constexpr float PressMost   = 0.030f;
inline constexpr float PressDrop   = 1.2f;

}  // namespace eyes::feel
