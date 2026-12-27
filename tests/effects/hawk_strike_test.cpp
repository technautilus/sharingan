/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The cut of Mihawk: what every effect must keep, and that it is one thrust, there in a moment, without a light, and
// never twice the same.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/hawk_strike.h"
#include "effect_check.h"

using namespace eyes;

namespace {

void hawk()
{
    HawkStrike strike;
    const EyeDesign& eye = eye_of(kinds::Mangekyo);
    float least = 1.0f, most = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(strike, eye, seed, 4.6f);
        std::size_t top   = 0;
        for (std::size_t i = 0; i < shown.poses.size(); ++i) {
            Pose pose = shown.poses[i];
            assert(pose.near >= 0.0f && std::fabs(pose.tight - 0.4f * pose.near) < 1e-5f);
            if (pose.near > shown.poses[top].near) top = i;
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else: no light, no turn.
        }
        // Nine tenths of the way in seven pictures, and once it goes back it does not come again.
        const float furthest = shown.poses[top].near;
        assert(furthest > 0.15f && shown.poses[6].near > 0.9f * furthest);
        for (std::size_t i = top + 1; i < shown.poses.size(); ++i)
            assert(shown.poses[i].near <= shown.poses[i - 1].near);
        least = std::min(least, furthest), most = std::max(most, furthest);
    }
    std::printf("hawk_strike: the eye comes nearer by %.3f..%.3f\n", least, most);
    assert(most - least > 0.015f);
    assert(show(strike, eye, 5, 4.6f, 0.10f).took() < 0.10f + 0.45f);  // Cut short in the thrust, it is soon over.
}

}  // namespace

int main()
{
    HawkStrike strike;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Rinnegan}) check(strike, eye_of(kind));
    hawk();
}
