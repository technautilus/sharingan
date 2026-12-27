/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// It pleases him: a small smile with narrowed eyes (effects/relish.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/relish.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Relish relish;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(relish.fits(every));
    check(relish, eye);

    float shortest = 100.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        float held = 0.0f;
        Lean last{};
        for (const Moment& now : moments(relish, eye, seed, 3.4f)) {
            assert(now.pose == Pose{});  // The iris stays as it is, and there is no light.
            // The look rests on you, and no worry or anger comes. The two lids go together, and none shuts.
            assert(now.lean.look_x == 0.0f && now.lean.look_y == 0.0f && now.lean.slant == 0.0f &&
                   now.lean.lower == 0.0f);
            assert(std::fabs(now.lean.upper - 0.26f * now.lean.smile) < 0.001f && now.lean.upper < 0.30f);
            // Slowly, both ways: in no picture by more than a thirtieth of the way.
            assert(std::fabs(now.lean.smile - last.smile) < 0.034f);
            if (now.lean.smile > 0.8f) held += Refresh;
            last = now.lean;
        }
        shortest = std::min(shortest, held), longest = std::max(longest, held);
    }
    std::printf("he smiles for %.1f to %.1f s\n", shortest, longest);
    assert(shortest > 1.0f && longest < 5.0f && longest > shortest + 0.8f);
    std::puts("ok");
}
