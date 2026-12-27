/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An upper lid that hangs (Habits::droop): in a build whose one character is tests/eye_drooping.h.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>

using namespace eyes;

namespace {

// Where the lid of this eye hangs, by hand.
float hanging(const Style& style)
{
    return style.upper_rest + 0.45f * (1.0f - style.upper_rest);
}

struct Watched {
    Life life;
    float time = 0.0f;
    explicit Watched(const EyeDesign& eye, uint32_t seed) : life(seed)
    {
        life.be(eye);
    }
    Pose step(float shaken = 0.0f)
    {
        life.update(Refresh, true, shaken);
        time += Refresh;
        return life.pose();
    }
    // On to a moment in which it only rests: no blink, no look aside, no light.
    void to_rest()
    {
        while (!life.awake()) step();  // Before its first blink there is no lid to look at.
        int still = 0;
        for (Pose last = step(); still < 20;) {
            const Pose pose  = step();
            const bool rests = pose.press == 0.0f && !life.casting() && std::fabs(pose.upper - last.upper) < 2e-4f &&
                               pose.glow < 0.01f && pose.near < 0.001f && std::fabs(pose.look.x) < 0.1f;
            still = rests ? still + 1 : 0, last = pose;
            need(time < 600.0f, "the eye comes to rest");
        }
    }
};

void it_hangs_and_wakes()
{
    for (const EyeDesign& eye : designs()) {
        const Style& style = styles::of(eye);
        const float hangs  = hanging(style);
        for (uint32_t seed = 1; seed <= 3; ++seed) {
            const std::string who = std::string(eye.name) + ", seed " + std::to_string(seed) + ": ";
            Watched watch(eye, seed * 2654435761u);
            watch.to_rest();
            need(std::fabs(watch.life.pose().upper - hangs) < 0.01f,
                 who + "at rest the upper lid hangs: " + std::to_string(watch.life.pose().upper) + " and not " +
                     std::to_string(hangs));
            // A minute of its life. Only what opens the lids for a reason, the stare, takes them above that, and it
            // takes them a moment to come back. A use of its power by itself wakes it as a tap does.
            float reason = watch.time;
            for (const float until = watch.time + 60.0f; watch.time < until;) {
                const Pose pose = watch.step();
                if (pose.near > 0.001f || pose.glare > 0.0f) reason = std::max(reason, watch.time);
                if (watch.life.casting()) reason = watch.time + 5.0f;
                need(watch.time < reason + 4.0f || pose.upper > hangs - 0.02f,
                     who + "a lid that hangs is not up without a reason: " + std::to_string(pose.upper));
            }
            watch.to_rest();
            // A tap: the lid goes up, stays up while the eye is awake, and sinks again slowly.
            while (!watch.life.cast()) watch.step();
            float up = 1.0f;
            for (int i = 0; i < 30; ++i) up = std::min(up, watch.step().upper);
            need(up < style.upper_rest + 0.05f, who + "a tap takes the lid up, " + std::to_string(up));
            while (watch.life.casting()) watch.step();
            const float over = watch.time;
            // It hangs when it has stood there for ten pictures: a blink only passes by.
            int stands = 0;
            while (stands < 10 && watch.time < over + 40.0f) {
                const Pose pose = watch.step();
                stands          = std::fabs(pose.upper - hangs) < 0.01f ? stands + 1 : 0;
            }
            const float sinks = watch.time - over;
            // The time begins while the last light still goes out.
            need(sinks >= 4.0f, who + "it is awake for AlertTime, " + std::to_string(sinks) + " s");
            need(sinks < 40.0f, who + "and then the lid hangs again");
        }
    }
}

// The lid sinks by itself when the eye is not awake any more, and not only behind the next blink.
void it_sinks_by_itself()
{
    int alone = 0;
    for (uint32_t seed = 1; seed <= 12; ++seed) {
        const EyeDesign& eye = designs().front();
        Watched watch(eye, seed * 77u);
        watch.to_rest();
        while (!watch.life.cast()) watch.step();
        watch.step();
        while (watch.life.casting()) watch.step();
        // A blink takes the lid a tenth of the way and more in a picture. Sinking has no such step in it.
        const float up = styles::of(eye).upper_alert, hangs = hanging(styles::of(eye));
        bool sinks = false;
        float last = watch.life.pose().upper;
        for (const float until = watch.time + 12.0f; watch.time < until;) {
            const float upper = watch.step().upper;
            sinks             = upper < up + 0.02f || (sinks && std::fabs(upper - last) < 0.04f);
            last              = upper;
            if (!sinks || upper < hangs - 0.02f) continue;
            ++alone;
            break;
        }
    }
    need(alone >= 3, "a lid that hangs sinks while the eye looks on: " + std::to_string(alone) + " of 12");
}

}  // namespace

int main()
{
    it_hangs_and_wakes();
    it_sinks_by_itself();
    std::puts("ok");
}
