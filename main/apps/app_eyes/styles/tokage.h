/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: that of a reptile, in the manner of dark fantasy. A long slanted almond, no white but a dark
// skin of the ball, and an iris that fills nearly all of the opening. It is not built unless a pack or the build
// names it. styles/uchiha.h is the style of the watch, and says what every style must keep.
#include "../model/eye_design.h"
#include "outline.h"

namespace eyes::feel {

// The two lids are alike, turned upside down: such an eye has no lashes and no soft side. At rest each of them cuts off a
// little of the iris.
inline constexpr Outline Shape = {-1.80f, 0.60f, 1.80f, -0.56f,
                                  {-0.42f, -2.30f, 1.20f}, {0.50f, 2.30f, 1.20f},
                                  {-0.80f, -1.36f, 1.30f}, {0.80f, 1.36f, 1.30f},
                                  {-0.60f, -0.62f, 1.10f}, {0.70f, 0.85f, 1.20f},
                                  {0.75f, 0.62f, 1.10f}};
inline constexpr float IrisSize    = 0.50f;  // The iris takes this part of the screen.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.22f;  // At rest: see above. Less is wider open.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.10f;  // In a fight, and for a while after it: more open, but not torn open.
inline constexpr float LowerAlert  = 0.25f;
inline constexpr float UpperBored  = 0.42f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.55f;
inline constexpr float LidFollow   = 0.35f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.25f;  // and the lower one this part.

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge.
inline constexpr float ShadowDeep  = 0.16f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut   = 0.10f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.55f;  // It leaves this much of the light: under a heavy brow.

// How far the look goes.
inline constexpr float LookWide    = 0.62f;  // As far to a side as it goes: there the iris is in the corner.
inline constexpr float LookUp      = 0.18f;
inline constexpr float LookDown    = 0.22f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp     = 0.36f;
inline constexpr float FightDown   = 0.36f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// Where others have a white this eye is dark, like wet stone. It must be one colour of the panel: see styles/uchiha.h.
inline constexpr Rgb White      = {56, 52, 24};
inline constexpr float RimLine  = 3.0f;  // Pixels of the clean black line around the iris, when the white is there.
// Off: no light beside the iris. After the first blink it is still the round pattern, between its lids and on its
// ball, which is much less work for each picture: the white, or the whole eye of the Rinnegan, is most of the rest.
inline constexpr bool WholeEye  = true;

// The ball behind the iris (view/eyeball.h).
inline constexpr float BallDeep = 1.55f;  // From the middle of the ball to the rim of the iris: less turns it more.
// The iris is a slightly raised dome, like the clear front of an eye: its middle lies before its rim. So the pupil
// leads a little towards the side that the eye looks to, and the far half of the pattern is squeezed more than the
// near one. A hollow iris, with a number above zero, lets the pupil lag behind: such an eye seems to look elsewhere.
inline constexpr float BallBowl  = -0.16f;
inline constexpr float BallMost  = 0.82f;   // The sine of the angle that the ball turns at most.
inline constexpr float PressMost = 0.030f;  // A shut lid presses the ball flat by this part,
inline constexpr float PressDrop = 1.2f;    // and pushes it down by so many times that.

}  // namespace eyes::feel
