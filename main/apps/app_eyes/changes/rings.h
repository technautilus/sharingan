/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"

namespace eyes::changes {

// From one Mangekyo to another: the old pattern dissolves into rings, and the new one comes out of them.
struct Rings {
    static constexpr Change How = {
        .turn     = 300.0f * feel::Degree,
        .pace     = feel::Pace,
        .bounce   = feel::Bounce,
        .pull     = 0.07f,
        .flare    = 0.14f,
        .morph    = {0.18f, 0.68f},
        .shutter  = feel::Shutter,
        .smear    = feel::AllRings,
        .rings    = {0.30f, 0.55f},
        .dissolve = 0.30f,
        .spread   = {0.15f, 0.75f},
    };
    static constexpr Needs Asks = Needs::Nothing;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return &to < &from ? Way::Backward : Way::Forward;
    }
};

}  // namespace eyes::changes
