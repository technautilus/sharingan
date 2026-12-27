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

// What the description of the clench says: one track is how hard it clenches, and one the tremble.
constexpr const play::Track& Grip = effects::clench.tracks[0];
constexpr const play::Track& Jerk = effects::clench.tracks[1];
constexpr float Small             = -Grip.outs[0].times;    // The iris gets this part smaller at most,
constexpr float Tight             = Grip.outs[1].times;     // and its pattern is drawn together by this part.
constexpr float Opens             = Grip.keys[1].at.times;  // It springs open, times 1 / the pace of the eye.
constexpr float Shake             = Jerk.outs[0].times;     // The last jerk goes to so many radians.

// The iris only gets smaller, and trembles more and more; then it springs open, larger than it was, and quivers. The
// pattern lies as it lay after that, and no picture on the way needs its shapes twice.
void way()
{
    Clench clench;
    const EyeDesign& eye = eye_of(Level::Tomoe);
    float smallest = 0.0f, largest = 0.0f, before_eye = 0.0f, fastest = 0.0f;
    for (const Level level : {Level::Tomoe, Level::Mangekyo, Level::Eternal}) {
        const float pace = feel::Powers[int(level)].pace;
        float longest    = 0.0f;
        for (uint32_t use = 1; use <= 400; ++use) {
            // The first throw of dice with a small seed is always a low one: these seeds are far apart.
            const Shown shown = show(clench, eye, use * 2654435761u, pace);
            const int springs = int(Opens / pace / Refresh), calms = int(Grip.keys[4].at.times / pace / Refresh);
            const int half = int(Jerk.keys[4].at.times / pace / Refresh);
            float least = 0.0f, most = 0.0f, again = 0.0f, angle = 0.0f, before = 0.0f, early = 0.0f, late = 0.0f;
            int opened = 0;
            for (int i = 0; i < int(shown.poses.size()); ++i) {
                Pose pose = shown.poses[i];
                if (i < springs)
                    assert(pose.near <= before + 1e-6f && pose.tight >= 0.0f);
                else if (opened == 0 && pose.near > 0.0f)
                    opened = i;
                before = pose.near;
                least = std::min(least, pose.near), most = std::max(most, pose.near);
                // After it was at its largest it is once more a little smaller than it was: it quivers.
                if (opened > 0 && i < calms) again = std::min(again, pose.near);
                angle += pose.turn;
                assert(std::fabs(angle) <= Shake && std::fabs(pose.turn) < Sharp);
                fastest                   = std::max(fastest, std::fabs(pose.turn));
                (i < half ? early : late) = std::max(i < half ? early : late, std::fabs(angle));
                pose.near = pose.tight = pose.turn = 0.0f;
                assert(pose == Pose{});  // It changes nothing else.
            }
            assert(std::fabs(angle) < 1e-5f && early > 0.1f * Shake && late > 1.4f * early && late > 0.55f * Shake);
            // Small, never smaller than its numbers say, and open again within an eighth of a second.
            assert(least >= -Small && least < -0.7f * Small && opened > 0 && (opened - springs) * Refresh <= 0.125f);
            assert(most > 0.25f * -least && most < 0.6f * -least && again < -0.03f * Small);
            assert(std::fabs(shown.took() - shown.times.over) < 5.0f * Refresh);
            smallest = std::min(smallest, least), largest = std::max(largest, most);
            longest = std::max(longest, shown.took());
        }
        std::printf("clench at pace %.1f: at most %.2f s\n", pace, longest);
        assert(longest > before_eye + 0.2f && longest < 3.0f);  // The stronger the eye, the longer it holds out.
        before_eye = longest;
    }
    std::printf(
        "the iris gets %.3f smaller and springs to %.3f larger; it trembles by %.4f of %.4f radians in a picture at "
        "most\n",
        -smallest, largest, fastest, Sharp);
}

// Cut short at any moment, it lets go without a spring and without a jump, and the pattern lies as it lay.
void cut_short()
{
    Clench clench;
    const EyeDesign& eye = eye_of(Level::Tomoe);
    constexpr float Pace = 4.6f;
    for (uint32_t use = 1; use <= 20; ++use) {
        for (float at = 0.05f; at < 8.5f / Pace; at += 0.05f) {
            const Shown cut = show(clench, eye, use * 2654435761u, Pace, at);
            float angle = 0.0f, last = 0.0f;
            for (int i = 0; i < int(cut.poses.size()); ++i) {
                const Pose& pose = cut.poses[i];
                angle += pose.turn;
                // It may go on for a twentieth of a second, softly, as it went when it was cut short.
                if (at < Opens / Pace) assert(pose.near <= 0.0f && (i * Refresh < at + 0.07f || pose.near >= last));
                assert(std::fabs(pose.near - last) < 0.35f * Small);
                last = pose.near;
            }
            assert(std::fabs(last) < 0.02f * Small && std::fabs(angle) < 1e-5f && cut.took() < at + 0.45f);
        }
    }
}

}  // namespace

int main()
{
    Clench clench;
    const EyeDesign& eye = eye_of(Level::Tomoe);
    assert(clench.fits(eye) && clench.fits(eye_of(Level::Mangekyo)) && clench.fits(eye_of(Level::Eternal)));
    assert(!clench.fits(eye_of(Level::Rinnegan)) && !clench.fits(eye_of(Level::Rinnegan, false)));
    // The drawing is right to a fifth of a pixel until the pattern is drawn together by this part, with the stare.
    assert(Tight + feel::StareTight <= 0.2f);
    // It has trembled when it springs open.
    assert(Jerk.keys[Jerk.keys.count - 1].at.times < Opens);
    check(clench, eye);
    way();
    cut_short();
    std::puts("ok");
}
