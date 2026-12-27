/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/heartbeat.h"
#include "../../main/apps/app_eyes/effects/single_blow.h"
#include "effect_check.h"

using namespace eyes;

// She looks aside with wide, worried lids, and back. The lids close to a firm, angry line, the pattern draws together and stands, and
// the iris is as large as it was. Then one blow, within a few pictures, larger than any thump of a heartbeat, and from
// there on the iris only gets smaller, down to where it was.
int main()
{
    SingleBlow blow;
    for (const EyeDesign& eye : designs()) assert(blow.fits(eye));
    check(blow, eye_of(kinds::Tomoe));
    constexpr float Pace = 5.6f;
    float beat = 0.0f, soonest = 100.0f, latest = 0.0f, longest = 0.0f;
    int left = 0, right = 0;
    Heartbeat heart;
    for (uint32_t seed = 1; seed <= 100; ++seed)
        for (const Pose& pose : show(heart, eye_of(kinds::Tomoe), seed, Pace).poses) beat = std::max(beat, pose.near);
    for (uint32_t seed = 1; seed <= 300; ++seed) {
        const Shown shown = show(blow, eye_of(kinds::Tomoe), seed, Pace);
        const int count   = int(shown.poses.size());
        int first = 0, most = 0;
        while (first < count && shown.poses[first].near == 0.0f) ++first;
        assert(first > 20 && first < count);
        // Until then only the pattern has moved: it is drawn together, and stands.
        const float fist = shown.poses[first - 1].tight;
        assert(fist > 0.10f && fist - shown.poses[first - 6].tight < 0.01f);
        for (int i = 0; i < count; ++i) {
            Pose pose = shown.poses[i];
            if (pose.near > shown.poses[most].near) most = i;
            assert(pose.near >= 0.0f && std::fabs(pose.tight) < 0.2f);
            pose.near = pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        // One blow: there within a tenth of a second, and no other after it.
        assert(shown.poses[most].near > 1.6f * beat && shown.poses[first + 5].near > 0.9f * shown.poses[most].near);
        for (int i = most + 1; i < count; ++i) assert(shown.poses[i].near <= shown.poses[i - 1].near);
        // The look goes aside with wide lids, stays there, and is back before the pattern has moved.
        int aside = 0, back = 0, decided = 0;
        for (int i = 0; i < count; ++i) {
            const Lean& lean = shown.leans[i];
            if (std::fabs(lean.look_x) > 0.5f) ++aside, back = i;
            if (decided == 0 && shown.poses[i].tight > 0.02f) decided = i;
            assert(std::fabs(lean.look_x) < 0.85f && lean.look_y == 0.0f);
        }
        (shown.leans[back].look_x < 0.0f ? left : right) += 1;
        assert(shown.leans[back].upper < -0.7f && aside * Refresh > 0.4f && back < decided &&
               std::fabs(shown.leans[decided].look_x) < 0.05f);
        // The lids are worried there. They are firm when the blow comes, and angry until then.
        assert(shown.leans[back].slant < -0.85f && shown.leans[first - 1].slant > 0.75f);
        assert(shown.leans[first].upper > 0.2f && shown.leans[first].lower > 0.25f);
        soonest = std::min(soonest, first * Refresh), latest = std::max(latest, first * Refresh);
        longest = std::max(longest, shown.took());
    }
    std::printf("the blow comes after %.2f to %.2f s, and all is over after %.2f s at most\n", soonest, latest,
                longest);
    assert(left > 100 && right > 100);
    // Cut short while she looks aside, no blow comes.
    for (const Pose& pose : show(blow, eye_of(kinds::Tomoe), 3, Pace, 0.2f).poses) assert(pose.near == 0.0f);
    std::puts("ok");
}
