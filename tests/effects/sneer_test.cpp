/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The lower lid creeps up and lets go (effects/sneer.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/sneer.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Sneer gesture;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gesture.fits(every));
    check(gesture, eye);

    for (uint32_t seed = 1; seed <= 50; ++seed) {
        float up = 0.0f, most = 0.0f, before = 0.0f, last = 0.0f;
        for (const Moment& now : moments(gesture, eye, seed, 5.0f)) {
            assert(now.pose.near == 0.0f && now.pose.glow == 0.0f && now.pose.tight == 0.0f && now.pose.turn == 0.0f);
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f && now.lean.slant == 0.0f);
            // The upper lid goes a little way to meet it, and never far.
            assert(now.lean.upper < 0.13f && now.lean.upper > -0.01f);
            // It creeps: no picture brings it further than a tenth of the way.
            assert(now.lean.smile - before < 0.1f);
            before = now.lean.smile, most = std::max(most, before), last = now.at;
            if (before > 0.8f) up += Refresh;
        }
        assert(most > 0.97f && up > 0.7f && up < 1.7f && last < 3.0f);
    }
    std::puts("ok");
}
