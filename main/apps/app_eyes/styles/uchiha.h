/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: the style of the watch as it comes. A pack that names no style has plain.h. To make your own,
// copy this file, change the numbers, and name your file in a pack or in the build. Lengths are in radii of the iris.
//
// "Make a style" in the README of the app says what a style must keep, and tests/eye_style_test.cpp looks whether it
// does. Above all: both corners lie on the round screen. Wide open, the lids and the shadow stand clear of the iris
// that rests in the middle: a fast turn is drawn without them. The upper lid is never below the lower one. And the
// pupil is seen in every calm pose and in the glare.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// The lids as they rest are measured from a picture of Itachi's calm eye. It is half exposed: a long, low, slanted
// slit, with the inner corner lower than the outer one. The upper lid is one long taut arc that rises from the inner
// corner and runs out level; it hides the upper third of the iris. The lower lid is a flatter arc that cuts a little
// off the bottom of the iris and comes up to the outer corner. White is seen only at the sides of the iris. The
// heights are those of the picture. The eye there is 2.7 times as long as the iris is wide; here it is 2.3 times, as in
// the manga, so that both pointed corners lie on the round screen with the iris at 42 % of it.
//
// Wide open the upper lid is a round arch and both stand clear of the iris, with white all around it: the stare. In
// the glare the upper lid is nearly straight, slanted, just above the pupil. Shut, they meet where the lower lid is.
inline constexpr Outline Shape = {-2.28f, 0.45f, 2.27f, -0.47f,
                                  {0.03f, -3.03f, 1.05f}, {1.90f, 3.00f, 0.80f},
                                  {-1.576f, -0.615f, 0.70f}, {1.03f, 1.09f, 2.00f},
                                  {-0.40f, -0.33f, 0.70f}, {1.03f, 0.82f, 2.00f},
                                  {1.03f, 0.91f, 2.00f}};
inline constexpr float IrisSize    = 0.42f;  // The iris takes this part of the screen: the eye is 2.3 times as long.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.19f;  // At rest the lids are those of the calm eye: the upper one hides the top third
inline constexpr float LowerRest   = 0.40f;  // of the iris, and the lower one cuts a little off its bottom. Less is wider open.
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.14f;  // In a fight, and for a while after it: more open, but not torn open.
inline constexpr float LowerAlert  = 0.36f;
inline constexpr float UpperBored  = 0.31f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.46f;
inline constexpr float LidFollow   = 0.60f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.30f;  // and the lower one this part.

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge.
inline constexpr float ShadowDeep  = 0.20f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut   = 0.20f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.75f;  // It leaves this much of the light.

// How far the look goes.
inline constexpr float LookWide    = 0.85f;  // As far to a side as it goes: there the iris is in the corner.
inline constexpr float LookUp      = 0.26f;
inline constexpr float LookDown    = 0.32f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp     = 0.50f;
inline constexpr float FightDown   = 0.48f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// Light and a little cool. It must be one colour of the panel, in the middle between its neighbours: red and blue in
// steps of 8, green in steps of 4. So it has no pattern of thresholds, and its tint stays when the light changes a
// little.
inline constexpr Rgb White      = {192, 192, 208};
inline constexpr float RimLine  = 4.5f;  // Pixels of the clean black line around the iris, when the white is there.
// Off: no light beside the iris. After the first blink it is still the round pattern, between its lids and on its
// ball, which is much less work for each picture: the white, or the whole eye of the Rinnegan, is most of the rest.
inline constexpr bool WholeEye  = true;

// The ball behind the iris (engine/view/eyeball.h).
inline constexpr float BallDeep = 1.55f;  // From the middle of the ball to the rim of the iris: less turns it more.
// The iris is a slightly raised dome, like the clear front of an eye: its middle lies before its rim. So the pupil
// leads a little towards the side that the eye looks to, and the far half of the pattern is squeezed more than the
// near one. A hollow iris, with a number above zero, lets the pupil lag behind: such an eye seems to look elsewhere.
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;   // The sine of the angle that the ball turns at most.
inline constexpr float PressMost = 0.030f;  // A shut lid presses the ball flat by this part,
inline constexpr float PressDrop = 1.2f;    // and pushes it down by so many times that.

}  // namespace eyes::feel
