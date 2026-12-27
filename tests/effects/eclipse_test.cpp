/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/eclipse.h"
#include "effect_check.h"

using namespace eyes;

// The dark runs over the iris without a tremble until a ring is left, stays there, and goes back. The eye does not move.
int main()
{
    Eclipse eclipse;
    for (const EyeDesign& eye : designs()) assert(eclipse.fits(eye) == eye.white);
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    check(eclipse, eye);
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(eclipse, eye, seed, 5.0f);
        const int count   = int(shown.poses.size());
        int furthest = 0, dark = 0;
        for (int i = 0; i < count; ++i) {
            Pose rest = shown.poses[i];
            if (rest.dark > shown.poses[furthest].dark) furthest = i;
            dark += rest.dark > 0.7f;
            rest.dark = 0.0f;
            assert(rest == Pose{});  // It changes nothing else: no light above all.
        }
        assert(shown.poses[furthest].dark > 0.74f && shown.poses[furthest].dark < 0.80f && dark * Refresh > 0.8f);
        for (int i = 1; i <= furthest; ++i) assert(shown.poses[i].dark >= shown.poses[i - 1].dark);
        for (int i = furthest + 1; i < count; ++i) assert(shown.poses[i].dark <= shown.poses[i - 1].dark);
    }
    // Cut short, it is back within half a second.
    const Shown cut = show(eclipse, eye, 5, 5.0f, 1.5f);
    assert(cut.took() < 1.5f + 0.6f);
    std::puts("ok");
}
