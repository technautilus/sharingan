/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: that of Naruto Uzumaki, measured from pictures of the anime. Large, open and nearly level, with
// a high upper lid, a low inner corner, an outer corner that lies higher and close to the iris, and an iris that
// touches both lids. It is not built unless a pack or the build names it. styles/uchiha.h is the style of the watch,
// and says what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// At rest both lids touch the iris: the upper one lies on its top, and the lower one runs along its bottom. So the
// white is at its two sides. In the glare the upper lid falls towards the inner corner, as brows do that are drawn
// together, and hides the upper third.
inline constexpr Outline Shape  = {-1.62f,
                                   0.70f,
                                   1.40f,
                                   -0.48f,
                                   {-0.20f, -3.25f, 0.80f},
                                   {0.62f, 1.72f, 1.60f},
                                   {-0.25f, -2.40f, 0.80f},
                                   {0.70f, 1.50f, 1.60f},
                                   {0.50f, -1.25f, 0.80f},
                                   {0.75f, 1.28f, 1.60f},
                                   {0.70f, 1.22f, 1.10f}};
inline constexpr float IrisSize = 0.44f;  // The iris takes this part of the screen: so all of the eye fits on it.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.20f;  // At rest: see above. Less is wider open.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.10f;  // In a fight, and for a while after it: more open, but not torn open.
inline constexpr float LowerAlert  = 0.20f;
inline constexpr float UpperBored  = 0.42f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.46f;
inline constexpr float LidFollow   = 0.45f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.20f;  // and the lower one this part.

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge.
inline constexpr float ShadowDeep =
    0.20f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut =
    0.00f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.72f;  // It leaves this much of the light: the light grey of the anime.

// How far the look goes.
inline constexpr float LookWide = 0.40f;  // As far to a side as it goes: there the iris is in the corner.
inline constexpr float LookUp   = 0.24f;
inline constexpr float LookDown = 0.30f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp   = 0.42f;
inline constexpr float FightDown = 0.42f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// Nearly white, a little cool. It must be one colour of the panel: see styles/uchiha.h.
inline constexpr Rgb White     = {224, 228, 232};
inline constexpr float RimLine = 4.0f;  // Pixels of the clean black line around the iris, when the white is there.
// The line along the lids, nearly black and as wide as in the stills: a heavy bow above, whose outer end runs out to a
// point that sinks a little, and a line a third as wide below, which begins as nothing at the inner corner.
inline constexpr Rgb LidLine         = {24, 16, 16};
inline constexpr float UpperLineIn   = 0.12f;
inline constexpr float UpperLine     = 0.35f;
inline constexpr float UpperLineOut  = 0.36f;
inline constexpr float LowerLineIn   = 0.00f;
inline constexpr float LowerLine     = 0.12f;
inline constexpr float LowerLineOut  = 0.16f;
inline constexpr float LowerLineShut = 0.00f;  // Shut, one stroke is left, as in a drawing.
inline constexpr float TipIn         = 0.00f;
inline constexpr float TipOut        = 0.20f;
inline constexpr float TipOutDrop    = 0.10f;

// The skin of his face around the eye: one tone to beyond the rim of the screen. One that fades asks for much more
// time.
inline constexpr Rgb Skin       = {232, 200, 168};
inline constexpr float SkinFull = 8.00f;
inline constexpr float SkinEnd  = 8.00f;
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

}  // namespace eyes::feel
