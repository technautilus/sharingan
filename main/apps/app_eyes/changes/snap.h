/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"
#include "../engine/model/words.h"
#include <algorithm>

namespace eyes::changes {

// Between two Mangekyo of three blades: each blade folds over into one of the new eye, and the pattern snaps into its
// place, a little too far and back, like a lock. The shortest change, and the only one between two Mangekyo that hides
// nothing: no rings, no pupil, only the lines themselves.
//
// It is for simple patterns that stand three times around the middle. There every shape finds one like it. A shape
// with a hole, or one that stands there more often, would go through a crowd of splinters on its way.
struct Snap {
    static constexpr int MostShapes = 2;  // That an eye may have, each of them three times.

    static constexpr Change How = {
        .turn    = 120.0f * feel::Degree,  // From one blade to the next.
        .pace    = 12.0f,                  // The outlines are there after a fifth of a second.
        .bounce  = 0.12f,                  // It swings over by 14 degrees: that is the snap.
        .flare   = 0.16f,
        .morph   = {0.05f, 0.95f},
        .shutter = feel::Shutter,
        .spread  = {0.05f, 0.95f},
    };
    static constexpr Needs Asks = Needs::Nothing;
    static constexpr AskedWords Words = {.kind = "mangekyo"};
    static bool blades(const EyeDesign& eye)
    {
        return !eye.contours.empty() && int(eye.contours.size()) <= MostShapes &&
               std::all_of(eye.contours.begin(), eye.contours.end(),
                           [](const Contour& shape) { return shape.repeat == 3 && !shape.hole; });
    }
    // An eye that names it may be of any kind, but it needs the blades.
    static bool can(const EyeDesign& from, const EyeDesign& to)
    {
        return blades(from) && blades(to);
    }
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers& asked)
    {
        return is_kind(from, asked.kind) && is_kind(to, asked.kind) && can(from, to) ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
