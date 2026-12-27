/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/pounce.h"
#include "effect_check.h"

using namespace eyes;

// What it does to the lids in the same use: for each picture of show().
std::vector<Lean> leans(Effect& effect, const EyeDesign& eye, uint32_t seed, float pace)
{
    Dice dice(seed * 2654435761u);
    effect.plan({eye, pace}, dice);
    effect.begin();
    std::vector<Lean> all;
    for (effect.update(Refresh); !effect.over(); effect.update(Refresh)) {
        all.emplace_back();
        effect.lean(all.back());
    }
    return all;
}

// It crouches with sinking lids, grins, and shifts on the spot, and then the lids fly open and it leaps in one go:
// within five pictures it is nearer than it ever was. It lands a little less near, stays, and goes back without another
// jump.
int main()
{
    Pounce pounce;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    check(pounce, eye);
    float soonest = 100.0f, latest = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(pounce, eye, seed, 5.0f);
        const int count   = int(shown.poses.size());
        int leap = 0, turns = 0, nearest = 0;
        for (int i = 0; i < count; ++i) {
            const Pose& pose = shown.poses[i];
            if (leap == 0 && pose.near > 0.0f) leap = i;
            if (leap == 0 && i > 1 &&
                (pose.near > shown.poses[i - 1].near) != (shown.poses[i - 1].near > shown.poses[i - 2].near))
                ++turns;
            if (pose.near > shown.poses[nearest].near) nearest = i;
            assert(std::fabs(pose.tight) <= 0.1f);
            Pose rest = pose;
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});  // It changes nothing else.
        }
        assert(leap > 40 && turns >= 4);
        assert(shown.poses[leap + 5].near > 0.15f && nearest - leap < 15);
        assert(shown.poses[nearest].near < 0.25f);
        assert(shown.poses[leap + 50].near > 0.13f);  // It stays.
        for (int i = nearest + 1; i < count; ++i) assert(shown.poses[i].near <= shown.poses[i - 1].near + 1e-4f);
        const std::vector<Lean> lids = leans(pounce, eye, seed, 5.0f);
        assert(int(lids.size()) == count);
        for (int i = 15; i < leap - 3; ++i) assert(lids[i].upper > 0.08f && lids[i].smile > 0.25f);
        assert(lids[leap + 5].upper < -0.6f && lids[leap + 5].lower < -0.6f);
        soonest = std::min(soonest, leap * Refresh), latest = std::max(latest, leap * Refresh);
    }
    std::printf("pounce: it leaps after %.2f to %.2f s\n", soonest, latest);
    assert(latest - soonest > 0.3f);
    // Cut short in the crouch, no leap comes.
    const Shown cut = show(pounce, eye, 3, 5.0f, 0.5f);
    for (const Pose& pose : cut.poses) assert(pose.near <= 0.0f);
    assert(cut.took() < 1.0f);
    std::puts("ok");
}
