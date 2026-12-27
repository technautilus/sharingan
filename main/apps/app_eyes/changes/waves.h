/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/kinds/change.h"
#include "../engine/model/feel.h"

namespace eyes::changes {

// The ripples of ripples.h for an eye that does not turn, to, from and between eyes without a white: the waves run out
// from the pupil and take the new eye with them, and no shape swings on its way. In a list it stands behind Ripples:
// eyes that turn get that one, and those that do not are passed on to this.
struct Waves {
    static constexpr Change How = {
        .turn    = 0.0f,
        .pace    = feel::Pace,
        .bounce  = feel::Bounce,
        .pull    = 0.0f,
        .flare   = 0.5f,
        .morph   = 0.9f,
        .shutter = feel::Shutter,
        .colours = Colours::Ripples,
        .spread  = {0.0f, 1.0f},
    };
    static constexpr Needs Asks = Needs::Whole;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return !from.white || !to.white ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
