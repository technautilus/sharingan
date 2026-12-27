/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/clench.h"
#include "effect_check.h"

using namespace eyes;

namespace {

// The angle of a blur is what the pattern turns in a picture, times this. From SharpArc of view/eye_raster.cpp on
// the shapes are drawn twice.
constexpr float Sharp = 0.010f / feel::Size / feel::Shutter;

}  // namespace

// The iris only gets smaller, and trembles more and more; then it springs open, larger than it was, and quivers. The
// pattern lies as it lay after that, and no picture on the way needs its shapes twice.
int main()
{
    Clench clench;
    const EyeDesign& eye = eye_of(Level::Tomoe);
    assert(clench.fits(eye) && clench.fits(eye_of(Level::Mangekyo)) && clench.fits(eye_of(Level::Eternal)));
    assert(!clench.fits(eye_of(Level::Rinnegan)) && !clench.fits(eye_of(Level::Rinnegan, false)));
    check(clench, eye);
    float smallest = 0.0f, largest = 0.0f, shortest = 9.0f, longest = 0.0f, fastest = 0.0f;
    for (uint32_t use = 1; use <= 400; ++use) {
        // The first throw of dice with a small seed is always a low one: these seeds are far apart.
        const Shown shown = show(clench, eye, use * 2654435761u, 4.6f);
        const float pull  = shown.times.held - Clench::HeldTime - Clench::SpringHeld;
        const int springs = int((pull + Clench::HeldTime) / Refresh);
        float least = 0.0f, most = 0.0f, angle = 0.0f, before = 0.0f, early = 0.0f, late = 0.0f;
        int opened = 0;
        for (int i = 0; i < int(shown.poses.size()); ++i) {
            Pose pose = shown.poses[i];
            if (i < springs)
                assert(pose.near <= before + 1e-6f && pose.tight >= 0.0f);
            else if (opened == 0 && pose.near > 0.0f)
                opened = i;
            before = pose.near;
            least = std::min(least, pose.near), most = std::max(most, pose.near);
            assert(pose.tight + feel::StareTight <= 0.2f);
            angle += pose.turn;
            assert(std::fabs(angle) <= Clench::Shake + 1e-5f && std::fabs(pose.turn) < Sharp);
            fastest = std::max(fastest, std::fabs(pose.turn));
            if (i < springs / 3)
                early = std::max(early, std::fabs(angle));
            else if (i > springs * 2 / 3)
                late = std::max(late, std::fabs(angle));
            pose.near = pose.tight = pose.turn = 0.0f;
            assert(pose == Pose{});  // It changes nothing else.
        }
        assert(std::fabs(angle) < 1e-5f && late > 3.0f * early);
        // Small, never smaller than its numbers say, and open again within five pictures.
        assert(feel::StareNear + least >= -Clench::Small - 1e-5f && opened > 0 && opened - springs <= 5);
        assert(most > 0.25f * -least && most < 0.6f * -least);
        assert(std::fabs(shown.took() - shown.times.over) < 2.0f * Refresh);
        smallest = std::min(smallest, least), largest = std::max(largest, most);
        shortest = std::min(shortest, shown.took()), longest = std::max(longest, shown.took());
    }
    std::printf(
        "clench: the iris gets %.3f smaller and springs to %.3f larger, in %.2f..%.2f s; it trembles by %.4f of %.4f "
        "radians in a picture at most\n",
        -smallest, largest, shortest, longest, fastest, Sharp);
    assert(longest - shortest > 0.6f);
    // Cut short in the middle of the tremble, it lets go without a spring, and the pattern lies as it lay.
    const Shown cut = show(clench, eye, 3, 4.6f, 1.0f);
    float angle = 0.0f, last = -1.0f;
    for (int i = 0; i < int(cut.poses.size()); ++i) {
        const Pose& pose = cut.poses[i];
        angle += pose.turn;
        assert(pose.near <= 0.0f && (i * Refresh < 1.0f + Refresh || pose.near >= last));
        last = pose.near;
    }
    assert(std::fabs(angle) < 1e-5f && cut.took() < 1.0f + Clench::StopTime + 2.0f * Refresh);
    std::puts("ok");
}
