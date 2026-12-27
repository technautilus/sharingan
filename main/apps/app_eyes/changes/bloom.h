/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/kinds/change.h"
#include "../engine/model/feel.h"

namespace eyes::changes {

// To an eye of a higher kind: its colours and its shapes grow out of the pupil, slowly, and going back they draw
// together into it. The eye does not turn.
struct Bloom {
    static constexpr Change How = {
        .turn    = 0.0f,
        .pace    = 3.6f,
        .bounce  = 0.0f,
        .morph   = {0.10f, 0.95f},
        .shutter = feel::Shutter,
        .spread  = {0.0f, 0.9f},
    };
    static constexpr Needs Asks = Needs::Nothing;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return from.kind != to.kind ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
