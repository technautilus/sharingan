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

// To and from an eye with the tag `kamui`: a power that sucks whatever it looks at into the eye. So the old pattern whirls
// into the pupil, and the new one whirls out of it.
//
// The shapes draw together with the speed of the spin, and are in the pupil where it is fastest. All pieces lie evenly
// around the middle of the way, so that the way back is as good as the way there.
struct Kamui {
    static constexpr Change How = {
        .turn   = 200.0f * feel::Degree,
        .pace   = 12.5f,  // Faster than the others: the pattern is away for a moment only.
        .bounce = feel::Bounce,
        // The whole pattern is as small as the pupil then. With more, its last step to rest would be too large.
        .pull  = 0.80f,
        .flare = 0.10f,
        .morph = {0.04f, 0.96f},  // Nobody sees most of it. Shapes that wait do not draw together: so it begins early.
        .shutter  = feel::Shutter,
        .dissolve = 0.32f,
        .swell    = 10.0f,  // Some of these eyes have no pupil: there it opens for as long as something goes into it.
        .swollen  = {0.38f, 0.62f},
        .spread   = {0.28f, 0.72f},
        .pupil    = 38.833f,
    };
    static constexpr Needs Asks = Needs::Nothing;
    static constexpr AskedWords Words = {.tags = "kamui"};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers& asked)
    {
        return has_tags(from, asked.tags) || has_tags(to, asked.tags) ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
