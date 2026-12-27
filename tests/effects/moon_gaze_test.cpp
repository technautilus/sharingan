/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// It looks up at the moon (effects/moon_gaze.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/moon_gaze.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    MoonGaze gaze;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gaze.fits(every));
    check(gaze, eye);

    float shortest = 100.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float up = 0.0f, still = 0.0f;
        Lean last{};
        for (const Moment& now : moments(gaze, eye, seed, 2.6f)) {
            assert(now.pose == Pose{});  // The iris stays as it is, and there is no light.
            // Only the look moves: up, and always to the same side. No lid sinks and no face comes.
            assert(now.lean.look_y <= 0.0f && now.lean.look_x >= 0.0f && now.lean.look_x < 0.5f);
            assert(now.lean.upper == 0.0f && now.lean.lower == 0.0f && now.lean.smile == 0.0f &&
                   now.lean.slant == 0.0f);
            if (now.lean.look_y < -0.85f) up += Refresh;
            if (std::fabs(now.lean.look_y - last.look_y) < 0.001f) still += Refresh;
            assert(now.at < 0.2f || now.at > 3.8f || now.lean.look_y < -0.85f);  // It is there at once.
            last = now.lean;
        }
        assert(still > 0.85f * up);  // And does not move there.
        shortest = std::min(shortest, up), longest = std::max(longest, up);
    }
    std::printf("it looks up for %.1f to %.1f s\n", shortest, longest);
    assert(shortest > 3.7f && longest < 5.5f && longest > shortest + 0.8f);
    // Cut short, it is back at once.
    assert(show(gaze, eye, 3, 2.6f, 1.0f).took() < 1.3f);
    std::puts("ok");
}
