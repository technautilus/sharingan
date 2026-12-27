/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// She looks down, and then she smiles a little (effects/shy_smile.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/shy_smile.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    ShySmile shy;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(shy.fits(every));
    check(shy, eye);

    for (uint32_t seed = 1; seed <= 300; ++seed) {
        float down = 0.0f, worried = 0.0f, smiles = 0.0f, worried_last = 0.0f, smiles_first = 0.0f;
        for (const Moment& now : moments(shy, eye, seed, 5.6f)) {
            assert(now.pose == Pose{});  // Only the lids and the look: no thump, and no light.
            assert(now.lean.look_x == 0.0f && now.lean.look_y >= 0.0f && now.lean.look_y < 0.95f);
            assert(now.lean.slant <= 0.0f && now.lean.upper < 0.30f);
            down += now.lean.look_y > 0.5f ? Refresh : 0.0f;
            if (now.lean.slant < -0.5f) worried += Refresh, worried_last = now.at;
            if (now.lean.smile > 0.2f) {
                if (smiles_first == 0.0f) smiles_first = now.at;
                // She looks at you when she smiles, and the worry has gone.
                assert(now.lean.look_y < 0.12f && now.lean.slant > -0.15f);
            }
            smiles += now.lean.smile > 0.7f ? Refresh : 0.0f;
        }
        assert(down > 1.0f && down < 2.0f && worried > 1.0f && worried < 2.0f);
        assert(smiles > 1.2f && smiles < 2.5f && smiles_first > worried_last);
    }
    // Cut short while she looks down, no smile comes.
    for (const Lean& lean : show(shy, eye, 3, 5.6f, 0.6f).leans) assert(lean.smile == 0.0f);
    std::puts("ok");
}
