/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye laughs to itself, and is back on you (effects/snicker.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/snicker.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Snicker snicker;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(snicker.fits(every));
    check(snicker, eye);

    int fewest = 100, most = 0;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        const std::vector<Moment> all = moments(snicker, eye, seed, 4.7f + 0.014f * seed);
        int shakes                    = 0;
        float aside = 0.0f, last_shake = 0.0f;
        for (std::size_t i = 1; i + 1 < all.size(); ++i) {
            const Moment& now = all[i];
            if (now.pose.near > 0.015f && now.pose.near > all[i - 1].pose.near &&
                now.pose.near >= all[i + 1].pose.near) {
                ++shakes;
                last_shake = now.at;
                assert(now.lean.smile > 0.8f || now.at > 1.4f);  // It grins while it shakes.
            }
            if (std::fabs(now.lean.look_x) > 0.4f) aside += Refresh;
            // It is small: Laugh leaps at you, and this never does.
            assert(now.pose.near < 0.052f);
            assert(now.lean.slant == 0.0f && now.lean.look_y == 0.0f && now.lean.upper >= 0.0f);
            Pose rest = now.pose;
            rest.near = 0.0f;
            assert(rest == Pose{});
        }
        fewest = std::min(fewest, shakes), most = std::max(most, shakes);
        assert(aside > 0.8f && aside < 1.2f && last_shake < 1.4f);
    }
    std::printf("snicker: %d to %d shakes\n", fewest, most);
    assert(fewest == 2 && most == 4);
    std::puts("ok");
}
