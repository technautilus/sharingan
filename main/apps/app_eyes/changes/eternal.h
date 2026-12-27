/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"

namespace eyes::changes {

// From a Mangekyo to the Eternal one of the same person: the own pattern stays and only turns, while the brother's
// turns in from the rim and joins it. Nothing is blurred more than it moves, and nothing draws together. The turn is
// changed so much that the own pattern lands exactly in its place: by up to 60 degrees where it is the same after every
// 120.
struct Eternal {
    static constexpr Change How = {
        .turn    = 240.0f * feel::Degree,
        .pace    = feel::Pace,
        .bounce  = feel::Bounce,
        .flare   = 0.18f,
        .morph   = {0.10f, 0.94f},  // Of a brother's part that was still on its way.
        .shutter = feel::Shutter,
        .guests  = {0.10f, 0.94f},
        .swing   = 100.0f * feel::Degree,
        .spread  = {0.66f, 0.97f},  // The middle changes when both patterns are there.
    };
    static constexpr Needs Asks = Needs::Own;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    // Also an eye that names it needs the shapes of the other one in its own.
    static bool can(const EyeDesign&, const EyeDesign&)
    {
        return false;
    }
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return contains(to, from) ? Way::Forward : contains(from, to) ? Way::Backward : Way::None;
    }
};

}  // namespace eyes::changes
