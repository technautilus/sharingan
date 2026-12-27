/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/soft_beats.h"
#include "effect_check.h"

using namespace eyes;

// The look slips down with the lid, and a little to one side or the other, and is back before the first of two soft
// beats. They are a second apart, small, and light nothing; and the second sinks back slowly.
int main()
{
    SoftBeats beats;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan})
        check(beats, eye_of(kind));
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(beats, eye_of(kinds::Tomoe), seed, 4.6f);
        std::vector<int> peaks;
        const auto near = [&](int i) { return i < 0 || i >= int(shown.poses.size()) ? 0.0f : shown.poses[i].near; };
        for (int i = 0; i < int(shown.poses.size()); ++i) {
            if (near(i) > near(i - 1) && near(i) >= near(i + 1)) peaks.push_back(i);
            Pose rest = shown.poses[i];
            assert(rest.near > -1e-4f && rest.near <= 0.051f && rest.tight >= -0.112f);
            // Soft: from one picture to the next it never swells by more than a pixel of the largest iris.
            assert(near(i) - near(i - 1) < 0.0075f);
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});
        }
        assert(peaks.size() == 2);
        const float apart = (peaks[1] - peaks[0]) * Refresh;
        assert(apart > 0.8f && apart < 1.3f);
        // Half a second after the second beat much of it is still there, and after the first one much less.
        assert(near(peaks[1] + 30) > 0.5f * near(peaks[1]) && near(peaks[0] + 30) < 0.4f * near(peaks[0]));
    }
    int left = 0, right = 0;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        Dice dice(seed * 2654435761u);
        beats.plan({eye_of(kinds::Tomoe), 4.6f}, dice);
        beats.begin();
        float down = 0.0f, aside = 0.0f, lid = 0.0f;
        for (float time = Refresh; !beats.over(); time += Refresh) {
            beats.update(Refresh);
            Lean lean;
            beats.lean(lean);
            assert(lean.look_y > -0.01f && lean.lower == 0.0f);
            // The lid goes with the look, and never shuts.
            assert(std::fabs(lean.upper - 0.375f * lean.look_y) < 1e-4f && lean.upper < 0.31f);
            if (lean.look_y > down) down = lean.look_y;
            if (lean.upper > lid) lid = lean.upper;
            if (std::fabs(lean.look_x) > std::fabs(aside)) aside = lean.look_x;
            // From one second on it is on you, and stays there.
            if (time > 1.0f) assert(std::fabs(lean.look_x) < 0.02f && std::fabs(lean.look_y) < 0.02f);
        }
        assert(down > 0.5f && lid > 0.2f && std::fabs(aside) > 0.2f && std::fabs(aside) < 0.61f);
        ++(aside < 0.0f ? left : right);
    }
    assert(left > 60 && right > 60);
    std::puts("a look that slips, and two soft beats; the second one lingers");
}
