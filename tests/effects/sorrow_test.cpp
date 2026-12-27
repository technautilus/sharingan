/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The upper lid sinks and slants, and nothing else moves (effects/sorrow.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/sorrow.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Sorrow sorrow;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(sorrow.fits(every));
    check(sorrow, eye);

    float shortest = 100.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float held = 0.0f, before = 0.0f, fastest = 0.0f;
        for (const Moment& now : moments(sorrow, eye, seed, 4.7f + 0.014f * seed)) {
            assert(now.pose == Pose{});
            assert(now.lean.lower == 0.0f && now.lean.smile == 0.0f);
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);
            // Sad, and never angry; the lid never shuts for it.
            assert(now.lean.slant <= 0.0f && now.lean.upper >= 0.0f && now.lean.upper < 0.31f);
            if (now.lean.slant < -0.9f) held += Refresh;
            fastest = std::max(fastest, std::fabs(now.lean.slant - before) / Refresh);
            before  = now.lean.slant;
        }
        assert(fastest < 1.2f);  // Slowly, down and up.
        shortest = std::min(shortest, held), longest = std::max(longest, held);
    }
    assert(shortest > 0.8f && longest < 2.8f && longest - shortest > 0.5f);
    std::puts("ok");
}
