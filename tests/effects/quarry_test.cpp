/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye that follows something in a crowd (effects/quarry.h): what every effect must keep, and that the look is there
// with one jump, goes slowly to the other side without ever turning back, and is on you again with one jump.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/quarry.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Quarry quarry;
    const EyeDesign& eye = eye_of(kinds::Mangekyo);
    for (const EyeDesign& every : designs()) assert(quarry.fits(every));
    check(quarry, eye);

    int right = 0;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float first = 0.0f, last = 0.0f, before = 0.0f, follows = 0.0f, fastest = 0.0f;
        for (const Moment& now : moments(quarry, eye, seed, 4.6f)) {
            const float x = now.lean.look_x, step = std::fabs(x - before);
            // It narrows its lids and looks aside, and nothing else: no light, no thrust, no look up or down.
            assert(now.pose == Pose{});
            assert(now.lean.look_y == 0.0f && now.lean.smile == 0.0f && now.lean.slant == 0.0f);
            assert(now.lean.upper >= 0.0f && now.lean.upper < 0.18f && now.lean.lower >= 0.0f);
            if (now.at < 0.40f) assert(x == 0.0f);  // The lids are first.
            if (now.at > 0.75f && now.at < 0.90f) first = x;
            if (now.at > 1.0f && now.at < 2.9f) {
                assert(step < 0.02f);                                              // It follows slowly,
                assert(first > 0.0f ? x <= before + 1e-6f : x >= before - 1e-6f);  // and one way only,
                assert(now.lean.upper > 0.12f);                                    // with narrowed lids.
                follows += Refresh, last = x;
            }
            if (now.at < 0.9f || now.at > 2.9f) fastest = std::max(fastest, step);
            before = x;
        }
        assert(std::fabs(first) > 0.45f && std::fabs(first) < 0.76f);
        assert(first * last < 0.0f && std::fabs(last) > 0.2f);  // It has gone over to the other side.
        assert(fastest > 0.10f && follows > 1.8f);
        right += first > 0.0f;
    }
    std::printf("quarry: %d of 100 begin at the right\n", right);
    assert(right > 30 && right < 70);
}
