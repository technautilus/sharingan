/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye looks you over, and then the iris draws together (effects/appraise.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/appraise.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Appraise appraise;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(appraise.fits(every));
    check(appraise, eye);

    int left_first = 0;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float above = 0.0f, below = 0.0f, tight = 0.0f, last = 0.0f;
        bool left = false;
        for (const Moment& now : moments(appraise, eye, seed, 4.7f + 0.014f * seed)) {
            // The lids do nothing.
            assert(now.lean.upper == 0.0f && now.lean.lower == 0.0f && now.lean.smile == 0.0f &&
                   now.lean.slant == 0.0f);
            if (now.lean.look_y < -0.6f) above += Refresh, left = now.lean.look_x < 0.0f;
            if (now.lean.look_y > 0.6f) {
                below += Refresh;
                assert((now.lean.look_x > 0.0f) == left);  // On the other side.
                assert(above > 0.6f);                      // And after the point above.
            }
            // While the look goes, the iris does not change. Then it is on you, and the iris draws together.
            assert(now.at > 1.8f || now.pose.tight == 0.0f);
            assert(now.at < 1.8f || std::fabs(now.lean.look_x) + std::fabs(now.lean.look_y) < 0.02f);
            tight      = std::max(tight, now.pose.tight);
            last       = now.pose.tight;
            Pose rest  = now.pose;
            rest.tight = 0.0f;
            assert(rest == Pose{});
        }
        assert(std::fabs(above - below) < 0.05f);  // As long on the one as on the other.
        assert(tight > 0.09f && tight <= 0.1f && last < 0.01f);
        left_first += left;
    }
    assert(left_first > 30 && left_first < 70);  // The dice say which side comes first.
    std::puts("ok");
}
