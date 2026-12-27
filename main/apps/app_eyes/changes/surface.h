/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/kinds/change.h"
#include "../engine/model/feel.h"

namespace eyes::changes {

// Between an eye that has no pattern and one of the same kind that has one: the pattern comes out of the iris where it
// stands, quickly, and sinks back into it. The eye does not turn.
struct Surface {
    static constexpr Change How = {
        .turn     = 0.0f,
        .pace     = 13.0f,
        .bounce   = 0.0f,
        .morph    = {0.05f, 0.95f},
        .shutter  = feel::Shutter,
        .spread   = {0.0f, 0.9f},
        .in_place = true,
    };
    static constexpr Needs Asks = Needs::Nothing;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return from.kind == to.kind && from.contours.empty() != to.contours.empty()
                   ? (from.contours.empty() ? Way::Forward : Way::Backward)
                   : Way::None;
    }
};

}  // namespace eyes::changes
