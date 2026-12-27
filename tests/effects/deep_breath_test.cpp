/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The lid sinks and rises like one deep breath (effects/deep_breath.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/deep_breath.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    DeepBreath gesture;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gesture.fits(every));
    check(gesture, eye);

    for (uint32_t seed = 1; seed <= 20; ++seed) {
        float sinks = 0.0f, rises = 0.0f, draws = 0.0f, before = 0.0f, last = 0.0f;
        for (const Moment& now : moments(gesture, eye, seed, 5.0f)) {
            assert(now.pose.near == 0.0f && now.pose.glow == 0.0f && now.pose.turn == 0.0f);
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f && now.lean.slant == 0.0f &&
                   now.lean.smile == 0.0f);
            // Nothing is fast: no picture moves the lid by more than a thirtieth of the way.
            assert(std::fabs(now.lean.upper - before) < 0.033f);
            before = now.lean.upper, last = now.at;
            if (before > sinks) sinks = before, assert(now.at < 2.5f);
            rises = std::min(rises, before), draws = std::max(draws, now.pose.tight);
        }
        // It never shuts, and it rises above its rest.
        assert(sinks > 0.44f && sinks < 0.5f && rises < -0.18f && rises > -0.3f && draws > 0.07f && draws < 0.09f);
        assert(last > 5.0f && last < 9.0f);
    }
    std::puts("ok");
}
