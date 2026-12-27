/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye grins with lowered lids, and is in no hurry (effects/smirk.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/smirk.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Smirk smirk;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(smirk.fits(every));
    check(smirk, eye);

    float shortest = 100.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float held = 0.0f;
        for (const Moment& now : moments(smirk, eye, seed, 4.7f + 0.014f * seed)) {
            // Lids and nothing else. The look stays on you.
            assert(now.pose == Pose{});
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);
            if (now.lean.smile > 0.8f) {
                held += Refresh;
                assert(now.lean.upper > 0.1f && now.lean.slant > 0.5f);  // Under a low lid, and not friendly.
            }
            assert(now.lean.slant >= 0.0f && now.lean.upper >= 0.0f);
        }
        shortest = std::min(shortest, held), longest = std::max(longest, held);
    }
    assert(shortest > 1.4f && longest < 3.0f && longest - shortest > 0.5f);
    std::puts("ok");
}
