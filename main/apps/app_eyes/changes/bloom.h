/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/kinds/change.h"
#include "../engine/model/feel.h"

namespace eyes::changes {

// To an eye of a higher kind: the old pattern sinks into the iris where it stands. Then the colours and the shapes of
// the new eye grow out of the pupil, slowly. Going back they draw together into it, and the old pattern comes out
// again. The eye does not turn.
struct Bloom {
    static constexpr Change How = {
        .turn    = 0.0f,
        .pace    = 3.6f,
        .bounce  = 0.0f,
        .morph   = {0.26f, 0.95f},
        .shutter = feel::Shutter,
        .spread  = {0.10f, 0.95f},
        .sink    = {0.0f, 0.30f},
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
