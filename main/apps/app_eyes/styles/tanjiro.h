/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Tanjiro's eye: the lids of the style kimetsu, with the line along them and his skin. It is the style of the pack
// kimetsu, and the other three of that pack say what they change of it. What is his alone goes in here, and not in
// styles/kimetsu.h, which other packs wear. styles/uchiha.h says what every style must keep.
#include "../engine/model/eye_design.h"
#include "../engine/kinds/outline.h"

namespace eyes::feel {

// In the stills the eye is three quarters as high as it is long, and its iris is a tall oval that both lids touch. The
// iris here is round, so the eye is a little lower: seven tenths. What is kept is what makes the look. The iris is
// large, and the lids hold it: each touches it, so no white is seen above or below it, only at its sides. Both lids are
// nearly halves of an oval, drawn by far points that pull little, so the corners are nearly round and nothing of the
// eye is a tip. The outer corner lies a little higher than the inner one.
inline constexpr Outline Shape     = {-1.42f,
                                      0.20f,
                                      1.42f,
                                      -0.04f,
                                      {-0.08f, -4.78f, 0.35f},
                                      {0.10f, 4.09f, 0.35f},
                                      {-0.08f, -4.09f, 0.35f},
                                      {0.10f, 3.55f, 0.35f},
                                      {-0.30f, -1.47f, 0.45f},
                                      {0.10f, 2.93f, 0.35f},
                                      {0.10f, 2.30f, 0.35f}};
inline constexpr float IrisSize    = 0.54f;  // The iris takes this part of the screen: the eye is 1.4 times as long.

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

// The shadow of the upper lid, as a cel has it: one flat tone with a clean edge. The series draws hardly any: the
// upper part of its irises is dark already.
inline constexpr float ShadowDeep  = 0.10f;  // Radii that it reaches below the lid where it is deepest: none in the corners.
inline constexpr float ShadowOut   = 0.00f;  // Its edge turns this part of the way further towards the outer corner than the lid.
inline constexpr float ShadowLight = 0.80f;  // It leaves this much of the light.

// How far the look goes.
inline constexpr float LookWide    = 0.36f;  // As far to a side as it goes: the eye is hardly longer than its iris.
inline constexpr float LookUp      = 0.16f;
inline constexpr float LookDown    = 0.18f;
// In a fight the look goes much further up and down than a calm eye ever looks: half of the iris goes behind a lid,
// and the white is seen at the other side of it. So up, down, left and right are four clear directions.
inline constexpr float FightUp     = 0.30f;
inline constexpr float FightDown   = 0.30f;

// The eye as a whole, from the first blink on: the white around the iris, painted like a cel. It is one even tone
// from the iris to the lids, so that the whole outline of the eye is read from corner to corner, and nothing glows or
// fades. The last eyes have none: their rings go on to the corners.
// A clean white with the least warmth. It must be one colour of the panel: see styles/uchiha.h.
inline constexpr Rgb White      = {240, 236, 232};
inline constexpr float RimLine  = 5.0f;  // Pixels of the clean black line around the iris: the series draws it heavy.
// The line along the lids, measured on the character page of the arc of Mugen Train, on his calm face: a heavy bow of
// the darkest red above, three tenths of the radius of the iris over it. Its ends hang a little, and there it stops:
// the steep sides of the eye have no line. So the line is thin at the corners, where a wide one would stand as a block.
// Below a thin stroke under the iris, which reaches neither corner.
inline constexpr Rgb LidLine        = {40, 24, 32};
inline constexpr float UpperLineIn  = 0.10f;
inline constexpr float UpperLine    = 0.32f;
inline constexpr float UpperLineOut = 0.10f;
inline constexpr float LowerLineIn  = 0.00f;
inline constexpr float LowerLine    = 0.06f;
inline constexpr float LowerLineOut = 0.00f;
inline constexpr float TipIn        = 0.08f;
inline constexpr float TipOut       = 0.14f;
inline constexpr float TipOutDrop   = 0.06f;  // The end of the bow hangs a little.
inline constexpr float LowerLineShut =
    0.00f;  // Shut, the series draws one stroke, in a flat bow: that is the last arc of Shape.

// The skin of the face around the eye, in the tone of a still by day (episode 25). One tone to the rim of the screen: a
// skin that fades costs the watch much more in every picture.
inline constexpr Rgb Skin       = {248, 216, 176};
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

// The fold above the upper lid, as in a still of the film: one fine line that begins above the outer rim of the iris
// and ends above the inner corner.
inline constexpr float Fold     = 0.030f;
inline constexpr float FoldAway = 0.38f;
inline constexpr float FoldIn   = 0.00f;
inline constexpr float FoldOut  = 0.46f;

}  // namespace eyes::feel
