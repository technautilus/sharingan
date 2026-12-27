/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/sand_coffin.h"
#include "effect_check.h"

using namespace eyes;

// The edge of the iris closes in one movement, without a step and without a way back, for two seconds or longer. Then
// it presses, within a few pictures, and only opens from there on. At no time is the eye nearer or larger than it was.
int main()
{
    SandCoffin sand;
    assert(sand.fits(eye_of(kinds::Tomoe)) && !sand.fits(eye_of(kinds::Rinnegan, false)));
    check(sand, eye_of(kinds::Mangekyo));
    constexpr float Pace = 2.6f;
    float soonest = 100.0f, latest = 0.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 300; ++seed) {
        const Shown shown = show(sand, eye_of(kinds::Mangekyo), seed, Pace);
        const int count   = int(shown.poses.size());
        const auto near   = [&](int i) { return shown.poses[i].near; };
        int press = 0, least = 0;
        for (int i = 1; i < count; ++i) {
            if (press == 0 && near(i) < near(i - 1) - 0.02f) press = i;
            if (near(i) < near(least)) least = i;
        }
        // It is still closing after two seconds, and it stands when it presses.
        const int two = int(2.0f / Refresh);
        assert(press > two && near(two + 5) < near(two) - 0.0005f);
        assert(near(press - 1) - near(press - 6) > -0.004f && near(press - 1) < -0.15f && near(press - 1) > -0.22f);
        // One press: it is there within a tenth of a second, much further in, and holds.
        const int there = press + int(0.1f / Refresh);
        assert(near(there) < near(press - 1) - 0.10f && near(there) > -0.345f);
        for (int i = 1; i <= least; ++i) assert(near(i) <= near(i - 1));
        for (int i = least + 1; i < count; ++i) assert(near(i) >= near(i - 1));
        // It lets go slowly: a second after the press it is not yet half open.
        assert(near(press + int(0.8f / Refresh)) < 0.5f * near(least));
        for (Pose pose : shown.poses) {
            assert(pose.near <= 0.0f && pose.tight >= 0.0f && pose.tight <= 0.17f);
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        // Until it presses the lids stand still. They come in with the press, do not shut, and let go. The look never
        // moves.
        for (int i = 0; i < press; ++i) assert(shown.leans[i] == Lean{});
        assert(shown.leans[there].upper > 0.27f && shown.leans[there].lower > 0.6f);
        for (const Lean& lean : shown.leans)
            assert(lean.upper >= 0.0f && lean.upper < 0.35f && lean.look_x == 0.0f && lean.look_y == 0.0f);
        soonest = std::min(soonest, press * Refresh), latest = std::max(latest, press * Refresh);
        longest = std::max(longest, shown.took());
    }
    std::printf("the sand presses after %.2f to %.2f s, and all is over after %.2f s at most\n", soonest, latest,
                longest);
    // Cut short while it closes, it opens again and does not press.
    const Shown cut = show(sand, eye_of(kinds::Mangekyo), 3, Pace, 1.5f);
    for (const Pose& pose : cut.poses) assert(pose.near > -0.22f && pose.near <= 0.0f);
    assert(cut.took() < 2.6f);
    std::puts("ok");
}
