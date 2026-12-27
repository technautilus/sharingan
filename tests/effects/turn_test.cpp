/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/turn.h"
#include "effect_check.h"

using namespace eyes;

namespace {

// What the description of the turn says: one track, with one key that settles.
constexpr const play::Track& Way = effects::turn.tracks[0];
constexpr float Angle            = Way.outs[0].times;  // Once around, in radians, the way that it mostly goes.
constexpr float End              = Way.after.over;     // Times 1 / the pace of the eye.
constexpr int BackwardOf         = Way.keys[0].to.other_way;

}  // namespace

// The pattern turns exactly once around, one way, with one peak of its speed: it gets faster, and from then on only
// slower. The slower the eye, the longer it takes. One turn in a few goes with the clock.
int main()
{
    Turn turn;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    assert(Angle == -2.0f * 3.14159265f && End == play::SettleEnd);
    assert(turn.fits(eye) && turn.fits(eye_of(kinds::Rinnegan)) && !turn.fits(eye_of(kinds::Rinnegan, false)));
    check(turn, eye);
    int backward = 0, turns = 0;
    float slowest = 0.0f;
    for (const feel::Power& power : feel::Powers) {
        float fastest = 0.0f;
        for (uint32_t seed = 1; seed <= 200; ++seed, ++turns) {
            const Shown shown = show(turn, eye, seed, power.pace);
            float all = 0.0f, before = 0.0f, most = 0.0f;
            bool fell = false;
            for (const Pose& pose : shown.poses) {
                const float speed = std::fabs(pose.turn) / Refresh;
                assert(pose.turn * shown.poses.front().turn > 0.0f);
                fell = fell || speed < before;
                if (fell) assert(speed <= before + 1e-3f);
                before = speed, most = std::max(most, speed), all += pose.turn;
                Pose rest = pose;
                rest.turn = 0.0f;
                assert(rest == Pose{});  // It changes nothing else.
            }
            assert(std::fabs(std::fabs(all) - std::fabs(Angle)) < 1e-4f);
            assert(std::fabs(shown.took() - shown.times.over) < 2.0f * Refresh && shown.times.held < shown.times.over);
            backward += all * Angle < 0.0f;
            fastest = std::max(fastest, most);
        }
        // Fastest after 1 / pace: the whole angle times pace / e, then.
        assert(std::fabs(fastest - std::fabs(Angle) * power.pace / 2.7183f) < 0.04f * fastest);
        assert(fastest < 14.0f);  // Two sharp copies still draw that.
        slowest = std::max(slowest, End / power.pace);
    }
    std::printf("turn: %d of %d go with the clock; the slowest eye takes %.2f s\n", backward, turns, slowest);
    assert(backward * BackwardOf > turns * 2 / 3 && backward * BackwardOf < turns * 4 / 3);
    // Cut short, it still runs out: the pattern lies as it lay.
    const Shown cut = show(turn, eye, 3, 5.6f, 0.2f);
    float all = 0.0f;
    for (const Pose& pose : cut.poses) all += pose.turn;
    assert(std::fabs(std::fabs(all) - std::fabs(Angle)) < 1e-4f);
    std::puts("ok");
}
