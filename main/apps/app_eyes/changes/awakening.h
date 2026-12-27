/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"
#include "../engine/model/words.h"

namespace eyes::changes {

// Three tomoe to the first Mangekyo: the strongest. The tomoe draw together, stretch and are flung into the pattern.
struct Awakening {
    static constexpr Change How = {
        .turn     = 380.0f * feel::Degree,
        .pace     = feel::Pace,
        .bounce   = feel::Bounce,
        .pull     = 0.24f,
        .flare    = 0.35f,
        .morph    = {0.12f, 0.70f},
        .shutter  = feel::Shutter,
        .smear    = 50.0f * feel::Degree,
        .rings    = {0.30f, 0.34f},
        .dissolve = 0.30f,
        .swell    = 14.0f,
        .swollen  = {0.55f, 0.66f},
        .spread   = {0.68f, 0.97f},  // The middle lights up when the pattern is there.
        .pupil    = 38.833f,
    };
    static constexpr Needs Asks = Needs::Nothing;
    static constexpr AskedWords Words = {.kind = "tomoe"};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers& asked)
    {
        return is_kind(from, asked.kind) || is_kind(to, asked.kind) ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
