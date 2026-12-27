/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye blinks, laughs with shut lids and grins (effects/cheer.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/cheer.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Cheer gesture;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gesture.fits(every));
    check(gesture, eye);

    for (uint32_t seed = 1; seed <= 20; ++seed) {
        int shuts    = 0;
        bool shut    = false;
        float laughs = 0.0f, grins = 0.0f, last = 0.0f;
        for (const Moment& now : moments(gesture, eye, seed, 5.0f)) {
            // Only the lids move, and there is no light.
            assert(now.pose.near == 0.0f && now.pose.glow == 0.0f && now.pose.tight == 0.0f && now.pose.turn == 0.0f);
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f && now.lean.slant == 0.0f);
            assert(now.lean.smile >= -0.001f && now.lean.upper >= -0.001f);
            const bool is = now.lean.upper > 0.9f;
            shuts += is && !shut, shut = is;
            // The first blink is an ordinary one: no smile yet. The second is the laugh, in a whole smile.
            if (is && shuts == 1) assert(now.lean.smile < 0.1f);
            if (is && now.lean.smile > 0.9f) laughs += Refresh;
            if (now.lean.upper < 0.1f && now.lean.smile > 0.9f) grins += Refresh;
            last = now.at;
        }
        assert(shuts == 2 && laughs > 0.35f && laughs < 0.7f && grins > 0.7f && last < 3.5f);
    }
    std::puts("ok");
}
