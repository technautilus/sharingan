/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/ring_wave.h"
#include "effect_check.h"

using namespace eyes;

// What the description of the wave says: its rings draw together and let go, and with that they are driven out.
constexpr const play::Track &Together = effects::ring_wave.tracks[0], &Out = effects::ring_wave.tracks[1];
constexpr float GatherTight = Together.keys[0].to.times;        // They draw together so much,
constexpr float GatherTime  = Together.keys[1].at.times;        // for so long,
constexpr float GatherFrom  = Together.keys[1].at.varies.from;  // a little less
constexpr float GatherTo    = Together.keys[1].at.varies.to;    // or more.
constexpr float Push        = -Out.keys[0].to.times;            // They are driven out so far,
constexpr float PushFrom    = Out.keys[0].to.of.from;           // or this part of it at least,
constexpr int Pushes        = Out.keys.count;                   // so often.
constexpr float Drawn       = 0.2f;  // So far the drawing moves a pattern outwards truly: see EyeRaster::Seen.

// The rings draw together slowly; then they are driven out at once, beyond their places, in pushes that get weaker, and
// settle. The rim and the ball stay where they are, so every eye can do it, also one with a white.
int main()
{
    RingWave wave;
    for (const EyeDesign& eye : designs()) assert(wave.fits(eye));
    check(wave, eye_of(Level::Tomoe));
    check(wave, eye_of(Level::Rinnegan, false));
    float least = 1.0f, most = 0.0f, quick = 9.0f, slow = 0.0f;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        const Shown shown = show(wave, eye_of(Level::Tomoe), seed, 3.2f);
        const int count   = int(shown.poses.size());
        const auto tight  = [&](int i) { return i < 0 || i >= count ? 0.0f : shown.poses[i].tight; };
        float together    = 0.0f;
        std::vector<float> pushes;
        for (int i = 0; i < count; ++i) {
            Pose pose = shown.poses[i];
            // It draws together softly: no picture is far from the last one, until it lets go.
            if (i * Refresh < 0.95f * GatherFrom * GatherTime)
                assert(tight(i) > tight(i - 1) && tight(i) - tight(i - 1) < 0.1f * GatherTight);
            together = std::fmax(together, tight(i));
            if (tight(i) < -0.01f && tight(i) < tight(i - 1) && tight(i) <= tight(i + 1)) pushes.push_back(-tight(i));
            // With what the stare has done.
            assert(tight(i) + feel::StareTight > -Drawn && tight(i) + feel::StareTight <= GatherTight);
            pose.tight = 0.0f;
            assert(pose == Pose{});  // It changes nothing else: no ball that comes nearer.
        }
        assert(together > 0.85f * (GatherTight - feel::StareTight));
        assert(int(pushes.size()) == Pushes);
        for (int i = 1; i < Pushes; ++i)
            assert(pushes[i] - feel::StareTight < 0.8f * (pushes[i - 1] - feel::StareTight));
        assert(pushes[0] - feel::StareTight > 0.75f * PushFrom * Push && pushes[0] - feel::StareTight <= Push);
        assert(std::fabs(shown.poses.back().tight) < 0.002f);
        const float took = shown.took();
        assert(took < shown.times.over + 2.0f * Refresh);
        least = std::min(least, pushes[0]), most = std::max(most, pushes[0]);
        quick = std::min(quick, took), slow = std::max(slow, took);
    }
    std::printf("ring_wave: driven out by %.3f..%.3f, in %.1f..%.1f s\n", least - feel::StareTight,
                most - feel::StareTight, quick, slow);
    assert(most - least > 0.01f && slow - quick > 0.3f * (GatherTo - GatherFrom) * GatherTime);
    // Cut short in the middle of it, the rings are back soon.
    for (const float after : {0.5f, 1.5f, 1.8f})
        assert(show(wave, eye_of(Level::Tomoe), 3, 3.2f, after).took() < after + 1.6f);
    std::puts("ok");
}
