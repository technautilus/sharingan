/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/soft_beats.h"
#include "effect_check.h"

using namespace eyes;

// Two soft beats a second apart, small ones, that light nothing; and the second sinks back slowly.
int main()
{
    SoftBeats beats;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan})
        check(beats, eye_of(kind));
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(beats, eye_of(kinds::Tomoe), seed, 4.6f);
        std::vector<int> peaks;
        const auto near = [&](int i) { return i < 0 || i >= int(shown.poses.size()) ? 0.0f : shown.poses[i].near; };
        for (int i = 0; i < int(shown.poses.size()); ++i) {
            if (near(i) > near(i - 1) && near(i) >= near(i + 1)) peaks.push_back(i);
            Pose rest = shown.poses[i];
            assert(rest.near > -1e-4f && rest.near <= 0.05f && rest.tight >= -0.11f);
            // Soft: from one picture to the next it never swells by more than a pixel of the largest iris.
            assert(near(i) - near(i - 1) < 0.0075f);
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});
        }
        assert(peaks.size() == 2);
        const float apart = (peaks[1] - peaks[0]) * Refresh;
        assert(apart > 0.8f && apart < 1.3f);
        // Half a second after the second beat much of it is still there, and after the first one much less.
        assert(near(peaks[1] + 30) > 0.5f * near(peaks[1]) && near(peaks[0] + 30) < 0.4f * near(peaks[0]));
    }
    std::puts("two soft beats, and the second one lingers");
}
