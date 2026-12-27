/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye notices something up and aside, and is back (effects/sense.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/sense.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Sense sense;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(sense.fits(every));
    check(sense, eye);

    int left = 0, right = 0;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        const float pace = 2.72f + 0.0096f * seed;
        float away = 0.0f, wide = 0.0f, light = 0.0f, side = 0.0f, last = 0.0f;
        for (const Moment& now : moments(sense, eye, seed, pace)) {
            if (std::fabs(now.lean.look_x) > 0.8f) {
                // It goes to one side and stays there, above the level, and the lids are never wider than at rest.
                assert(side == 0.0f || side * now.lean.look_x > 0.0f);
                assert(now.lean.upper >= 0.0f && now.pose.near == 0.0f && now.pose.glow == 0.0f);
                side = now.lean.look_x, away += Refresh, last = now.at;
                if (away > 0.05f) assert(now.lean.look_y < -0.25f && now.lean.look_y > -0.5f);
            }
            if (now.at > last + 0.2f) assert(std::fabs(now.lean.look_x) < 0.01f);  // Back on you, once and for all.
            // The light only comes when it looks at you again.
            if (now.pose.glow > 0.0f) assert(away > 0.7f && std::fabs(now.lean.look_x) < 0.05f);
            wide = std::min(wide, now.lean.upper), light = std::max(light, now.pose.glow);
            assert(now.lean.look_y <= 0.0f && now.pose.turn == 0.0f);
        }
        assert(away > 0.75f && away < 1.25f && wide < -0.5f && light > 0.5f);
        ++(side < 0.0f ? left : right);
    }
    std::printf("sense: %d times to the left, %d to the right\n", left, right);
    assert(left > 25 && right > 25);
    std::puts("ok");
}
