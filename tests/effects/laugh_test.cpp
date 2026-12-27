/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/laugh.h"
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

// It shakes four to six times, never evenly, and it grins. Then only that is left for a moment, and then the
// lids fly open and it is much nearer than any jerk brought it.
int main()
{
    Laugh laugh;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    check(laugh, eye);
    int fewest = 100, most = 0;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(laugh, eye, seed, 5.0f);
        const int count   = int(shown.poses.size());
        std::vector<int> jerks;  // The pictures in which a jerk is nearest.
        int there = 0;
        for (int i = 0; i < count; ++i) {
            Pose rest = shown.poses[i];
            if (there == 0 && rest.near > 0.085f) there = i;
            if (there == 0 && i > 0 && i + 1 < count && rest.near > 0.02f && rest.near > shown.poses[i - 1].near &&
                rest.near >= shown.poses[i + 1].near)
                jerks.push_back(i);
            assert(std::fabs(rest.tight) <= 0.1f);
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});  // It changes nothing else.
        }
        fewest = std::min(fewest, int(jerks.size())), most = std::max(most, int(jerks.size()));
        assert(there > 0 && jerks.size() >= 4 && jerks.size() <= 6);
        int least = 1000, longest = 0;
        for (std::size_t i = 1; i < jerks.size(); ++i) {
            least   = std::min(least, jerks[i] - jerks[i - 1]);
            longest = std::max(longest, jerks[i] - jerks[i - 1]);
        }
        assert(least * Refresh > 0.08f && longest * Refresh < 0.30f);
        // The pause: longer than any between two jerks, and at rest.
        assert(there - jerks.back() > 12 && std::fabs(shown.poses[there - 2].near) < 0.01f);
        assert(shown.poses[there + 20].near > 0.14f);
        const std::vector<Lean> lids = leans(laugh, eye, seed, 5.0f);
        assert(int(lids.size()) == count);
        for (int i = jerks[1]; i < there - 3; ++i)
            assert(lids[i].smile > 0.55f && lids[i].lower > 0.08f && lids[i].upper > 0.1f);
        assert(lids[there + 6].lower < -0.7f && lids[there + 6].upper < -0.7f);
    }
    std::printf("laugh: %d to %d jerks\n", fewest, most);
    assert(fewest == 4 && most == 6);
    // Cut short while it shakes, it never comes.
    const Shown cut = show(laugh, eye, 3, 5.0f, 0.3f);
    for (const Pose& pose : cut.poses) assert(pose.near < 0.085f);
    assert(cut.took() < 0.3f + 0.5f);
    std::puts("ok");
}
