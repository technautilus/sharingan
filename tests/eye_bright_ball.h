/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A style for the tests, which no part of the app has: it says four things, and leaves all else to the style of its
// pack. A white that is nearly the lightest colour of the panel, and no line around the iris: both are easy to find
// in a picture. A ball that a shut lid presses twice as flat as in the styles of the app: so a pose that was taken
// with the numbers of another eye is found. And a ball that turns less under the same look: so a ball that was drawn
// with the numbers of another eye is found.
#include "../main/apps/app_eyes/engine/model/eye_design.h"

namespace eyes::feel {

inline constexpr Rgb White       = {248, 248, 248};
inline constexpr float RimLine   = 0.0f;
inline constexpr float PressMost = 0.060f;
inline constexpr float BallDeep  = 1.75f;

}  // namespace eyes::feel
