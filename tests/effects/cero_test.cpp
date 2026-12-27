/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/cero.h"
#include "effect_check.h"

using namespace eyes;

int main()
{
    // What its description says: the shot comes at a time that the dice pick, and the light waits for the latest one.
    constexpr const play::Key& Shot  = effects::cero.tracks[0].keys[1];
    constexpr const play::Key& Light = effects::cero.tracks[1].keys[0];
    constexpr const play::Key& Out   = effects::cero.tracks[1].keys[1];
    static_assert(Out.at.times > Shot.at.varies.to && Shot.to.of.from > Light.to.of.to);

    Cero cero;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    check(cero, eye);
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(cero, eye, seed, 5.0f);
        // Before the shot the iris only draws in, and the light only grows.
        const int calm = int(Shot.at.varies.from / Refresh) - 1;
        float light = 0.0f, nearest = 0.0f, brightest = 0.0f;
        for (int i = 0; i < int(shown.poses.size()); ++i) {
            const Pose& pose = shown.poses[i];
            if (i < calm) assert(pose.near <= 0.0f && pose.glow >= light && pose.glow <= Light.to.of.to);
            light     = pose.glow;
            nearest   = std::max(nearest, pose.near);
            brightest = std::max(brightest, pose.glow);
            assert(std::fabs(pose.tight) <= 0.2f && pose.glow <= 1.0f);  // Where the drawing has its pattern right.
            Pose rest = pose;
            rest.near = rest.tight = rest.glow = 0.0f;
            assert(rest == Pose{});  // It changes nothing else.
        }
        assert(nearest > 0.05f && brightest > 0.85f);
        assert(std::fabs(shown.poses.back().near) * Radius * feel::Size < 0.2f && shown.poses.back().glow < 0.04f);
    }
    // Cut short while the light gathers, it is out within half a second.
    const Shown cut = show(cero, eye, 5, 5.0f, 1.0f);
    assert(cut.took() < 1.0f + 0.5f);
    std::puts("ok");
}
