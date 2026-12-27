/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye beams at you, with a light in the look (effects/beam.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/beam.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Beam beam;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(beam.fits(every));
    check(beam, eye);

    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float beams = 0.0f, lightest = 0.0f, smile = 0.0f;
        for (const Moment& now : moments(beam, eye, seed, 4.7f + 0.014f * seed)) {
            if (now.lean.smile > 0.9f) {
                beams += Refresh;
                assert(now.lean.upper < -0.3f);                 // The upper lid stays high,
                assert(now.at < 0.4f || now.pose.glow > 0.4f);  // and there is light in the look for as long.
            }
            // It is glad and nothing else: no anger, no worry, no lower lid that goes down, no look aside.
            assert(now.lean.slant == 0.0f && now.lean.lower == 0.0f);
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);
            // The light goes out after the smile, and is never the whole.
            assert(now.at < 1.5f || now.lean.smile < 0.2f || now.pose.glow > 0.1f);
            smile     = std::max(smile, now.lean.smile);
            lightest  = std::max(lightest, now.pose.glow);
            Pose rest = now.pose;
            rest.glow = 0.0f;
            assert(rest == Pose{});  // The iris stays where it is.
        }
        assert(beams > 0.8f && beams < 1.3f && smile > 0.98f);
        assert(lightest > 0.5f && lightest < 0.71f);
    }
    std::puts("ok");
}
