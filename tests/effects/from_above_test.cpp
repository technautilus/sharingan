/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye that looks down at somebody who kneels (effects/from_above.h): what every effect must keep, and that the look
// and the upper lid sink together, slowly, rest there, and rise again.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/from_above.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    FromAbove from_above;
    const EyeDesign& eye = eye_of(kinds::Eternal);
    for (const EyeDesign& every : designs()) assert(from_above.fits(every));
    check(from_above, eye);

    float shortest = 100.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float before = 0.0f, lowest = 0.0f, rests = 0.0f;
        for (const Moment& now : moments(from_above, eye, seed, 3.8f)) {
            const float y = now.lean.look_y;
            // The look goes down and the upper lid goes with it, and nothing else: no light, no look aside.
            assert(now.pose == Pose{});
            assert(now.lean.look_x == 0.0f && now.lean.lower == 0.0f);
            assert(now.lean.smile == 0.0f && now.lean.slant == 0.0f);
            assert(y >= 0.0f && y <= 1.0f && std::fabs(now.lean.upper - 0.30f * y) < 1e-5f);
            assert(std::fabs(y - before) < 0.025f);  // Nothing about it is sudden.
            if (y > 0.85f) rests += Refresh;
            lowest = std::max(lowest, y), before = y;
        }
        assert(lowest > 0.85f && rests > 0.3f);
        shortest = std::min(shortest, rests), longest = std::max(longest, rests);
    }
    std::printf("from_above: rests below for %.1f..%.1f s\n", shortest, longest);
    assert(longest - shortest > 0.4f);
}
