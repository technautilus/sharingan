/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What an eye does while the watch is shaken, and when that is over, if its character says something else than a fight:
// engine/kinds/answers.h. The fight has its test in eye_life_test. Built with the pack tests/packs/shaken.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../main/apps/app_eyes/engine/model/life.h"
#include "../main/apps/app_eyes/engine/model/shaking.h"
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <numbers>
#include <string>

using namespace eyes;

namespace {

constexpr const char* Names[] = {"itachi", "shisui", "izuna", "nagato", "sasuke"};

// One eye, picture by picture.
struct Watched {
    Life life;
    const Style& style;
    const Habits& habits;
    Pose pose{};
    bool fought  = false;  // It fights, or its look is still on its way back.
    int blinks   = 0;     // How often it has been shut,
    float shut   = 0.0f;  // for how long the last time,
    float opened = 0.0f;  // and seconds since then.

    explicit Watched(const char* name, uint32_t seed = feel::LifeSeed)
        : life(seed), style(styles::of(designs()[eye_named(name)])), habits(characters::of(designs()[eye_named(name)]))
    {
        life.be(designs()[eye_named(name)]);
    }
    void step(float shaken = 0.0f, bool rest = true)
    {
        const Pose before = pose;
        life.update(Refresh, rest, shaken);
        pose = life.pose();
        for (const float part : {pose.upper, pose.lower, pose.glare, pose.white, pose.glow})
            assert(part >= 0.0f && part <= 1.0f);
        // The iris stays on the screen, however far a fight goes.
        assert(style.iris_size * (1.0f + far()) * (1.0f + pose.near) < 1.0f);
        if (!fought && !life.fighting()) assert(std::fabs(pose.look.x) <= style.look_wide + habits.tiny_jump);
        fought = life.fighting() || (fought && far() > 0.1f);
        // Whatever begins and ends, a lid and the ball are never somewhere else at once. The eye that wakes has its
        // lids from one picture to the next, but they are shut then.
        assert(std::fabs(pose.upper - before.upper) < 0.55f);
        assert(std::hypot(pose.look.x - before.look.x, pose.look.y - before.look.y) < 0.6f * (style.look_wide + 1.0f));
        const bool now = pose.upper > 0.995f, was = before.upper > 0.995f;
        if (now && !was) ++blinks, shut = 0.0f;
        if (now)
            shut += Refresh, opened = 0.0f;
        else
            opened += Refresh;
    }
    void live(float seconds, float shaken = 0.0f)
    {
        for (float time = 0.0f; time < seconds; time += Refresh) step(shaken);
    }
    // Calm, after its first blink, and not in the middle of something.
    void settle()
    {
        while (!life.awake()) step();
        while (opened < 0.6f || life.casting() || pose.glow > 0.0f || std::fabs(pose.look.x) > 0.1f) step();
    }
    float far() const
    {
        return std::hypot(pose.look.x, pose.look.y);
    }
};

void disturbed()
{
    for (const float strength : {0.2f, 1.0f}) {
        Watched eye(Names[0]);
        eye.settle();
        eye.live(0.5f, strength);
        const float x = eye.style.look_wide, y = std::max(eye.style.fight_up, eye.style.fight_down);
        int moves        = 0;
        Look last        = eye.pose.look;
        const int blinks = eye.blinks;
        for (int i = 0; i < 240; ++i) {
            eye.step(strength);
            assert(!eye.life.fighting() && eye.pose.glow == 0.0f && eye.pose.glare < 0.01f);
            assert(std::fabs(eye.pose.look.x) <= feel::SlipFar * x + 1e-4f &&
                   std::fabs(eye.pose.look.y) <= feel::SlipFar * y + 1e-4f);
            assert(eye.pose.upper > eye.style.upper_rest + 0.02f && eye.pose.upper < 0.5f);
            if (std::hypot(eye.pose.look.x - last.x, eye.pose.look.y - last.y) > 0.03f) ++moves, last = eye.pose.look;
        }
        assert(moves >= 5 && eye.blinks == blinks);
        // One blink, no glare, no light, and it is no more awake than before.
        for (int i = 0; i < 70; ++i) eye.step(), assert(eye.pose.glow == 0.0f && eye.pose.glare < 0.01f);
        assert(eye.blinks == blinks + 1 && std::fabs(eye.pose.lower - eye.style.lower_rest) < 0.02f &&
               eye.far() < 0.1f);
    }
    std::puts("disturbed: the look slips a little, and one blink ends it");
}

void unmoved()
{
    for (const float strength : {0.2f, 1.0f}) {
        Watched eye(Names[1]);
        eye.settle();
        assert(!eye.life.answering());
        eye.live(1.2f, strength);
        assert(eye.life.answering() && !eye.life.fighting());
        const Pose still = eye.pose;
        const int blinks = eye.blinks;
        assert(eye.far() == 0.0f && std::fabs(still.upper - eye.style.upper_rest) < 0.02f);
        for (int i = 0; i < 600; ++i) {
            eye.step(strength);
            assert(eye.far() == 0.0f && std::fabs(eye.pose.upper - still.upper) < 0.01f && !eye.life.fighting());
            assert(eye.pose.glow < 0.01f && eye.pose.glare < 0.01f);
        }
        // Then one slow blink: shut for longer than its own are.
        eye.live(2.3f);
        assert(eye.blinks == blinks + 1 && eye.shut > 1.5f * eye.habits.lid_held);
    }
    // What shows its power goes on to its end. An eye that fights leaves it at once.
    for (const bool shaken : {false, true}) {
        Watched eye(Names[1]);
        eye.settle();
        assert(eye.life.cast());
        eye.live(0.3f);
        static float calm = 0.0f;
        float time        = 0.0f;
        while (eye.life.casting()) eye.step(shaken ? 1.0f : 0.0f), time += Refresh, assert(time < 20.0f);
        if (shaken) assert(std::fabs(time - calm) < 1.5f * Refresh);
        calm = time;
    }
    // An eye that is only a pattern stays one.
    Watched eye(Names[1]);
    for (int i = 0; i < 600; ++i) eye.step(1.0f), assert(eye.life.quiet());
    std::puts("unmoved: nothing moves, and one slow blink ends it");
}

void shuts()
{
    Watched weak(Names[2]);
    weak.settle();
    const int before = weak.blinks;
    weak.live(6.0f, 0.3f);
    assert(weak.blinks == before);

    Watched eye(Names[2]);
    eye.settle();
    float time = 0.0f;
    while (eye.pose.upper < 0.995f) eye.step(1.0f), time += Refresh, assert(time < 2.5f);
    assert(time > 0.7f);  // Not at once: it is not frightened.
    for (int i = 0; i < 300; ++i) eye.step(1.0f), assert(eye.pose.upper > 0.995f);
    for (time = 0.0f; eye.pose.upper > 0.995f; time += Refresh) eye.step();
    assert(time > 1.9f && time < 2.3f);
    // It looks at you for long, without light, and only then blinks and looks away.
    const int blinks = eye.blinks;
    for (time = 0.0f; eye.blinks == blinks; time += Refresh) {
        eye.step();
        assert(eye.far() < 2.0f * eye.habits.tiny_jump && eye.pose.glow == 0.0f && eye.pose.glare < 0.01f);
    }
    assert(time > eye.habits.after_from && time < eye.habits.after_to + 1.5f);
    float furthest = 0.0f;
    for (int i = 0; i < 130; ++i) eye.step(), furthest = std::max(furthest, eye.far());
    assert(furthest > 0.2f);
    std::puts("shut: hard shaking shuts the eye until it is over, and then it looks at you");
}

void rocked()
{
    Watched eye(Names[3]);
    eye.settle();
    eye.live(3.0f, 0.3f);
    const int blinks = eye.blinks;
    float deepest = 0.0f, highest = 1.0f;
    for (int i = 0; i < 400; ++i) {
        eye.step(0.3f);
        deepest = std::max(deepest, eye.pose.upper), highest = std::min(highest, eye.pose.upper);
        assert(!eye.life.fighting() && eye.pose.look.x == 0.0f);
    }
    assert(eye.blinks == blinks && highest > eye.style.upper_rest + 0.2f && deepest - highest > 0.05f &&
           deepest < 0.95f);
    const auto sleeps = [&] {
        const int before = eye.blinks;
        eye.live(2.5f);
        assert(eye.blinks == before + 1);
        while (eye.pose.upper > 0.995f) eye.step();
        assert(eye.shut > eye.habits.after_from - 0.1f && eye.shut < eye.habits.after_to + 0.2f);
        assert(eye.pose.glow == 0.0f && eye.pose.glare < 0.01f);
    };
    sleeps();
    // Shaken hard it wakes and fights, and does so until it is over, however weak the shaking becomes.
    eye.settle();
    float time = 0.0f;
    while (!eye.life.fighting()) eye.step(1.0f), time += Refresh, assert(time < 2.0f);
    assert(time > 0.5f);
    for (int i = 0; i < 200; ++i) eye.step(0.25f), assert(eye.life.fighting());
    sleeps();
    std::puts("rocked: weak shaking makes the lids sink, hard shaking wakes it, and then it sleeps");
}

// A fight that is seen in a round eye too: the look goes further than that of the calm eye, and the lids and the ball
// answer each jump.
void bold()
{
    Watched eye(Names[4]);
    eye.settle();
    for (const float strength : {0.25f, 1.0f}) {
        eye.live(0.3f, strength);
        float furthest = 0.0f, narrow = 0.0f, wide = 1.0f, near = 0.0f;
        int home = 0, stops = 0;
        Look last = eye.pose.look, stop{9.0f, 9.0f};
        for (int i = 0; i < 400; ++i) {
            eye.step(strength);
            assert(eye.life.fighting());
            furthest = std::max(furthest, eye.far()), near = std::max(near, eye.pose.near);
            narrow = std::max(narrow, eye.pose.upper), wide = std::min(wide, eye.pose.upper);
            if (eye.pose.look == last && !(stop == last)) ++stops, home += eye.far() == 0.0f, stop = last;
            last = eye.pose.look;
        }
        assert(near > 0.5f * eye.habits.fight_ball && near <= eye.habits.fight_ball + 1e-4f);
        assert(wide < eye.style.upper_alert && narrow > eye.style.upper_alert + 0.1f && narrow < 0.9f);
        // Every second point is the middle.
        assert(stops >= 8 && std::abs(2 * home - stops) <= 2);
        if (strength == 1.0f) assert(furthest > 1.2f * eye.style.look_wide);
    }
    // It ends as every fight does.
    eye.live(1.5f);
    assert(eye.far() < 0.1f && eye.pose.near < 0.01f && eye.pose.glare > 0.9f);
    std::puts("bold: a fight with the whole eye");
}

// A hand is never even: its strength rises and falls with every stroke. An answer follows how much of it has got to the
// eye, and does not go to and fro.
void hand()
{
    uint32_t dice = 5;
    for (const char* name : Names) {
        for (const float mean : {0.8f, 1.5f, 3.0f}) {
            Watched eye(name);
            eye.settle();
            Shaking shaking;
            float phase = 0.0f, size = mean;
            int fights = 0, shuts = 0;
            bool fought = false, shut = false;
            for (int i = 0; i < 480; ++i) {
                const float before = phase;
                phase += 4.0f * Refresh;
                if (int(2.0f * before) != int(2.0f * phase)) {
                    dice = dice * 1664525u + 1013904223u;
                    size = mean * (0.45f + 1.1f * float(dice >> 8) / float(1u << 24));
                }
                const float push = i > 60 && i < 420 ? size * std::sin(2.0f * std::numbers::pi_v<float> * phase) : 0.0f;
                shaking.update(Refresh, {{push, 0.0f, 1.0f}, {}}, false);
                eye.step(shaking.strength());
                fights += eye.life.fighting() && !fought, fought = eye.life.fighting();
                const bool now = eye.pose.upper > 0.995f;
                shuts += now && !shut, shut = now;
            }
            if (eye.habits.fight_lids > 0.0f) continue;  // Its lids move with each blow.
            // Pauses of the hand may end it and begin it again, seldom.
            need(fights <= 3 && shuts <= 5,
                 std::string(name) + " changes its mind too often under an uneven hand: " + std::to_string(fights) +
                     " fights, shut " + std::to_string(shuts) + " times");
        }
    }
    std::puts("an uneven hand does not make it flicker");
}

// It begins and ends in the middle of anything, a key or a finger ends it at once, and a tap is taken.
void anywhere()
{
    int moments = 0;
    for (const char* name : Names) {
        for (int at = 0; at < 1500; at += 11) {
            Watched eye(name, 77u + at % 5);
            for (int i = 0; i < at; ++i) eye.step(0.0f);
            const float strength = at % 2 ? 1.0f : 0.3f;
            for (int i = 0; i < at % 173; ++i) eye.step(strength);
            if (at % 3 == 0) {
                const float held = eye.pose.upper;
                int left         = 0;
                while (!eye.life.quiet())
                    eye.step(strength, false), ++left, assert(left * Refresh < feel::QuickEnd + 2.0f * Refresh);
                assert(held >= 0.0f);
            } else if (at % 3 == 1 && eye.life.cast()) {
                eye.step(strength);
                assert(eye.life.casting());
            }
            eye.live(12.0f);
            assert(eye.life.awake() && !eye.life.fighting());
            ++moments;
        }
    }
    std::printf("%d moments in which it begins, ends or is cut short\n", moments);
}

// The same dice, the same life.
void again()
{
    for (const char* name : Names) {
        Watched one(name), other(name);
        for (int i = 0; i < 2000; ++i) {
            const float strength = i > 500 && i < 900 ? 0.3f + 0.7f * (i > 700) : 0.0f;
            one.step(strength), other.step(strength);
            assert(one.pose == other.pose);
        }
    }
    std::puts("the same seed gives the same answers again");
}

}  // namespace

int main()
{
    static_assert(characters::Answers, "Built with a pack in which some eye does not fight");
#ifdef EYES_CHARACTERS_LIVE
    static_assert(!characters::AllTurn, "A character that is given may say that its pattern does not turn");
#endif
    disturbed();
    unmoved();
    shuts();
    rocked();
    bold();
    hand();
    anywhere();
    again();
    std::puts("ok");
}
