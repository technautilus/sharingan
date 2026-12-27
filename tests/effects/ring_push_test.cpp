/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/ring_push.h"
#include "effect_check.h"

using namespace eyes;

// What the description of the push says: its rings draw together and let go, and with that they are pushed out.
constexpr const play::Track &Together = effects::ring_push.tracks[0], &Out = effects::ring_push.tracks[1];
constexpr float GatherTight = Together.keys[0].to.times;          // They draw together so much,
constexpr float GatherTime  = Together.keys[1].at.times;          // for so long,
constexpr float GatherFrom  = Together.keys[1].at.varies.from;    // a little less
constexpr float GatherTo    = Together.keys[1].at.varies.to;      // or more.
constexpr float PushNear    = Out.keys[0].to.times;               // They are pushed out so much,
constexpr float PushFrom    = Out.keys[0].to.of.from;             // or this part of it at least,
constexpr float PushHeld    = Out.keys[0].held;                   // for so long,
constexpr float Gone        = std::max(Together.gone, Out.gone);  // and then nothing.

// The rings draw together slowly and stay where they are; then they are pushed out fast, by much more, and come
// back. Only the last eyes do it, with or without shapes in their rings.
int main()
{
    RingPush push;
    const EyeDesign& eye = eye_of(kinds::Rinnegan, false);
    assert(push.fits(eye) && push.fits(eye_of(kinds::Rinnegan)) && !push.fits(eye_of(kinds::Tomoe)));
    assert(!push.fits(eye_of(kinds::Mangekyo)) && !push.fits(eye_of(kinds::Eternal)));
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
            if (i * Refresh < 0.95f * GatherFrom * GatherTime) assert(pose.near == 0.0f && pose.tight > 0.0f);
            assert(pose.near > -1e-4f && pose.tight > -0.005f);
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        // On top of what the stare does to the ball.
        assert(tight > 0.85f * (GatherTight - feel::StareTight) && tight <= GatherTight - feel::StareTight);
        assert(near > 0.9f * (PushFrom * PushNear - feel::StareNear));
        assert(near <= PushNear - feel::StareNear && gathered < pushed);
        assert(pushed * Refresh < GatherTime * GatherTo + PushHeld + 2.0f * Refresh);
        assert(std::fabs(shown.poses.back().near) < 2.0f * Gone && std::fabs(shown.poses.back().tight) < 2.0f * Gone);
        least = std::min(least, near), most = std::max(most, near);
    }
    std::printf("ring_push: the ball comes %.3f..%.3f nearer than in the stare\n", least, most);
    assert(most - least > 0.015f);
    std::puts("ok");
}
