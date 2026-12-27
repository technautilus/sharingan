/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/strike.h"
#include "effect_check.h"

using namespace eyes;

// First the coil: the eye goes back, further with each picture. Then the strike: within a few pictures it is nearer
// than it was, and from then on it only sinks back. The slower the eye, the later the strike.
int main()
{
    Strike strike;
    for (const EyeDesign& eye : designs()) assert(strike.fits(eye));
    check(strike, eye_of(kinds::Tomoe));
    check(strike, eye_of(kinds::Eternal));
    float before = 0.0f;
    for (const float pace : {5.6f, 4.6f, 3.8f}) {
        float soonest = 100.0f;
        for (uint32_t seed = 1; seed <= 200; ++seed) {
            const Shown shown = show(strike, eye_of(kinds::Tomoe), seed, pace);
            const int count   = int(shown.poses.size());
            int most = 0, turn = 1;
            while (turn < count && shown.poses[turn].near < shown.poses[turn - 1].near) ++turn;
            assert(turn > 10 && turn < count && shown.poses[turn - 1].near < -0.06f);
            for (int i = 0; i < count; ++i) {
                Pose pose = shown.poses[i];
                if (pose.near > shown.poses[most].near) most = i;
                // What the drawing can still show truly, with what the stare adds.
                assert(std::fabs(pose.tight) < 0.2f);
                pose.near = pose.tight = 0.0f;
                assert(pose == Pose{});  // It changes nothing else.
            }
            // The lids close in while it coils, and are wide open with the strike.
            assert(shown.leans[turn - 1].upper > 0.10f && shown.leans[turn - 1].lower > 0.12f);
            assert(shown.leans[turn + 4].upper < -0.5f && shown.leans[turn + 4].lower < -0.5f);
            for (const Lean& lean : shown.leans) assert(lean.look_x == 0.0f && lean.look_y == 0.0f);
            assert(shown.poses[turn + 4].near > 0.08f && shown.poses[most].near < 0.16f);
            for (int i = most + 1; i < count; ++i) assert(shown.poses[i].near <= shown.poses[i - 1].near);
            soonest = std::min(soonest, turn * Refresh);
        }
        std::printf("strike at pace %.1f: it comes after %.2f s\n", pace, soonest);
        assert(soonest > before);
        before = soonest;
    }
    // Cut short in the coil, no strike comes.
    const Shown cut = show(strike, eye_of(kinds::Tomoe), 3, 3.8f, 0.5f);
    for (const Pose& pose : cut.poses) assert(pose.near <= 0.0f);
    assert(cut.took() < 1.0f);
    std::puts("ok");
}
