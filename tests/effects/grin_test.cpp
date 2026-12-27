/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye grins, and then it means it (effects/grin.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/grin.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Grin grin;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(grin.fits(every));
    check(grin, eye);

    for (uint32_t seed = 1; seed <= 100; ++seed) {
        const float pace = 4.7f + 0.014f * seed;
        float grins = 0.0f, firm = 0.0f, nearest = 0.0f;
        for (const Moment& now : moments(grin, eye, seed, pace)) {
            // First the lower lid is up, and the upper one hardly lower. The iris stays where it is.
            if (now.lean.lower > 0.9f) {
                grins += Refresh;
                assert(now.lean.upper > 0.0f && now.lean.upper < 0.2f && now.pose.near < 0.01f);
            }
            // Then both are wide open, and it looks straight at you.
            if (now.lean.lower < -0.9f && now.lean.upper < -0.9f) firm += Refresh, assert(grins > 0.0f);
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);
            nearest   = std::max(nearest, now.pose.near);
            Pose rest = now.pose;
            rest.near = 0.0f;
            assert(rest == Pose{});  // No light, and no turn.
        }
        assert(grins > 0.6f && grins < 1.2f && firm > 1.2f && firm < 2.0f && nearest > 0.04f);
    }
    std::puts("ok");
}
