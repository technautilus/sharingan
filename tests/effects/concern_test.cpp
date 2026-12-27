/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Somebody is on her mind, and all is well (effects/concern.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/concern.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Concern concern;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(concern.fits(every));
    check(concern, eye);

    int left = 0, right = 0;
    for (uint32_t seed = 1; seed <= 300; ++seed) {
        float aside = 0.0f, worried = 0.0f, smiles = 0.0f, side = 0.0f;
        for (const Moment& now : moments(concern, eye, seed, 5.6f)) {
            assert(now.pose == Pose{});  // The iris stays as it is: no thump, and no light.
            assert(now.lean.look_y == 0.0f && std::fabs(now.lean.look_x) < 0.9f && now.lean.slant <= 0.0f);
            if (std::fabs(now.lean.look_x) > 0.5f) {
                aside += Refresh, side = now.lean.look_x;
                // While she looks there she does not smile, and the lids are soon worried and wide.
                assert(now.lean.smile == 0.0f);
                if (now.at > 0.35f) assert(now.lean.slant < -0.7f && now.lean.upper < -0.5f);
            }
            // She smiles only when the look is back and the worry has gone.
            if (now.lean.smile > 0.2f) assert(std::fabs(now.lean.look_x) < 0.01f && now.lean.slant > -0.15f);
            worried += now.lean.slant < -0.7f ? Refresh : 0.0f;
            smiles += now.lean.smile > 0.7f ? Refresh : 0.0f;
        }
        (side < 0.0f ? left : right) += 1;
        assert(aside > 0.9f && aside < 1.4f && worried > 0.9f && smiles > 0.7f && smiles < 1.6f);
    }
    assert(left > 100 && right > 100);
    // Cut short while she looks aside, no smile comes.
    for (const Lean& lean : show(concern, eye, 3, 5.6f, 0.4f).leans) assert(lean.smile == 0.0f);
    std::puts("ok");
}
