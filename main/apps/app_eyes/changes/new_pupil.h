/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"

namespace eyes::changes {

// Between two eyes whose whole pattern is one pupil in the middle: round, a slit, a bar, a cross. The eye does not
// spin. The pupil flows from its old form into the new one where it stands, the new colours run out from the middle to
// the rim, and the iris lights up. The colours go first, so that a white light in the pupil is gone before the pupil
// moves away from it; backward the light comes last.
struct NewPupil {
    static constexpr Change How = {
        .turn    = 0.0f,
        .pace    = 7.0f,
        .bounce  = 0.0f,
        .flare   = 0.30f,
        .morph   = {0.24f, 0.90f},
        .shutter = feel::Shutter,
        .spread  = {0.00f, 0.66f},
    };
    static constexpr Needs Asks = Needs::Nothing;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    // One black shape that stands once and is not repeated around the middle, and maybe the light in it.
    static bool one_pupil(const EyeDesign& eye)
    {
        return !eye.contours.empty() && eye.contours.size() <= 2 &&
               std::all_of(eye.contours.begin(), eye.contours.end(), [](const Contour& c) { return c.repeat == 1; });
    }
    // Also for an eye that names it: this is all that it asks for.
    static bool can(const EyeDesign& from, const EyeDesign& to)
    {
        return one_pupil(from) && one_pupil(to);
    }
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return can(from, to) ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
