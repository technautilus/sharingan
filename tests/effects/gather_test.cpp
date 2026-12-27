/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye gathers its strength in stillness, and lets it go once (effects/gather.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/gather.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Gather gather;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(gather.fits(every));
    check(gather, eye);

    // The stare before it has done a part of both ways already.
    const float full  = effects::gather.tracks[1].outs[0].times - feel::StareNear;
    const float drawn = 1.12f * (effects::gather.tracks[0].outs[0].times - feel::StareTight);
    float fastest = 0.0f, soonest = 100.0f, latest = 0.0f, shortest = 100.0f, longest = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const float pace  = 3.1f + 0.003f * seed;
        const Shown shown = show(gather, eye, seed, pace);
        const int count   = int(shown.poses.size());
        int top = 0, tight = 0;  // The pictures in which the iris is nearest, and its pattern is drawn together most.
        for (int i = 0; i < count; ++i) {
            if (shown.poses[i].near > shown.poses[top].near) top = i;
            if (shown.poses[i].tight > shown.poses[tight].tight) tight = i;
            Pose rest = shown.poses[i];
            rest.near = rest.tight = 0.0f;
            assert(rest == Pose{});  // It gives no light and never turns.
        }
        // It gathers for two to three seconds, and the iris stays where it is until then.
        const float gathers = tight * Refresh;
        shortest = std::min(shortest, gathers), longest = std::max(longest, gathers);
        assert(shown.poses[tight].near < 0.01f && shown.poses[tight].tight > 0.85f * drawn);
        // Evenly: after a quarter, a half and three quarters of that time so much of the way is done, give or take.
        for (int part = 1; part <= 3; ++part) {
            const float gone = shown.poses[tight * part / 4].tight / shown.poses[tight].tight;
            assert(std::fabs(gone - 0.25f * part) < 0.12f);
        }
        // It is seen to begin within a fifth of a second.
        assert(shown.poses[int(0.2f / Refresh)].tight > 0.0f);
        // One way each, and one way back. And no picture of it is a jump.
        for (int i = 1; i < count; ++i) {
            const float step = shown.poses[i].near - shown.poses[i - 1].near;
            const float draw = shown.poses[i].tight - shown.poses[i - 1].tight;
            assert(i <= top ? step >= -1e-6f : step <= 1e-6f);
            assert(i <= tight ? draw >= -1e-6f : draw <= 1e-6f);
            fastest = std::max(fastest, std::fabs(step));
        }
        assert(shown.poses[top].near > 0.88f * full && shown.poses[top].near <= full + 1e-5f);
        soonest = std::min(soonest, shown.took());
        latest  = std::max(latest, shown.took());
    }
    std::printf(
        "gather: it gathers for %.2f to %.2f s and takes %.2f to %.2f s, and the rim goes %.2f pixels in a picture "
        "at most\n",
        shortest, longest, soonest, latest, fastest * Radius * feel::Size);
    assert(shortest > 2.0f && longest < 3.0f && fastest < 0.03f * full);
    // No lid moves while it gathers. Then they open once, all the way and slowly.
    for (uint32_t seed = 1; seed <= 50; ++seed) {
        float before = 0.0f, widest = 0.0f;
        for (const Moment& now : moments(gather, eye, seed, 3.4f)) {
            if (now.at < 2.0f) assert(now.lean == Lean{});
            assert(now.lean.upper == now.lean.lower && now.lean.look_x == 0.0f && now.lean.look_y == 0.0f);
            assert(std::fabs(now.lean.upper - before) < 0.05f);
            before = now.lean.upper, widest = std::min(widest, now.lean.upper);
        }
        assert(widest < -0.9f);
    }
    std::puts("ok");
}
