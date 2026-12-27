/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// He has noticed something about you: the eye narrows and draws together (effects/discern.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/discern.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Discern discern;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(discern.fits(every));
    check(discern, eye);

    for (uint32_t seed = 1; seed <= 300; ++seed) {
        float narrow = 0.0f, most = 0.0f, most_at = 0.0f;
        for (const Moment& now : moments(discern, eye, seed, 5.6f)) {
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);          // The look does not leave you.
            assert(now.lean.smile == 0.0f && now.lean.slant == 0.0f);            // There is no anger in it,
            assert(now.pose.glow == 0.0f && now.pose.turn == 0.0f);              // and no light.
            assert(now.lean.lower >= now.lean.upper && now.lean.upper < 0.25f);  // The lower lid does most of it.
            narrow += now.lean.lower > 0.7f ? Refresh : 0.0f;
            if (now.pose.tight > most) most = now.pose.tight, most_at = now.at;
        }
        assert(narrow > 1.6f && narrow < 3.2f);
        // The iris goes on drawing together for as long as he looks.
        assert(most > 0.12f && most < 0.18f && most_at > 1.8f);
    }
    std::puts("ok");
}
