/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/heartbeat.h"
#include "effect_check.h"

using namespace eyes;

// What the description of the heartbeat says: it has one track, and each beat a strong thump and a weaker one.
constexpr const play::Track& Beating = effects::heartbeat.tracks[0];
constexpr float Near                 = Beating.outs[0].times;   // The iris is so much larger,
constexpr float Wide                 = -Beating.outs[1].times;  // and its pattern driven out so far.
constexpr int MostBeats              = Beating.beats.to;
constexpr float RiseTime             = Beating.keys[0].held;  // It swells for so long,
constexpr float SinkTime             = Beating.after.left;    // and so long after that nothing is seen of it.

// The iris swells and sinks back, in pairs of thumps: a strong one and right behind it a weaker one, then a longer
// pause. It is up much sooner than it is down again, and it never gets smaller than it was.
int main()
{
    Heartbeat heart;
    for (const EyeDesign& eye : designs()) assert(heart.fits(eye));
    check(heart, eye_of(Level::Tomoe));
    check(heart, eye_of(Level::Rinnegan, false));
    int longer = 0, uses = 0;
    float least = 1.0f, most = 0.0f;
    for (const feel::Power& power : feel::Powers) {
        for (uint32_t use = 1; use <= 200; ++use, ++uses) {
            const Shown shown = show(heart, eye_of(Level::Tomoe), use * 2654435761u, power.pace);
            struct Peak {
                int at;
                float high;
            };
            std::vector<Peak> peaks;
            const auto near = [&](int i) { return i < 0 || i >= int(shown.poses.size()) ? 0.0f : shown.poses[i].near; };
            for (int i = 0; i < int(shown.poses.size()); ++i) {
                Pose pose = shown.poses[i];
                assert(pose.near > -1e-4f && pose.near <= Near);
                // What the drawing can still show truly: see EyeRaster::Seen, and Eyeball::seen().
                assert(std::fabs(pose.tight + pose.near * (Wide / Near)) < 1e-5f && pose.tight > -0.2f);
                if (near(i) > near(i - 1) && near(i) >= near(i + 1)) peaks.push_back({i, near(i)});
                pose.near = pose.tight = 0.0f;
                assert(pose == Pose{});  // It changes nothing else.
            }
            const int count = int(peaks.size());
            assert(count == 4 || count == 2 * MostBeats);
            longer += count > 4;
            for (int i = 0; i < count; i += 2) {
                const Peak &first = peaks[i], &second = peaks[i + 1];
                assert(second.high < 0.85f * first.high);
                // The pause after a beat is longer than that inside it.
                if (i + 2 < count) assert(peaks[i + 2].at - second.at > 1.4f * (second.at - first.at));
                least = std::min(least, first.high), most = std::max(most, first.high);
                // Up in a few pictures; half of it is still there after as many.
                const int begun = first.at - int(RiseTime / Refresh) - 2;
                assert(near(begun) < 0.25f * first.high && near(first.at + 3) > 0.5f * first.high);
            }
            assert(shown.took() < shown.times.over + 2.0f * Refresh && shown.took() > shown.times.over - 0.2f);
        }
    }
    std::printf("heartbeat: %d of %d beat %d times; a strong thump makes the iris %.3f..%.3f larger\n", longer, uses,
                MostBeats, least, most);
    assert(longer > uses / 3 && longer < 2 * uses / 3 && most - least > 0.008f);
    // Cut short, no other thump comes, and what there is sinks back soon.
    const Shown cut = show(heart, eye_of(Level::Tomoe), 3, 4.6f, 0.05f);
    assert(cut.took() < 0.05f + RiseTime + SinkTime + 2.0f * Refresh);
    std::puts("ok");
}
