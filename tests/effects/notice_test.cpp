/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye looks up and aside at something, and is back (effects/notice.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/notice.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Notice gesture;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gesture.fits(every));
    check(gesture, eye);

    int left = 0, right = 0;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        const float pace = 2.72f + 0.0096f * seed;
        float away = 0.0f, side = 0.0f, last = 0.0f, narrow = 0.0f;
        for (const Moment& now : moments(gesture, eye, seed, pace)) {
            assert(now.pose.near == 0.0f && now.pose.glow == 0.0f && now.pose.tight == 0.0f && now.pose.turn == 0.0f);
            assert(now.lean.smile == 0.0f && now.lean.slant == 0.0f && now.lean.look_y <= 0.0f);
            if (std::fabs(now.lean.look_x) > 0.8f) {
                // One side only, above the level.
                assert(side == 0.0f || side * now.lean.look_x > 0.0f);
                side = now.lean.look_x, away += Refresh, last = now.at;
                if (away > 0.05f) assert(now.lean.look_y < -0.25f && now.lean.look_y > -0.5f);
            }
            if (now.at > last + 0.2f) assert(std::fabs(now.lean.look_x) < 0.01f);  // Back on you, once and for all.
            // The lids are narrower by a fifth, and never wider than at rest.
            assert(now.lean.upper > -0.001f && now.lean.upper < 0.21f);
            narrow = std::max(narrow, now.lean.upper);
        }
        assert(away > 0.75f && away < 1.25f && narrow > 0.19f);
        ++(side < 0.0f ? left : right);
    }
    std::printf("notice: %d times to the left, %d to the right\n", left, right);
    assert(left > 25 && right > 25);
    std::puts("ok");
}
