/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/killing_intent.h"
#include "effect_check.h"

using namespace eyes;

// Only the pattern moves: it draws together for three seconds or nearly so, in one movement, and then it lets go. The
// eye is as near and as large as it was in every picture.
int main()
{
    KillingIntent intent;
    assert(intent.fits(eye_of(kinds::Eternal)));
    check(intent, eye_of(kinds::Eternal));
    constexpr float Pace = 3.4f;
    float soonest = 100.0f, latest = 0.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 300; ++seed) {
        const Shown shown = show(intent, eye_of(kinds::Eternal), seed, Pace);
        const int count   = int(shown.poses.size());
        int most          = 0;
        for (int i = 0; i < count; ++i) {
            Pose pose = shown.poses[i];
            if (pose.tight > shown.poses[most].tight) most = i;
            pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else: not nearer, not turned, no light.
        }
        assert(shown.poses[most].tight > 0.12f && shown.poses[most].tight + feel::StareTight <= 0.2f);
        for (int i = 1; i < count; ++i)
            assert(i <= most ? shown.poses[i].tight >= shown.poses[i - 1].tight
                             : shown.poses[i].tight <= shown.poses[i - 1].tight);
        // So slowly that no picture shows a jump.
        for (int i = 1; i <= most; ++i) assert(shown.poses[i].tight - shown.poses[i - 1].tight < 0.003f);
        soonest = std::min(soonest, most * Refresh), latest = std::max(latest, most * Refresh);
        longest = std::max(longest, shown.took());
    }
    std::printf("it lets go after %.2f to %.2f s, and all is over after %.2f s at most\n", soonest, latest, longest);
    assert(soonest > 2.8f && latest < 3.8f);
    std::puts("ok");
}
