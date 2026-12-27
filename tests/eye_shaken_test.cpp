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
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <numbers>
#include <string>

using namespace eyes;

namespace {

constexpr const char* Names[] = {"itachi",    "shisui", "izuna",         "nagato", "sasuke",
                                 "one_tomoe", "madara", "sarada",        "fugaku", "shin",
                                 "naori",     "naka",   "obito_kakashi", "rai",    "baru"};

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
    // One that never blinks by itself gets its first blink however early it was shaken, and no other.
    for (float begun = 0.0f; begun < 2.0f; begun += 0.1f) {
        Watched never(Names[11]);
        never.live(begun);
        never.live(1.0f, 1.0f);
        never.live(8.0f);
        assert(never.life.awake() && never.pose.white == 1.0f && never.blinks == 1);
    }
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

// The sign that is there changes behind shut lids only, or because a key or a finger ends everything.
struct Signed : Watched {
    int changes = 0;
    float since = 0.0f;  // Seconds that the sign has been there.

    using Watched::Watched;
    void see(float shaken)
    {
        const Sign before = life.sign();
        step(shaken);
        since += Refresh;
        if (life.sign() == before) return;
        need(pose.upper > 0.995f, "a sign comes and goes behind shut lids");
        need(pose.turn == 0.0f, "what comes behind the lids stands as it is drawn");
        ++changes, since = 0.0f;
    }
};

void dizzy()
{
    // Weakly: the look swims all around, the lids hang unevenly, and no sign comes.
    Signed weak(Names[5]);
    weak.settle();
    for (int i = 0; i < 40; ++i) weak.see(0.3f);
    std::array<bool, 4> been{};
    float most = 0.0f, least = 1.0f, furthest = 0.0f;
    for (int i = 0; i < 240; ++i) {
        weak.see(0.3f);
        const Look& look = weak.pose.look;
        if (weak.far() > 0.08f) been[2 * (look.x > 0.0f) + (look.y > 0.0f)] = true;
        most = std::max(most, weak.pose.upper), least = std::min(least, weak.pose.upper);
        furthest = std::max(furthest, weak.far());
        assert(weak.life.answering() && !weak.life.fighting() && weak.life.sign() == Sign::None);
    }
    assert(been[0] && been[1] && been[2] && been[3] && furthest > 0.25f * weak.style.look_wide);
    assert(most - least > 0.3f * weak.style.upper_rest && most < 0.8f);

    // Hard: the spiral, the X for a moment, the spiral again, and the X not before some seconds.
    Signed eye(Names[5]);
    eye.settle();
    const auto until = [&](Sign sign, float shaken) {
        float time = 0.0f;
        while (eye.life.sign() != sign) eye.see(shaken), time += Refresh, need(time < 12.0f, "the sign comes");
        return time;
    };
    float time = until(Sign::Spiral, 1.0f);
    assert(time > 0.2f && time < 1.0f);
    float turned = 0.0f;
    while (eye.life.sign() == Sign::Spiral) turned += eye.pose.turn, eye.see(1.0f), time += Refresh;
    assert(eye.life.sign() == Sign::Cross && time > 1.0f && time < 2.2f && turned > 1.0f);
    for (time = 0.0f; eye.life.sign() == Sign::Cross; time += Refresh) {
        assert(eye.pose.turn == 0.0f && eye.far() <= feel::Tremble && eye.life.answering());
        eye.see(1.0f);
    }
    assert(eye.life.sign() == Sign::Spiral && std::fabs(time - eye.habits.knock_held - 0.4f) < 0.2f);
    time = until(Sign::Cross, 1.0f);
    assert(time > feel::KnockAgain && time < feel::KnockAgain + 1.0f);
    until(Sign::Spiral, 1.0f);
    // It is over: the spiral slows down, and the blink that ends it brings the pattern back. No other one comes.
    for (int i = 0; i < 60; ++i) eye.see(1.0f);
    const float fast = eye.pose.turn;
    float slow       = fast;
    const int blinks = eye.blinks;
    for (time = 0.0f; eye.life.sign() == Sign::Spiral; time += Refresh) {
        if (eye.pose.turn > 0.0f) assert(eye.pose.turn <= slow + 1e-5f), slow = eye.pose.turn;
        eye.see(0.0f);
        assert(eye.pose.glow == 0.0f && !eye.life.fighting());
    }
    assert(fast > 0.0f && slow < 0.4f * fast && time > 1.5f && time < feel::WornOut + 0.5f);
    eye.live(0.5f);
    assert(eye.blinks == blinks + 1 && eye.life.sign() == Sign::None && eye.far() < 0.1f && !eye.life.answering());

    // A tap clears its head: the pattern is back before anything of its power is seen, and the power is not cut short.
    Signed asked(Names[5]);
    asked.settle();
    while (asked.life.sign() != Sign::Spiral || asked.since < 0.5f) asked.see(1.0f);
    assert(asked.life.cast());
    for (int i = 0; i < 30; ++i) asked.see(0.0f);
    assert(asked.life.sign() == Sign::None && asked.life.casting() && !asked.life.answering());
    const float close = asked.pose.near;
    assert(close > 0.0f);
    for (time = 0.0f; asked.life.casting(); time += Refresh) asked.see(0.0f);
    assert(time > 1.0f && !asked.life.answering());
    std::puts("dizzy: the look swims, a spiral turns in the eye, an X for a moment, and a blink ends it");
}

void knocked()
{
    // Weak shaking: a fight like every other.
    Signed weak(Names[6]);
    weak.settle();
    for (int i = 0; i < 400; ++i) weak.see(0.4f), assert(weak.life.fighting() && weak.changes == 0);

    Signed eye(Names[6]);
    eye.settle();
    float time = 0.0f;
    for (; eye.life.sign() == Sign::None; time += Refresh) {
        eye.see(1.0f);
        if (time > 0.02f && time < feel::KnockLeast - 0.02f) assert(eye.life.fighting());
        need(time < 3.0f, "hard shaking knocks it out");
    }
    assert(time > feel::KnockLeast && eye.life.sign() == Sign::Pinpoint);
    for (time = 0.0f; eye.life.sign() == Sign::Pinpoint; time += Refresh) assert(!eye.life.fighting()), eye.see(1.0f);
    assert(std::fabs(time - eye.habits.knock_held - 0.4f) < 0.2f);
    // It looks at you, and fights on if it is still shaken.
    assert(eye.far() < 0.05f);
    for (time = 0.0f; !eye.life.fighting(); time += Refresh) eye.see(1.0f), assert(time < 0.6f);
    // If not, it is over with the blink: it does not fight against nothing.
    Signed left(Names[6]);
    left.settle();
    while (left.life.sign() != Sign::Pinpoint) left.see(1.0f);
    for (int i = 0; i < 120; ++i) left.see(0.0f), assert(!left.life.fighting());
    assert(left.life.sign() == Sign::None && left.pose.glare > 0.9f && left.far() < 0.05f);
    std::puts("knocked out: it fights, is gone for a moment, and fights on");
}

// The lids spring open once when the shaking becomes hard, and are back at their rest while it goes on.
void springs()
{
    Watched weak(Names[8]);
    weak.settle();
    for (int i = 0; i < 300; ++i) weak.step(0.4f), assert(weak.pose.upper > weak.style.upper_rest - 0.03f);

    Watched eye(Names[8]);
    eye.settle();
    const float open = eye.style.upper_rest + 0.8f * (eye.style.upper_wide - eye.style.upper_rest);
    int times        = 0;
    float held       = 0.0f;
    bool wide        = false;
    for (int i = 0; i < 400; ++i) {
        eye.step(1.0f);
        const bool now = eye.pose.upper < open;
        times += now && !wide, wide = now, held += now ? Refresh : 0.0f;
        assert(!eye.life.fighting() && eye.far() < 0.1f + eye.habits.tiny_jump);
    }
    need(times == 1, "the lids spring open once");
    assert(held > 0.3f && held < 0.7f && eye.pose.upper > eye.style.upper_rest - 0.03f);
    // The next time that it is shaken they do so again.
    eye.live(6.0f), eye.settle();
    wide = false;
    for (int i = 0; i < 200; ++i) eye.step(1.0f), wide = wide || eye.pose.upper < open;
    need(wide, "and once more when it is shaken again");
    std::puts("springs: when the shaking becomes hard the lids fly open once");
}

// Each blow of hard shaking draws the pattern in. A part of that stays until it is over.
void gathers()
{
    Watched weak(Names[9]);
    weak.settle();
    for (int i = 0; i < 300; ++i) weak.step(0.4f), assert(i < 60 || std::fabs(weak.pose.tight) < 0.002f);

    Watched eye(Names[9]);
    eye.settle();
    int blows    = 0;
    bool rises   = false;
    float before = 0.0f, low = 0.0f;
    for (int i = 0; i < 300; ++i) {
        eye.step(1.0f);
        const float tight = eye.pose.tight;
        if (tight > before + 0.004f && !rises) rises = true, ++blows, low = before;
        if (tight < before) rises = false;
        before = tight;
        assert(tight < TightBounds.greatest + 0.01f && eye.far() < 0.1f && !eye.life.fighting());
    }
    need(blows > 12, "every blow draws the pattern in");
    need(low > 0.1f, "a part of it stays from blow to blow");
    eye.live(1.5f);
    need(std::fabs(eye.pose.tight) < 0.01f, "it is let go when the shaking is over");
    std::puts("gathers: each blow of hard shaking draws the pattern in, and a part of that stays");
}

// It ends in another way when the shaking has been hard.
void glares()
{
    for (const bool hard : {false, true}) {
        Watched eye(Names[10]);
        eye.settle();
        eye.live(2.5f, hard ? 1.0f : 0.35f);
        assert(eye.life.fighting() == hard);
        float most = 0.0f;
        for (int i = 0; i < 180; ++i) eye.step(), most = std::max(most, eye.pose.glare);
        need((most > 0.9f) == hard, "it glares after hard shaking only");
    }
    std::puts("glares: a glare after hard shaking, and a slow blink after weak");
}

// When the shaking is over it answers with its power: once, and with its signature, whatever a tap mostly shows.
struct Answer {
    float begins  = 0.0f;                  // Seconds until its power begins, or 0 if it does not.
    bool negative = false, glows = false;  // What was seen of it,
    int blinks = 0;                        // and how often the eye was shut before it.
};
Answer answer_of(Watched& eye, float seconds)
{
    Answer seen;
    const int blinks = eye.blinks;
    for (float time = 0.0f; time < seconds; time += Refresh) {
        eye.step();
        if (eye.life.casting() && seen.begins == 0.0f) seen.begins = time + Refresh;
        if (seen.begins == 0.0f) seen.blinks = eye.blinks - blinks;
        seen.negative |= eye.pose.negative.to > 0.0f, seen.glows |= eye.pose.glow > 0.0f;
    }
    return seen;
}
void strikes()
{
    for (uint32_t seed = 1; seed < 25; ++seed) {
        const std::string which = " (dice " + std::to_string(seed) + ")";
        Watched weak(Names[12], seed);
        weak.settle();
        weak.live(3.0f, 0.3f);
        const Answer calm = answer_of(weak, 2.0f);
        need(calm.begins == 0.0f && calm.blinks == 1, "after weak shaking it blinks and shows no power" + which);

        Watched eye(Names[12], seed);
        eye.settle();
        eye.live(3.0f, 1.0f);
        assert(!eye.life.casting() && eye.life.answering());
        const Answer hard = answer_of(eye, 1.0f);
        need(hard.begins > 0.15f && hard.begins < 0.6f && hard.blinks == 0,
             "after hard shaking its power comes, without a blink before it" + which);
        float time = 0.0f;
        bool shown = hard.negative;
        for (; eye.life.casting(); time += Refresh) {
            eye.step(), shown |= eye.pose.negative.to > 0.0f;
            need(eye.pose.glow == 0.0f && time < 20.0f, "it shows its signature and nothing else" + which);
        }
        need(shown, "it shows its signature" + which);
        need(!answer_of(eye, 2.0f).negative, "and shows it once" + which);

        // Shaken again before it has begun, it bears that too, and answers when all of it is over.
        Watched twice(Names[12], seed);
        twice.settle();
        twice.live(3.0f, 1.0f);
        twice.live(0.1f);
        for (int i = 0; i < 300; ++i)
            twice.step(0.3f), need(!twice.life.casting(), "it does not answer while it is shaken" + which);
        need(answer_of(twice, 2.0f).begins > 0.0f, "but when that is over" + which);

        // A tap in this moment is a tap, and the answer does not come after it.
        Watched tapped(Names[12], seed);
        tapped.settle();
        tapped.live(3.0f, 1.0f);
        tapped.live(0.1f);
        assert(!tapped.life.casting());
        need(tapped.life.cast(), "a tap is taken before the answer" + which);
        tapped.step();
        need(tapped.life.casting(), "and at once" + which);
        while (tapped.life.casting()) tapped.step();
        need(answer_of(tapped, 1.0f).begins == 0.0f, "one power for both" + which);

        // A finger and a key drop it.
        for (const bool key : {false, true}) {
            Watched held(Names[12], seed);
            held.settle();
            held.live(3.0f, 1.0f);
            held.live(0.1f);
            for (int i = 0; i < 60; ++i) held.step(0.0f, false);
            assert(held.life.quiet());
            if (key) held.life.be(designs()[eye_named(Names[12])]);
            while (!held.life.awake()) held.step(), need(!held.life.casting(), "a key and a finger drop it" + which);
            need(answer_of(held, 1.0f).begins == 0.0f, "and it does not come later" + which);
        }

        // So does a finger that it looks at.
        Watched looks(Names[12], seed);
        looks.settle();
        looks.live(3.0f, 1.0f);
        looks.live(0.1f);
        looks.life.touch({true, true, {0.8f, 0.0f}});
        looks.live(1.0f);
        need(!looks.life.casting() && looks.pose.look.x > 0.4f * looks.style.look_wide,
             "it looks at a finger and does not answer" + which);
        looks.life.touch({});
        need(!answer_of(looks, 6.0f).negative, "nor when the finger has gone" + which);

        // It has only just used its power: a blink, and not the same once more.
        Watched used(Names[12], seed);
        used.settle();
        used.live(2.0f, 1.0f);
        while (!used.life.cast()) used.step(1.0f);
        used.step(1.0f);
        while (used.life.casting()) used.step(1.0f);
        const Answer again = answer_of(used, 1.5f);
        need(again.begins == 0.0f && again.blinks == 1, "it does not use its power twice in a row" + which);

        // The same after a fight, however weak it was.
        Watched back(Names[13], seed);
        back.settle();
        back.live(2.0f, 0.3f);
        assert(back.life.fighting());
        const Answer after = answer_of(back, 4.0f);
        need(after.begins > 0.0f && after.begins < 2.5f && after.blinks == 0 && after.glows,
             "after a fight its power comes" + which);

        // A character without an effect has no power to answer with.
        Watched none(Names[14], seed);
        none.settle();
        none.live(3.0f, 1.0f);
        const Answer nothing = answer_of(none, 1.5f);
        need(nothing.begins == 0.0f && nothing.blinks == 1, "without a signature it blinks" + which);
    }
    std::puts(
        "strikes: hard shaking ends with its signature, once, and nothing keeps a tap, a key or a finger waiting");
}

// An eye whose pattern does not turn looks at a finger. But a sign goes behind a blink first, whenever the finger comes.
void under_a_finger()
{
    constexpr Life::Touch Finger{true, true, {0.8f, 0.0f}};
    for (int wait = 0; wait < 260; wait += 3) {
        Signed eye(Names[7]);
        eye.settle();
        // Shaken until the X is there, and then left alone.
        while (eye.life.sign() != Sign::Cross) eye.see(1.0f);
        for (int i = 0; i < wait; ++i) eye.see(0.0f);
        const bool stood = eye.life.sign() != Sign::None;
        eye.life.touch(Finger);
        float time = 0.0f;
        for (; eye.life.sign() != Sign::None; time += Refresh)
            eye.see(0.0f), need(time < 6.0f, "a finger keeps no sign in the eye");
        assert(stood || time == 0.0f);
        for (int i = 0; i < 90; ++i) eye.see(0.0f);
        need(eye.pose.look.x > 0.4f * eye.style.look_wide, "then it looks at the finger");
    }
    // The finger is there first: shaking makes it dizzy all the same.
    Signed held(Names[7]);
    held.settle();
    held.life.touch(Finger);
    for (int i = 0; i < 60; ++i) held.see(0.0f);
    for (float time = 0.0f; held.life.sign() != Sign::Cross; time += Refresh)
        held.see(1.0f), need(time < 4.0f, "a finger does not hold off the dizziness");
    std::puts("under a finger: the sign goes behind a blink, and then the eye looks at the finger");
}

// The same on the screen: the pattern goes and comes back as it stood, and a key, a finger or a tap has it back at
// once.
void on_screen()
{
    const auto shaken = [](EyeScreen& screen, float how, uint32_t& now) {
        screen.touch(false, 0, 0, now += 17), screen.shake(how);
        screen.move(Refresh), screen.pose();
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
        screen.finish();
    };
    const auto turn = [](EyeScreen& screen, uint32_t& now, int pictures) {
        static float angle = 0.0f;
        for (; pictures > 0; --pictures, angle += 0.1f) {
            screen.touch(true, int(233.0f + 150.0f * std::cos(angle)), int(233.0f + 150.0f * std::sin(angle)),
                         now += 17);
            screen.move(Refresh), screen.pose();
            for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
            screen.finish();
        }
    };
    static Picture picture;
    for (const char* name : {Names[5], Names[6]}) {
        const auto eye       = std::make_unique<EyeScreen>(eye_named(name));
        const EyeDesign& own = designs()[eye_named(name)];
        uint32_t now         = 0;
        while (!eye->life().awake()) shaken(*eye, 0.0f, now);
        for (int i = 0; i < 60; ++i) shaken(*eye, 0.0f, now);
        assert(eye->figure().holds(own.contours));
        // Turned by a finger first: an eye that is free stays so, and that is how it comes back.
        turn(*eye, now, 24);
        while (!eye->life().awake() || !eye->still()) shaken(*eye, 0.0f, now);
        for (int i = 0; i < 60; ++i) shaken(*eye, 0.0f, now);
        const float stood = eye->figure().turned();
        assert(std::fabs(stood) > 0.3f);
        bool gone = false;
        int white = 0;
        for (int i = 0; i < 260; ++i) {
            shaken(*eye, 1.0f, now);
            // What is drawn is what the life says, in every picture.
            const bool sign = eye->life().sign() != Sign::None;
            assert(eye->figure().holds(own.contours) != sign && eye->still());
            gone = gone || sign;
            // The white eye with the dot: on the row through its middle everything else is of one colour.
            if (eye->life().sign() != Sign::Pinpoint || eye->life().pose().upper > 0.01f) continue;
            ++white;
            assemble(picture, [&](int strip, uint16_t* pixels) {
                for (int half = 0; half < EyeScreen::Halves; ++half) eye->draw(strip, half, pixels);
            });
            const float size          = eye->life().style().iris_size * ScreenSize / 2;
            const uint16_t* const row = &picture[ScreenSize / 2 * ScreenSize + ScreenSize / 2];
            assert(row[0] == 0);
            for (int x = int(0.2f * size); x < int(1.15f * size); ++x)
                assert(row[x] == row[int(1.1f * size)] && row[-x] == row[x]);
        }
        assert(gone && (white > 20) == (eye->life().habits().knock_out == Sign::Pinpoint));
        for (int i = 0; i < 330; ++i) shaken(*eye, 0.0f, now);
        assert(eye->figure().holds(own.contours) && eye->figure().turned() == stood);

        // A key in the middle of a sign: the next eye, whole, as soon as without one.
        while (eye->life().sign() == Sign::None) shaken(*eye, 1.0f, now);
        for (int i = 0; i < 20; ++i) shaken(*eye, 1.0f, now);
        eye->step(1);
        for (int i = 0; i < 240; ++i) shaken(*eye, 0.0f, now);
        assert(eye->current() == eye_named(name) + 1 && eye->life().sign() == Sign::None);
        assert(eye->figure().holds(designs()[eye->current()].contours));
        eye->step(-1);
        for (int i = 0; i < 700; ++i) shaken(*eye, 0.0f, now);

        // A finger that turns it: the pattern is under it within a quarter of a second.
        while (eye->life().sign() == Sign::None) shaken(*eye, 1.0f, now);
        for (int i = 0; i < 20; ++i) shaken(*eye, 1.0f, now);
        turn(*eye, now, 4);
        assert(eye->figure().changing());  // Before open lids it does not jump: it turns into the pattern.
        turn(*eye, now, 20);
        assert(eye->life().sign() == Sign::None && eye->figure().holds(own.contours));
    }
    std::puts("on the screen: the pattern comes back as it stood, and nothing keeps a key or a finger waiting");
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
            // Knocked out it is shut twice, and after four seconds that may happen again.
            const bool falls = eye.habits.on_shake_hard == Shake::KnockedOut;
            // Pauses of the hand may end it and begin it again, seldom.
            need(fights <= 3 + 2 * falls && shuts <= 5 + 4 * falls,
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
                // At once, or as soon as a blink is over that changes a sign.
                const bool signs = eye.habits.on_shake_hard == Shake::KnockedOut;
                float time       = 0.0f;
                do eye.step(strength), time += Refresh, assert(time < (signs ? 0.45f : 1.5f * Refresh));
                while (!eye.life.casting());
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
    dizzy();
    knocked();
    springs();
    gathers();
    glares();
    strikes();
    under_a_finger();
    on_screen();
    hand();
    anywhere();
    again();
    std::puts("ok");
}
