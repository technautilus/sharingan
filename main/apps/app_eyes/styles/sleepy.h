/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A tired eye: the upper lid is heavy, hangs down to the pupil, and throws a broad shadow. Only a fight or its power
// lifts it. uchiha.h says what each number is, and what every style must keep.
#include "../model/eye_design.h"
#include "mirror.h"
#include "outline.h"

namespace eyes::feel {

// The upper lid lies nearly flat across the iris, just above the pupil, and sinks a little to the outer corner. The
// lower one sags and shows the bottom of the iris.
inline constexpr Outline LeftEye = {-2.20f, 0.16f, 2.22f, 0.32f,
                                    {-0.05f, -3.55f, 0.85f}, {0.40f, 2.60f, 0.85f},
                                    {-0.90f, -0.80f, 0.80f}, {0.45f, 1.60f, 0.90f},
                                    {-0.60f, -0.42f, 0.80f}, {0.45f, 1.05f, 1.00f},
                                    {0.45f, 1.40f, 0.90f}};
#ifdef EYES_RIGHT_EYE
inline constexpr Outline Shape = mirrored(LeftEye);
#else
inline constexpr Outline Shape = LeftEye;
#endif
inline constexpr float IrisSize    = 0.42f;  // As in uchiha.h.

// Where the lids stand: from 0, wide open, to 1, shut. The fight lifts the upper lid by a third.
inline constexpr float UpperRest   = 0.30f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.20f;  // In a fight, and for a while after it.
inline constexpr float LowerAlert  = 0.34f;
inline constexpr float UpperBored  = 0.40f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.44f;
inline constexpr float LidFollow   = 0.70f;  // The lids go this part of the way up and down with the look.
inline constexpr float LowerFollow = 0.25f;

// The shadow of the upper lid. Broad and dark: the lid is heavy.
inline constexpr float ShadowDeep  = 0.32f;
inline constexpr float ShadowOut   = 0.00f;  // Must be 0 for the mirror.
inline constexpr float ShadowLight = 0.58f;

// How far the look goes.
inline constexpr float LookWide    = 0.80f;
inline constexpr float LookUp      = 0.24f;
inline constexpr float LookDown    = 0.32f;
inline constexpr float FightUp     = 0.48f;
inline constexpr float FightDown   = 0.48f;

// A tired grey, a little darker than that of uchiha.h.
// One colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White         = {184, 180, 184};
inline constexpr float RimLine     = 4.5f;  // Pixels of the black line around the iris.
inline constexpr bool WholeEye     = true;

// The ball behind the iris: as in uchiha.h.
inline constexpr float BallDeep    = 1.55f;
inline constexpr float BallBowl    = -0.10f;
inline constexpr float BallMost    = 0.82f;
inline constexpr float PressMost   = 0.030f;
inline constexpr float PressDrop   = 1.2f;

}  // namespace eyes::feel
