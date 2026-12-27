/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye hurts: the lids press twice, the second time harder (effects/pang.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/pang.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Pang pang;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(pang.fits(every));
    check(pang, eye);

    for (uint32_t seed = 1; seed <= 300; ++seed) {
        float before = 0.0f, between = 1.0f, most = 0.0f, most_at = 0.0f, pressed = 0.0f, tight = 0.0f;
        for (const Moment& now : moments(pang, eye, seed, 5.6f)) {
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);
            assert(now.lean.smile == 0.0f && now.lean.slant == 0.0f);  // He is calm: his lids have no face.
            assert(now.pose.glow == 0.0f && now.pose.turn == 0.0f);
            if (now.at < 0.8f) before = std::max(before, now.lean.upper);
            if (now.at > 0.5f && now.at < 1.2f) between = std::min(between, now.lean.upper);
            if (now.lean.upper > most) most = now.lean.upper, most_at = now.at;
            pressed += now.lean.upper > 0.7f ? Refresh : 0.0f;
            tight = std::max(tight, now.pose.tight);
        }
        assert(before > 0.25f && before < 0.45f && between < 0.2f);
        assert(most > 0.78f && most < 0.95f && most_at > 1.0f);  // It never shuts wholly.
        assert(pressed > 0.7f && pressed < 1.6f && tight > 0.08f && tight < 0.13f);
    }
    std::puts("ok");
}
