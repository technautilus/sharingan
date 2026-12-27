/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// The shape of the eye: the calm, half-shut eye of Makima in Chainsaw Man, after the character art of the anime. It is
// not built unless a pack or the build names it. styles/uchiha.h is the style of the watch, and says what every style
// must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// A long eye that is never wide. The upper lid is one soft bow that hides the top quarter of the iris, and the lower
// one lies on its bottom: white is seen only at the sides. The outer corner lies a little higher than the inner one,
// but lower than the top of the bow, so the eye looks gentle and gives nothing away.
inline constexpr Outline Shape     = {-1.90f,
                                      0.30f,
                                      1.85f,
                                      0.06f,
                                      {-0.27f, -3.75f, 0.60f},
                                      {0.30f, 2.82f, 0.50f},
                                      {-0.27f, -2.00f, 0.60f},
                                      {0.30f, 2.37f, 0.50f},
                                      {-0.40f, -1.15f, 0.60f},
                                      {0.30f, 1.98f, 0.50f},
                                      {0.30f, 1.80f, 0.50f}};
inline constexpr float IrisSize    = 0.46f;  // The iris takes this part of the screen: the eye is nearly twice as long.

// Where the lids stand. Each has a number from 0, wide open, to 1, shut; the lower one has a short way. At the number
// of its rest a lid lies on its arc of rest.
inline constexpr float UpperRest   = 0.24f;  // At rest: see above. Less is wider open.
inline constexpr float LowerRest   = 0.40f;
inline constexpr float UpperWide   = 0.00f;  // The stare: both stand clear of the iris, with white all around it.
inline constexpr float LowerWide   = 0.00f;
inline constexpr float UpperAlert  = 0.12f;  // In a fight, and for a while after it: more open, but not torn open.
inline constexpr float LowerAlert  = 0.22f;
inline constexpr float UpperBored  = 0.40f;  // When it has lost interest.
inline constexpr float LowerBored  = 0.44f;
inline constexpr float LidFollow   = 0.45f;  // The upper lid goes this part of the way up and down with the look,
inline constexpr float LowerFollow = 0.20f;  // and the lower one this part.

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge, as her lashes throw it.
inline constexpr float ShadowDeep  = 0.22f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut   = 0.00f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.70f;  // It leaves this much of the light.

// How far the look goes.
inline constexpr float LookWide    = 0.62f;  // As far to a side as it goes: there the iris is in the corner.
inline constexpr float LookUp      = 0.14f;
inline constexpr float LookDown    = 0.20f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp     = 0.36f;
inline constexpr float FightDown   = 0.36f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// A clean white with the least warmth. It must be one colour of the panel: see styles/uchiha.h.
inline constexpr Rgb White      = {240, 236, 232};
inline constexpr float RimLine  = 3.5f;  // Pixels of the clean black line around the iris, when the white is there.
// The line along the lids, measured on a close view of her in the anime: above a nearly straight, dark band, four
// tenths of the radius of the iris over it, which runs out far beyond the outer corner as one long lash and sinks to
// the inner one. Below there is next to nothing: a few lashes as thin as a hair, which a line cannot say.
inline constexpr Rgb LidLine         = {48, 36, 32};
inline constexpr float UpperLineIn   = 0.12f;
inline constexpr float UpperLine     = 0.34f;
inline constexpr float UpperLineOut  = 0.18f;
inline constexpr float LowerLineIn   = 0.00f;
inline constexpr float LowerLine     = 0.03f;
inline constexpr float LowerLineOut  = 0.03f;
inline constexpr float TipIn         = 0.10f;
inline constexpr float TipOut        = 0.26f;
inline constexpr float TipOutDrop    = -0.10f;
inline constexpr float LowerLineShut = 0.00f;  // Shut, it is one stroke.

// The skin of the face around the eye, in the tone of the same still. One tone to the rim of the screen: a skin that
// fades costs the watch much more in every picture.
inline constexpr Rgb Skin       = {240, 216, 184};
inline constexpr float SkinFull = 8.0f;
inline constexpr float SkinEnd  = 8.0f;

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

// The fold lies high above her line, and only over the inner part of the eye.
inline constexpr float Fold     = 0.030f;
inline constexpr float FoldAway = 0.70f;
inline constexpr float FoldIn   = 0.00f;
inline constexpr float FoldOut  = 1.25f;

}  // namespace eyes::feel
