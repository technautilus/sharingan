/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/recede.h"
#include "effect_check.h"

using namespace eyes;

// The iris draws back without a tremble to about half its size, stays there, and comes back. It adds no light.
int main()
{
    Recede recede;
    for (const EyeDesign& eye : designs()) assert(recede.fits(eye) == eye.white);
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    check(recede, eye);
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(recede, eye, seed, 5.0f);
        const int count   = int(shown.poses.size());
        int furthest = 0, small = 0;
        for (int i = 0; i < count; ++i) {
            Pose rest = shown.poses[i];
            if (rest.near < shown.poses[furthest].near) furthest = i;
            small += rest.near < -0.35f;
            // With what the stare has done, the drawing can still show it.
            assert(rest.near + feel::StareNear >= NearBounds.least &&
                   std::fabs(rest.tight) <= TightBounds.greatest + feel::StareTight);
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});  // It changes nothing else: no light above all.
        }
        assert(shown.poses[furthest].near < -0.40f && small * Refresh > 0.8f);
        for (int i = 1; i <= furthest; ++i) assert(shown.poses[i].near <= shown.poses[i - 1].near);
        for (int i = furthest + 1; i < count; ++i) assert(shown.poses[i].near >= shown.poses[i - 1].near);
    }
    // Cut short, it is back within half a second.
    const Shown cut = show(recede, eye, 5, 5.0f, 1.5f);
    assert(cut.took() < 1.5f + 0.6f);
    std::puts("ok");
}
