/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The chakra that wells up (effects/chakra_surge.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/chakra_surge.h"
#include "effect_check.h"

using namespace eyes;

int main()
{
    ChakraSurge surge;
    const EyeDesign& eye = eye_of(Level::Tomoe);
    for (const EyeDesign& every : designs()) assert(surge.fits(every));
    check(surge, eye);

    const float full  = effects::chakra_surge.tracks[0].outs[0].times;
    float first_least = 1.0f, first_most = 0.0f;  // How far the first wave goes, as a part of all of it.
    float soonest = 100.0f, latest = 0.0f;        // When the last wave is there, in seconds.
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(surge, eye, seed, 5.0f);
        const int count   = int(shown.poses.size());
        int top           = 0;  // The picture in which the iris is nearest.
        for (int i = 0; i < count; ++i) {
            const Pose& pose = shown.poses[i];
            assert(pose.near >= 0.0f && pose.near <= full + 1e-5f);
            assert(pose.glow >= 0.0f && pose.glow <= 1.0f);
            if (pose.near > shown.poses[top].near + 1e-5f) top = i;
        }
        // Up to there it only rises, and so does the light: nothing flickers. After it both only sink.
        for (int i = 1; i < count; ++i) {
            const Pose &before = shown.poses[i - 1], &now = shown.poses[i];
            if (i <= top) assert(now.near >= before.near - 1e-5f && now.glow >= before.glow - 1e-5f);
            if (now.near < before.near - 1e-4f) assert(i > top);
        }
        // Three waves: three times it begins to rise faster again, after it had slowed down.
        int waves   = 0;
        bool slows  = true;
        float speed = 0.0f;
        for (int i = 0; i <= top; ++i) {
            const float rise = shown.poses[i].near - (i > 0 ? shown.poses[i - 1].near : 0.0f);
            if (slows && rise > speed + 0.005f * full) ++waves, slows = false;
            if (rise < speed) slows = true;
            speed = rise;
        }
        assert(waves == 3);
        const float first = shown.poses[int(0.45f / Refresh)].near / full;
        first_least       = std::min(first_least, first);
        first_most        = std::max(first_most, first);
        int there         = 0;
        while (shown.poses[there].near < 0.95f * full) ++there;
        soonest = std::min(soonest, there * Refresh);
        latest  = std::max(latest, there * Refresh);
    }
    std::printf(
        "chakra_surge: the first wave goes %.2f to %.2f of the way, and the last is there after %.2f to %.2f s\n",
        first_least, first_most, soonest, latest);
    assert(first_most - first_least > 0.1f && latest - soonest > 0.1f);  // Seldom twice the same.
    std::puts("ok");
}
