/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of an eye that is nobody's: level, symmetric, without a mood and without a line. It says nothing about who
// looks at you, and is a place to begin from. It is not built unless a pack or the build names it. styles/uchiha.h says
// what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// Both corners lie at the same height and equally far from the middle, and every arc is pulled from the middle: the
// left half is the mirror of the right one. So it is a left eye and a right one.
//
// At rest it is open as a person's eye is: about 10 mm, where the iris is about 11.5 mm across (Wikipedia, "Palpebral
// fissure" and "Cornea"), which is 1.7 radii of the iris. The upper lid hides a little of the top of the iris, and
// the lower one touches its bottom. A person's eye is 30 mm long, five radii: here it is 4.5, as the round screen has
// no room for more. Wide open, both lids stand clear of the iris. In the glare both come nearer, and stay level.
inline constexpr Outline Shape  = {-2.25f, 0.10f, 2.25f, 0.10f,
                                   {0.00f, -3.25f, 1.00f}, {0.00f, 2.90f, 1.00f},
                                   {0.00f, -1.60f, 1.00f}, {0.00f, 1.86f, 1.00f},
                                   {0.00f, -0.90f, 1.00f}, {0.00f, 1.50f, 1.00f},
                                   {0.00f, 1.60f, 1.00f}};
inline constexpr float IrisSize = 0.42f;  // The iris takes this part of the screen.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest. Alert or bored, they stand as at rest: this eye shows no mood.
inline constexpr float UpperRest   = 0.19f;
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = UpperRest;
inline constexpr float LowerAlert  = LowerRest;
inline constexpr float UpperBored  = UpperRest;
inline constexpr float LowerBored  = LowerRest;
inline constexpr float LidFollow   = 0.60f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.30f;  // and the lower one this part.

// The shadow of the upper lid, one flat tone with a clean edge. It leans to no side, so the eye has a mirror. With this
// white and 0.77 of the light it is a grey too: with 0.75 it is a little green.
inline constexpr float ShadowDeep  = 0.20f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut   = 0.00f;
inline constexpr float ShadowLight = 0.77f;  // It leaves this much of the light.

// How far the look goes: to a side, up and down, and up and down in a fight.
inline constexpr float LookWide  = 0.85f;
inline constexpr float LookUp    = 0.26f;
inline constexpr float LookDown  = 0.32f;
inline constexpr float FightUp   = 0.50f;
inline constexpr float FightDown = 0.48f;

// A light grey without a tint: as the panel has it, 25 of 31 parts of red and of blue, and 51 of 63 of green. It must
// be one colour of the panel: red and blue in steps of 8, green in steps of 4.
inline constexpr Rgb White     = {200, 204, 200};
inline constexpr float RimLine = 0.0f;  // Pixels of the black line around the iris: none, it ends in its own soft rim.
inline constexpr bool WholeEye = true;  // The white is drawn.

// The ball behind the iris (engine/view/eyeball.h).
inline constexpr float BallDeep  = 1.55f;   // From the middle of the ball to the rim of the iris: less turns it more.
inline constexpr float BallBowl  = -0.10f;  // The middle of the iris lies before its rim: a slightly raised dome.
inline constexpr float BallMost  = 0.82f;   // The sine of the angle that the ball turns at most.
inline constexpr float PressMost = 0.030f;  // A shut lid presses the ball flat by this part,
inline constexpr float PressDrop = 1.2f;    // and pushes it down by so many times that.

}  // namespace eyes::feel
