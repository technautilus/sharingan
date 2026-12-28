/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// When an eye blinks, as its character says it (engine/model/life.h). Built with the pack tests/packs/blinks.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cmath>
#include <string>
#include <vector>

using namespace eyes;

namespace {

struct Watched {
    Life life;
    const EyeDesign& eye;
    const Style& style;
    const Habits& habits;
    Pose pose{};
    int pictures = 0;      // So many so far,
    float time   = 0.0f;   // and their seconds. Not added up one by one: that would drift.
    bool shuts   = false;  // The lid is shut since this picture.

    Watched(const char* name, uint32_t seed)
        : life(seed), eye(designs()[eye_named(name)]), style(styles::of(eye)), habits(characters::of(eye))
    {
        life.be(eye);
        while (!life.awake()) step();
        for (int i = 0; i < 30; ++i) step();
    }
    void step(float shaken = 0.0f)
    {
        const bool shut = pose.upper > 0.99f;
        life.update(Refresh, true, shaken);
        time  = ++pictures * Refresh;
        pose  = life.pose();
        shuts = pose.upper > 0.99f && !shut;
    }
};

// The beat stays, whatever the eye does: each blink comes at a whole number of times BlinkEvery after the first, and
// none is missing but where the eye used its power or fought. It is a whole blink.
void like_a_clock()
{
    for (uint32_t seed = 1; seed <= 4; ++seed) {
        Watched eye("itachi", seed);
        const float every = eye.habits.blink_every, spread = eye.habits.blink_spread;
        const std::string who = "seed " + std::to_string(seed) + ": ";
        std::vector<float> blinks;
        float busy = 0.0f;
        int most   = 0;
        for (int i = 0, shut = 0; i < int(400.0f / Refresh); ++i) {
            if (i == int(100.0f / Refresh)) eye.life.cast();
            eye.step(i > int(200.0f / Refresh) && i < int(203.0f / Refresh) ? 0.9f : 0.0f);
            const bool works = eye.life.casting() || eye.life.fighting();
            busy += works ? Refresh : 0.0f;
            shut = eye.pose.upper > 0.99f ? shut + 1 : 0;
            most = std::max(most, shut);
            if (eye.shuts) need(!works, who + "no blink comes into its power or a fight"), blinks.push_back(eye.time);
        }
        const float first = blinks.front();
        for (const float blink : blinks) {
            const float beats = (blink - first) / every;
            need(std::fabs(beats - std::round(beats)) * every < 2.0f * spread + 2.0f * Refresh,
                 who + "a blink comes on the beat: " + std::to_string(blink - first) + " s after the first");
        }
        const int beats = int(400.0f / every);
        need(int(blinks.size()) >= beats - int(busy / every) - 8 && int(blinks.size()) <= beats + 1,
             who + "no beat is missing: " + std::to_string(blinks.size()) + " of " + std::to_string(beats));
        need(most >= 1 && most <= 8, who + "each is a whole blink, and an ordinary one");
    }
}

// Ten minutes, with a use of its power and a fight: its lids are never shut, and they always come back to where they
// rest.
void never()
{
    for (uint32_t seed = 1; seed <= 4; ++seed) {
        Watched eye("shisui", seed);
        float away = 0.0f, longest = 0.0f;
        for (int i = 0; i < int(600.0f / Refresh); ++i) {
            if (i % int(97.0f / Refresh) == 0) eye.life.cast();
            const float since = std::fmod(i * Refresh, 200.0f);
            eye.step(since > 150.0f && since < 153.0f ? 0.9f : 0.0f);
            need(eye.pose.upper < 0.95f, "an eye that never blinks is not shut, " + std::to_string(eye.time) + " s");
            const bool rests = std::fabs(eye.pose.upper - eye.style.upper_rest) < 0.02f && eye.pose.glare < 0.02f;
            away             = rests ? 0.0f : away + Refresh;
            longest          = std::max(longest, away);
        }
        // A fight, the glare after it and the time that it stays awake take 21 seconds together.
        need(longest < 26.0f,
             "its lids come back to where they rest without a blink, " + std::to_string(longest) + " s");
    }
}

// No blink opens it either. It is there as soon as it rests, and not only a pattern for some seconds: when it comes,
// and after a key.
void comes()
{
    const EyeDesign& eye = designs()[eye_named("shisui")];
    Life life(1);
    life.be(eye);
    for (int time = 0; time < 3; ++time) {
        float lit = 0.0f;
        for (int picture = 0; picture < 200; ++picture) {
            life.update(Refresh, true);
            const Pose pose = life.pose();
            need(life.awake(), "an eye that never blinks is awake at once");
            need(pose.upper < 0.95f, "and no lid shuts over it");
            need(pose.white >= lit, "its white comes");
            lit = pose.white;
            if (picture * Refresh > feel::WhiteIn + 2.0f * Refresh) need(lit == 1.0f, "and is there soon");
        }
        while (!life.quiet()) life.update(Refresh, false);
    }
}

// A finger that turns its pattern leaves it what it is. In a fast spin only the pattern can be drawn, and when that
// gets slower the eye is there again, without a blink. Any other eye is only a pattern under such a finger.
void under_a_finger()
{
    for (const bool never : {true, false}) {
        EyeScreen screen(eye_named(never ? "shisui" : "three_tomoe"));
        uint32_t now = 1000;
        float angle = 0.0f, turned = 0.0f;
        const auto run = [&](float seconds, float speed, auto each) {
            for (float time = 0.0f; time < seconds; time += Refresh) {
                angle += speed * Refresh;
                screen.touch(speed != 0.0f, 233 + int(150.0f * std::cos(angle)), 233 + int(150.0f * std::sin(angle)),
                             now += 17);
                screen.update(Refresh);
                turned = std::max(turned, std::fabs(screen.speed()));
                each(time, screen.life().pose());
            }
        };
        run(12.0f, 0.0f, [](float, const Pose&) {});
        need(screen.life().pose().white == 1.0f, "it is there before the finger comes");
        run(2.0f, 3.0f, [&](float time, const Pose& pose) {
            if (never) need(pose.white == 1.0f && pose.upper < 0.95f, "a finger turns the whole eye");
            if (!never && time > 1.0f)
                need(pose.white == 0.0f, "a finger turns only the pattern of an eye that blinks");
        });
        need(turned > 1.0f, "the finger has turned it");
        if (!never) continue;
        run(1.0f, 15.0f, [&](float time, const Pose& pose) {
            if (time > 0.6f) need(pose.white == 0.0f, "a fast spin shows the pattern alone");
        });
        run(1.5f, 3.0f, [&](float time, const Pose& pose) {
            need(pose.upper < 0.95f, "no blink ends it");
            if (time > 1.0f) need(pose.white == 1.0f, "when it is slower the eye is there again");
        });
    }
}

int count(const char* name, uint32_t seed, float seconds)
{
    Watched eye(name, seed);
    int blinks = 0;
    for (float time = 0.0f; time < seconds; time += Refresh) eye.step(), blinks += eye.shuts;
    return blinks;
}
// Of its rests so many end in a blink as it says.
void seldom()
{
    int seldom = 0, always = 0;
    for (uint32_t seed = 1; seed <= 6; ++seed)
        seldom += count("sasuke_eternal", seed, 600.0f), always += count("three_tomoe", seed, 600.0f);
    const float share = float(seldom) / always;
    need(share > 0.2f && share < 0.6f,
         "with BlinkOf 30 it blinks far less often, " + std::to_string(share) + " of the times");
}

// A stare that ends without a blink: the lids go back by themselves. The rests of this eye still end in one.
void no_ends()
{
    int stares = 0, blinks = 0;
    for (uint32_t seed = 1; seed <= 3; ++seed) {
        Watched eye("nagato", seed);
        float over = 1e3f;  // Seconds since a stare was over.
        for (int i = 0; i < int(600.0f / Refresh); ++i) {
            const bool stared = eye.pose.tight > 0.02f;
            eye.step();
            over = stared && eye.pose.tight <= 0.02f ? 0.0f : over + Refresh;
            stares += over == 0.0f;
            // The shortest rest is brief_from.
            need(!eye.shuts || over > 0.5f + eye.habits.brief_from || eye.life.casting(), "no blink ends its stare");
            blinks += eye.shuts;
        }
    }
    need(stares > 20 && blinks > 60, "this eye has stared, and blinks at other times");
}

}  // namespace

int main()
{
    static_assert(characters::Beats);
    like_a_clock();
    never();
    comes();
    under_a_finger();
    seldom();
    no_ends();
    std::puts("ok");
}
