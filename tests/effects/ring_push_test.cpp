/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/ring_push.h"
#include "effect_check.h"

using namespace eyes;

// The rings draw together slowly and stay where they are; then they are pushed out fast, by much more, and come
// back. Only the last eyes do it, with or without shapes in their rings.
int main()
{
    RingPush push;
    const EyeDesign& eye = eye_of(Level::Rinnegan, false);
    assert(push.fits(eye) && push.fits(eye_of(Level::Rinnegan)) && !push.fits(eye_of(Level::Tomoe)));
    assert(!push.fits(eye_of(Level::Mangekyo)) && !push.fits(eye_of(Level::Eternal)));
    check(push, eye);
    float least = 1.0f, most = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(push, eye, seed, 3.2f);
        float tight = 0.0f, near = 0.0f;
        int gathered = -1, pushed = -1;
        for (int i = 0; i < int(shown.poses.size()); ++i) {
            Pose pose = shown.poses[i];
            if (pose.tight > tight) tight = pose.tight, gathered = i;
            if (pose.near > near) near = pose.near, pushed = i;
            // While they draw together the ball stays where it is, and it never goes back behind its place. The rings
            // let go so fast that they swing a hair's breadth past theirs.
            if (i * Refresh < 0.95f * RingPush::GatherFrom * RingPush::GatherTime) assert(pose.near == 0.0f && pose.tight > 0.0f);
            assert(pose.near > -1e-4f && pose.tight > -0.005f);
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        // On top of what the stare does to the ball.
        assert(tight > 0.85f * (RingPush::GatherTight - feel::StareTight) && tight <= RingPush::GatherTight - feel::StareTight);
        assert(near > 0.9f * (RingPush::PushFrom * RingPush::PushNear - feel::StareNear));
        assert(near <= RingPush::PushNear - feel::StareNear && gathered < pushed);
        assert(pushed * Refresh < RingPush::GatherTime * RingPush::GatherTo + RingPush::PushHeld + 2.0f * Refresh);
        assert(std::fabs(shown.poses.back().near) < 2.0f * RingPush::Gone && std::fabs(shown.poses.back().tight) < 2.0f * RingPush::Gone);
        least = std::min(least, near), most = std::max(most, near);
    }
    std::printf("ring_push: the ball comes %.3f..%.3f nearer than in the stare\n", least, most);
    assert(most - least > 0.015f);
    std::puts("ok");
}
