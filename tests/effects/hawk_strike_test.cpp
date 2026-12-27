/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The strike of the hawk: what every effect must keep, and that it aims in the dark, strikes in a moment and with its
// light, and is never twice the same.
#include "../../main/apps/app_eyes/effects/hawk_strike.h"
#include "effect_check.h"

using namespace eyes;

namespace {

void hawk()
{
    HawkStrike strike;
    const EyeDesign& eye = eye_of(Level::Mangekyo);
    float least = 1.0f, most = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(strike, eye, seed, 4.6f);
        float furthest = 0.0f, before = 0.0f, jump = 0.0f;
        for (Pose pose : shown.poses) {
            assert(pose.near >= 0.0f && std::fabs(pose.tight - 0.9f * pose.near) < 1e-5f && pose.tight < 0.2f);
            // While it aims there is no light, and the ball hardly moves.
            if (furthest < 0.05f && pose.near < 0.05f) assert(pose.glow == 0.0f);
            jump      = std::max(jump, pose.near - before);
            before    = pose.near;
            furthest  = std::max(furthest, pose.near);
            pose.near = pose.tight = pose.glow = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        assert(furthest > 0.10f && jump > 0.03f);  // Most of the way in two or three pictures.
        least = std::min(least, furthest), most = std::max(most, furthest);
    }
    std::printf("hawk_strike: the eye comes nearer by %.3f..%.3f\n", least, most);
    assert(most - least > 0.015f);
    assert(show(strike, eye, 5, 4.6f, 0.60f).took() < 0.60f + 0.45f);  // Cut short in the thrust, it is soon over.
}

}  // namespace

int main()
{
    HawkStrike strike;
    for (const Level level : {Level::Tomoe, Level::Mangekyo, Level::Rinnegan}) check(strike, eye_of(level));
    hawk();
}
