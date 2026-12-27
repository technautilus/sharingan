/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: the wide eye of the Hyuga, as Hinata has it. Its iris is large, and both lids cut it, as in the
// anime. It is the style of the pack byakugan, whose other eyes say what they change. It is not built unless a pack or the build names it. styles/uchiha.h is the
// style of the watch, and says what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// The upper lid is one taut bow, highest a little before the middle, and the lower one a flatter bow that touches the
// bottom of the iris. Wide open the shadow of the upper lid stands just clear of the whole circle, and no more: this
// eye stares, but it is never torn open. It has no glare: there
// the lids stand as at rest, for Hinata never glares. Shut they meet low.
inline constexpr Outline Shape  = {-1.62f,
                                   0.34f,
                                   1.64f,
                                   -0.18f,
                                   {0.00f, -2.74f, 1.00f},
                                   {0.10f, 2.16f, 1.00f},
                                   {-0.35f, -1.77f, 0.80f},
                                   {0.25f, 1.84f, 0.90f},
                                   {-0.35f, -1.77f, 0.80f},
                                   {0.25f, 1.84f, 0.90f},
                                   {0.25f, 1.29f, 0.80f}};
inline constexpr float IrisSize = 0.58f;  // The iris takes this part of the screen: it is large.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.24f;  // At rest: see above. Less is wider open.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.52f;  // Shaken: she cannot keep up, and the lids sink.
inline constexpr float LowerAlert  = 0.46f;
inline constexpr float UpperBored  = 0.50f;  // When the look slips down: the lid comes with it.
inline constexpr float LowerBored  = 0.42f;
inline constexpr float LidFollow   = 0.80f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.30f;  // and the lower one this part.

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge.
inline constexpr float ShadowDeep =
    0.16f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut =
    0.00f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.72f;  // It leaves this much of the light.

// How far the look goes.
// Further down than to a side. The iris is so large that a look aside is hardly seen; what is seen is the look that
// goes down, and the lid that goes with it.
inline constexpr float LookWide = 0.40f;
inline constexpr float LookUp   = 0.10f;
inline constexpr float LookDown = 0.55f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp   = 0.40f;
inline constexpr float FightDown = 0.40f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// Almost white, and a little cool, so that the lilac of the iris is told from it. It must be one colour of the panel:
// see styles/uchiha.h.
inline constexpr Rgb White     = {240, 244, 248};
inline constexpr float RimLine = 6.0f;  // Pixels of the clean black line around the iris, when the white is there.

// The line along the lids: a bold bow above, wider towards the outer corner, and a thin line below. It has no point
// beyond the corners, which lie near the rim of the screen already.
inline constexpr Rgb LidLine        = {32, 24, 24};
inline constexpr float UpperLineIn  = 0.04f;
inline constexpr float UpperLine    = 0.10f;
inline constexpr float UpperLineOut = 0.12f;
inline constexpr float LowerLineIn  = 0.00f;
inline constexpr float LowerLine    = 0.02f;
inline constexpr float LowerLineOut = 0.03f;
inline constexpr float TipOut       = 0.05f;
// The skin of the face, in one tone to the rim of the screen. It is very light, and the ball is still lighter and
// cooler.
inline constexpr Rgb Skin       = {248, 228, 208};
inline constexpr float SkinFull = 8.0f;
inline constexpr float SkinEnd  = 8.0f;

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
