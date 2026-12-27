/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The wobble of an eye that was poked: what every effect must keep, and that it gives way, bulges, and does both again,
// each time less.
#include "../../main/apps/app_eyes/effects/boing.h"
#include "effect_check.h"

using namespace eyes;

namespace {

void wobble()
{
    Boing boing;
    const EyeDesign& eye = eye_of(Level::Tomoe);
    float least = 1.0f, most = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(boing, eye, seed, 4.6f);
        // Its swings: the furthest that the ball goes, away and nearer, before it comes back through its rest.
        std::vector<float> swings;
        for (Pose pose : shown.poses) {
            assert(std::fabs(pose.tight + 1.3f * pose.near) < 1e-5f && std::fabs(pose.tight) < 0.2f);
            if (swings.empty() || (pose.near > 0.0f) != (swings.back() > 0.0f)) swings.push_back(0.0f);
            if (std::fabs(pose.near) > std::fabs(swings.back())) swings.back() = pose.near;
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        // In, out, in, out: each less than the one before, and the first and the last of them can be seen.
        assert(swings.size() == 4 && swings[0] < -0.05f && swings[3] > 0.01f);
        for (int i = 1; i < 4; ++i) assert(std::fabs(swings[i]) < 0.9f * std::fabs(swings[i - 1]));
        least = std::min(least, -swings[0]), most = std::max(most, -swings[0]);
    }
    std::printf("boing: the iris gives way by %.3f..%.3f\n", least, most);
    assert(most - least > 0.015f);  // No two pokes are the same.
    // Cut short in the first swing it is still within a moment.
    assert(show(boing, eye, 5, 4.6f, 0.08f).took() < 0.08f + 0.35f);
}

}  // namespace

int main()
{
    Boing boing;
    for (const Level level : {Level::Tomoe, Level::Mangekyo, Level::Rinnegan}) check(boing, eye_of(level));
    wobble();
}
