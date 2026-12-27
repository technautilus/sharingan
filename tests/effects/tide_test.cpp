/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/tide.h"
#include "effect_check.h"

using namespace eyes;

// Three swells of light and of the iris, together: each is larger than the last, and between them it falls back.
int main()
{
    Tide tide;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan})
        check(tide, eye_of(kind));
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(tide, eye_of(kinds::Eternal), seed, 2.6f);
        const auto light  = [&](int i) { return i < 0 || i >= int(shown.poses.size()) ? 0.0f : shown.poses[i].glow; };
        float last = 0.0f, low = 0.0f;
        int peaks = 0;
        for (int i = 0; i < int(shown.poses.size()); ++i) {
            Pose rest = shown.poses[i];
            assert(rest.glow >= 0.0f && rest.glow <= 1.0f && std::fabs(rest.near - 0.070f * rest.glow) < 1e-4f);
            if (light(i) > light(i - 1) && light(i) >= light(i + 1)) {
                assert(light(i) > 1.25f * last && low <= 0.6f * last);
                last = low = light(i), ++peaks;
            }
            low       = std::min(low, light(i));
            rest.glow = rest.near = 0.0f;
            assert(rest == Pose{});
        }
        assert(peaks == 3 && last > 0.85f);
    }
    std::puts("a pulse that grows, with light");
}
