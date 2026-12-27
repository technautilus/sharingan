/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/farsight.h"
#include "effect_check.h"

using namespace eyes;

namespace {

// The iris comes nearer in two pulls with a rest between them, never further than it may, and goes back in one way.
void way()
{
    Farsight farsight;
    for (const feel::Power& power : feel::Powers) {
        float longest = 0.0f, nearest = 0.0f;
        for (uint32_t seed = 1; seed <= 200; ++seed) {
            const Shown shown = show(farsight, eye_of(kinds::Tomoe), seed, power.pace);
            float near        = 0.0f;
            int pulls         = 0;
            bool moves        = false;
            for (const Pose& pose : shown.poses) {
                const float pull = pose.near - near;
                if (pull > 0.004f && !moves) ++pulls;
                moves = pull > 0.004f || (moves && pull > 0.0005f);
                near  = pose.near;
                assert(near >= 0.0f && near <= 0.19f && pose.tight >= 0.0f && pose.tight <= 0.13f);
                nearest   = std::max(nearest, near);
                Pose rest = pose;
                rest.near = rest.tight = 0.0f;
                assert(rest == Pose{});  // It changes nothing else.
            }
            assert(pulls == 2);
            longest = std::max(longest, shown.took());
        }
        std::printf("farsight at pace %.1f: at most %.2f s, %.3f nearer\n", power.pace, longest, nearest);
    }
}

}  // namespace

int main()
{
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan}) {
        Farsight farsight;
        check(farsight, eye_of(kind));
    }
    way();
    std::printf("the far sight is right\n");
}
