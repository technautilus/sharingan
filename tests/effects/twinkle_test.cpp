// SPDX-License-Identifier: MIT
#undef NDEBUG  // Keep the checks in release builds.
#include "../../main/apps/app_eyes/effects/twinkle.h"
#include "effect_check.h"

using namespace eyes;

int main()
{
    Twinkle twinkle;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Rinnegan}) check(twinkle, eye_of(kind));

    const EyeDesign& eye = eye_of(kinds::Mangekyo);
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        const Shown shown = show(twinkle, eye, seed, 4.6f);
        float first = 0.0f, second = 0.0f;
        int peaks = 0;
        bool lit  = false;
        for (Pose pose : shown.poses) {
            assert(pose.glow >= 0.0f && pose.glow <= 1.0f);
            if (!lit && pose.glow > 0.30f) {
                lit = true;
                ++peaks;
            }
            if (pose.glow < 0.10f) lit = false;
            float& peak = peaks < 2 ? first : second;
            peak        = std::max(peak, pose.glow);
            assert(std::fabs(pose.near - 0.055f * pose.glow) < 1e-5f);
            assert(std::fabs(pose.tight + 0.14f * pose.glow) < 1e-5f);
            pose.near = pose.tight = pose.glow = 0.0f;
            assert(pose == Pose{});
        }
        assert(peaks == 2 && first > 0.38f && first < 0.60f && second > 0.88f);
        assert(shown.poses.back().glow < 0.01f);
    }
    // A touch in the gap cancels the second glint.
    const Shown cut = show(twinkle, eye, 5, 4.6f, 0.32f);
    for (const Pose& pose : cut.poses) assert(pose.glow < 0.60f);
}
