/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The lids go cold at once, and stay so (effects/verdict.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/verdict.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Verdict verdict;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(verdict.fits(every));
    check(verdict, eye);

    const std::vector<Moment> first = moments(verdict, eye, 1, 5.6f);
    float cold                      = 0.0f;
    for (const Moment& now : first) {
        assert(now.pose == Pose{});  // Only the lids: no light, and the iris stays as it is.
        assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f && now.lean.smile == 0.0f);
        assert(now.lean.slant >= 0.0f && now.lean.upper >= 0.0f && now.lean.lower >= 0.0f);
        if (now.at > 0.2f && now.at < 1.8f) assert(now.lean.slant > 0.95f && now.lean.upper > 0.15f);
        cold += now.lean.slant > 0.9f ? Refresh : 0.0f;
    }
    assert(cold > 1.6f && cold < 2.1f);
    // He has made up his mind: it is the same each time.
    for (uint32_t seed = 2; seed <= 50; ++seed) {
        const std::vector<Moment> next = moments(verdict, eye, seed, 5.6f);
        assert(next.size() == first.size());
        for (size_t i = 0; i < next.size(); ++i) {
            assert(next[i].lean.slant == first[i].lean.slant && next[i].lean.upper == first[i].lean.upper);
            assert(next[i].lean.lower == first[i].lean.lower);
        }
    }
    std::puts("ok");
}
