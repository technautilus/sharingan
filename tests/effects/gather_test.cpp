/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye opens once, slowly (effects/gather.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/gather.h"
#include "effect_check.h"

using namespace eyes;

int main()
{
    Gather gather;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gather.fits(every));
    check(gather, eye);

    // The stare before it has brought the ball a part of the way already.
    const float full = effects::gather.tracks[0].outs[0].times - feel::StareNear;
    float fastest = 0.0f, soonest = 100.0f, latest = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(gather, eye, seed, 3.0f);
        const int count   = int(shown.poses.size());
        int top           = 0;  // The picture in which the iris is nearest.
        for (int i = 0; i < count; ++i) {
            if (shown.poses[i].near > shown.poses[top].near) top = i;
            Pose rest = shown.poses[i];
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});  // It gives no light and never turns.
        }
        // One wave: up to the top it only rises, and after it, it only sinks. And no picture of it is a jump.
        for (int i = 1; i < count; ++i) {
            const float step = shown.poses[i].near - shown.poses[i - 1].near;
            assert(i <= top ? step >= -1e-6f : step <= 1e-6f);
            fastest = std::max(fastest, std::fabs(step));
        }
        assert(shown.poses[top].near > 0.88f * full && shown.poses[top].near <= full + 1e-5f);
        soonest = std::min(soonest, shown.took());
        latest  = std::max(latest, shown.took());
    }
    std::printf("gather: it takes %.2f to %.2f s, and the rim goes %.2f pixels in a picture at most\n", soonest, latest,
                fastest * Radius * feel::Size);
    assert(fastest < 0.03f * full && latest - soonest > 0.3f);
    std::puts("ok");
}
