/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The eye of Orochimaru, measured from frames of the series: a slanted almond. Its upper lid rises steeply from the low
// inner corner and runs on to the high outer one nearly as a straight line, and the lower lid lies flat and turns up
// late. uchiha.h says what each number is, and what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

inline constexpr Outline Shape  = {-1.86f,
                                   0.70f,
                                   2.00f,
                                   -0.62f,
                                   {-0.70f, -2.52f, 1.10f},
                                   {0.95f, 1.66f, 1.30f},
                                   {-1.00f, -1.02f, 1.00f},
                                   {1.00f, 1.52f, 1.30f},
                                   {-0.90f, -0.30f, 0.80f},
                                   {0.95f, 0.92f, 1.30f},
                                   {1.00f, 0.95f, 1.30f}};
inline constexpr float IrisSize = 0.46f;  // The iris takes this part of the screen.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.19f;  // At rest a lid lies on its arc of rest.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare: both pass just clear of the iris.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.14f;  // In a fight, and for a while after it: more open, but not torn open.
inline constexpr float LowerAlert  = 0.36f;
inline constexpr float UpperBored  = 0.27f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.42f;
inline constexpr float LidFollow   = 0.40f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.15f;  // and the lower one this part.

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge.
inline constexpr float ShadowDeep =
    0.30f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut =
    0.00f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.72f;  // It leaves this much of the light.

// How far the look goes.
inline constexpr float LookWide = 0.72f;  // As far to a side as it goes: there the iris is in the corner.
inline constexpr float LookUp   = 0.20f;
inline constexpr float LookDown = 0.24f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp   = 0.38f;
inline constexpr float FightDown = 0.38f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// It must be one colour of the panel, in the middle between its neighbours: red and blue in
// steps of 8, green in steps of 4. So it has no pattern of thresholds, and its tint stays when the light changes a
// little.
inline constexpr Rgb White     = {240, 244, 240};
inline constexpr float RimLine = 4.5f;  // Pixels of the clean black line around the iris, when the white is there.
// Off: no light beside the iris. After the first blink it is still the round pattern, between its lids and on its
// ball, which is much less work for each picture: the white, or the whole eye of the Rinnegan, is most of the rest.
inline constexpr bool WholeEye = true;

// The ball behind the iris (engine/view/eyeball.h).
inline constexpr float BallDeep = 1.55f;  // From the middle of the ball to the rim of the iris: less turns it more.
// The iris is a slightly raised dome, like the clear front of an eye: its middle lies before its rim. So the pupil
// leads a little towards the side that the eye looks to, and the far half of the pattern is squeezed more than the
// near one. A hollow iris, with a number above zero, lets the pupil lag behind: such an eye seems to look elsewhere.
inline constexpr float BallBowl  = -0.10f;
inline constexpr float BallMost  = 0.82f;   // The sine of the angle that the ball turns at most.
inline constexpr float PressMost = 0.030f;  // A shut lid presses the ball flat by this part,
inline constexpr float PressDrop = 1.2f;    // and pushes it down by so many times that.

// A clean line all around, a little heavier above, as the frames have it.
inline constexpr Rgb LidLine        = {16, 16, 16};
inline constexpr float UpperLineIn  = 0.04f;  // At the inner corner,
inline constexpr float UpperLine    = 0.07f;  // half way between the corners,
inline constexpr float UpperLineOut = 0.09f;  // and at the outer corner.
inline constexpr float LowerLineIn  = 0.03f;
inline constexpr float LowerLine    = 0.03f;
inline constexpr float LowerLineOut = 0.04f;
inline constexpr float TipIn        = 0.00f;
inline constexpr float TipOut       = 0.07f;  // The point ends before the rim of the screen.
inline constexpr float TipOutDrop   = 0.00f;

// His skin is chalk. The white of the eye is the lighter one. It is one tone up to the rim of the screen: a skin that
// fades costs more time.
inline constexpr Rgb Skin       = {224, 224, 216};
inline constexpr float SkinFull = 8.00f;
inline constexpr float SkinEnd  = 8.00f;

}  // namespace eyes::feel
