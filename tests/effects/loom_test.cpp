/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye that comes nearer in the dark: what every effect must keep, and that it comes slowly and without a stop,
// comes near, brings no light, and is never twice the same.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/loom.h"
#include "effect_check.h"

using namespace eyes;

namespace {

void looms()
{
    Loom loom;
    const EyeDesign& eye = eye_of(kinds::Eternal);
    float soonest = 100.0f, latest = 0.0f, least = 1.0f, most = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(loom, eye, seed, 3.8f);
        std::size_t top   = 0;
        for (std::size_t i = 0; i < shown.poses.size(); ++i)
            if (shown.poses[i].near > shown.poses[top].near) top = i;
        float before = 0.0f;
        for (std::size_t i = 0; i < shown.poses.size(); ++i) {
            Pose pose = shown.poses[i];
            // Nobody sees a step: in one picture it comes nearer by less than a hundredth, and it never goes back on
            // the way.
            if (i <= top) assert(pose.near >= before && pose.near - before < 0.01f);
            before = pose.near;
            assert(std::fabs(pose.tight + pose.near * 2.0f / 3.0f) < 1e-5f);  // The rings widen with it.
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else: no light, no turn.
        }
        const float nearest = shown.poses[top].near, when = top * Refresh;
        assert(nearest > 0.20f && when > 2.0f);
        soonest = std::min(soonest, when), latest = std::max(latest, when);
        least = std::min(least, nearest), most = std::max(most, nearest);
    }
    std::printf("loom: nearer by %.3f..%.3f, after %.1f..%.1f s\n", least, most, soonest, latest);
    assert(latest - soonest > 0.5f && most - least > 0.015f);
    assert(show(loom, eye, 5, 3.8f, 2.0f).took() < 2.0f + 0.9f);  // Cut short, it is soon gone.
}

// The lids give way as the ball comes nearer, both by the same part, and never close. Afterwards they are where they
// were.
void lids()
{
    static_assert(Loom::Leans);
    Loom loom;
    Dice dice(7u);
    loom.plan({eye_of(kinds::Eternal), 3.8f}, dice);
    loom.begin();
    float least = 0.0f;
    for (loom.update(Refresh); !loom.over(); loom.update(Refresh)) {
        Pose pose;
        Lean lean;
        loom.show(pose), loom.lean(lean);
        assert(lean.upper == lean.lower && lean.upper <= 0.0f && lean.upper >= -1.0f);
        assert(std::fabs(lean.upper * 0.27f + pose.near) < 1e-5f);
        assert(lean.look_x == 0.0f && lean.look_y == 0.0f);  // The look stays on you.
        least = std::min(least, lean.upper);
    }
    assert(least < -0.7f);
    Lean after;
    loom.lean(after);
    assert(after == Lean{});
}

}  // namespace

int main()
{
    Loom loom;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan})
        check(loom, eye_of(kind));
    looms();
    lids();
}
