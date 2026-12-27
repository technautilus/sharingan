/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/kinds/change.h"
#include "../engine/model/feel.h"

namespace eyes::changes {

// To, from and between eyes without a white: the light goes out, and the next eye lights up in the dark. One becomes
// the other where nobody sees it. The eye does not turn.
struct Kindle {
    static constexpr Change How = {
        .turn     = 0.0f,
        .pace     = 6.0f,
        .bounce   = 0.0f,
        .morph    = {0.45f, 0.55f},  // Only in the dark.
        .shutter  = feel::Shutter,
        .dissolve = 0.40f,
        .spread   = {0.45f, 0.55f},
        .in_place = true,
        .dark     = 1.0f,
        .darkened = {0.42f, 0.58f},
    };
    static constexpr Needs Asks = Needs::Nothing;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return !from.white || !to.white ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
