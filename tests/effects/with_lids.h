/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// For the tests of effects that move the lids and the look: one use of one, picture by picture.
#pragma once
#include "effect_check.h"

namespace eyes {

struct Moment {
    float at;  // Seconds since it began.
    Pose pose;
    Lean lean;
};

inline std::vector<Moment> moments(Effect& effect, const EyeDesign& eye, uint32_t seed, float pace)
{
    Dice dice(seed * 2654435761u);
    effect.plan({eye, pace}, dice);
    effect.begin();
    std::vector<Moment> all;
    for (;;) {
        effect.update(Refresh);
        if (effect.over()) return all;
        Moment now{(all.size() + 1) * Refresh, {}, {}};
        effect.show(now.pose);
        effect.lean(now.lean);
        all.push_back(now);
        assert(all.size() < 900);
    }
}

}  // namespace eyes
