/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/killing_intent.h"
#include "effect_check.h"

using namespace eyes;

// The lids close in and the pattern draws together, in one movement and so slowly that no picture shows a jump. They
// stand, and then they let go. The look stays where it is, and the eye is as near and as large as it was in every
// picture.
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
        const auto upper = [&](int i) { return shown.leans[i].upper; };
        assert(upper(most) > 0.27f && upper(most) < 0.33f && shown.leans[most].lower > 0.8f);
        for (int i = 1; i <= most; ++i) assert(upper(i) >= upper(i - 1) && upper(i) - upper(i - 1) < 0.004f);
        // They have come nearly all of the way after three seconds, and stand.
        assert(upper(int(3.0f / Refresh)) > 0.85f * upper(most) && upper(most) - upper(most - 15) < 0.006f);
        for (const Lean& lean : shown.leans) assert(lean.look_x == 0.0f && lean.look_y == 0.0f);
        soonest = std::min(soonest, most * Refresh), latest = std::max(latest, most * Refresh);
        longest = std::max(longest, shown.took());
    }
    std::printf("it lets go after %.2f to %.2f s, and all is over after %.2f s at most\n", soonest, latest, longest);
    assert(soonest > 3.8f && latest < 4.2f);
    std::puts("ok");
}
