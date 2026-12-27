/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"

namespace eyes::changes {

// To, from and between eyes without a white, whose rings go on to the corners: ripples. Little spin; the shapes go with the front.
struct Ripples {
    static constexpr Change How = {
        .turn    = 60.0f * feel::Degree,
        .pace    = feel::Pace,
        .bounce  = feel::Bounce,
        .pull    = 0.0f,
        .flare   = 0.5f,
        .morph   = 0.9f,
        .shutter = feel::Shutter,
        .swing   = 40.0f * feel::Degree,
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
