/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A cold eye: narrow and sharp. The upper lid is one long, nearly straight line that comes down over the iris, and the
// outer corner is a point drawn far up. uchiha.h says what each number is, and what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/mirror.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// The upper lid turns close to the inner corner and then runs straight up to the outer one, just above the pupil. The
// lower lid is flat and cuts the iris too. The glare leaves a slit, as wide as the pupil.
inline constexpr Outline LeftEye = {-2.31f, 0.42f, 2.22f, -0.72f,
                                    {-0.10f, -2.90f, 0.85f}, {0.60f, 2.75f, 0.80f},
                                    {-1.30f, -0.52f, 0.70f}, {0.95f, 1.08f, 1.30f},
                                    {-0.80f, -0.17f, 0.70f}, {0.95f, 0.76f, 1.30f},
                                    {0.95f, 0.82f, 1.30f}};
#ifdef EYES_RIGHT_EYE
inline constexpr Outline Shape = mirrored(LeftEye);
#else
inline constexpr Outline Shape = LeftEye;
#endif
inline constexpr float IrisSize    = 0.42f;  // As in uchiha.h.

// Where the lids stand: from 0, wide open, to 1, shut. They move little.
inline constexpr float UpperRest   = 0.19f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.15f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.37f;
inline constexpr float UpperBored  = 0.27f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.44f;
inline constexpr float LidFollow   = 0.45f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.20f;

// The shadow of the upper lid. A thin, hard one.
inline constexpr float ShadowDeep  = 0.13f;
inline constexpr float ShadowOut   = 0.00f;  // Must be 0 for the mirror.
inline constexpr float ShadowLight = 0.62f;

// How far the look goes. It moves its look, not its lids.
inline constexpr float LookWide    = 0.85f;
inline constexpr float LookUp      = 0.24f;
inline constexpr float LookDown    = 0.28f;
inline constexpr float FightUp     = 0.46f;
inline constexpr float FightDown   = 0.44f;

// Cool, and a little darker than that of uchiha.h.
// One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White         = {176, 184, 208};
inline constexpr float RimLine     = 4.5f;  // Pixels of the black line around the iris.
inline constexpr bool WholeEye     = true;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep    = 1.55f;
inline constexpr float BallBowl    = -0.10f;
inline constexpr float BallMost    = 0.82f;
inline constexpr float PressMost   = 0.030f;
inline constexpr float PressDrop   = 1.2f;

}  // namespace eyes::feel
