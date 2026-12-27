/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Lids that slant without an effect: in a fight, dizzy or disturbed, and at rest. Lids that smile at rest. And a
// gesture after the shaking. Built with the pack tests/packs/slants, and the effect of tests/eye_faces.h.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>

using namespace eyes;

namespace {

static_assert(characters::Slants && characters::Gesture);
// Whoever says nothing has lids that are level.
static_assert(Habits{}.fight_slant == 0.0f && Habits{}.shaken_slant == 0.0f && Habits{}.rest_slant == 0.0f &&
              Habits{}.rest_smile == 0.0f);

bool about(float one, float other)
{
    return std::fabs(one - other) < 0.02f;
}

struct Watched {
    Life life;
    std::string who;
    Pose pose{}, before{};
    int blinks = 0;  // How often it has been shut.

    Watched(const char* name, uint32_t seed)
        : life(seed), who(std::string(name) + ", seed " + std::to_string(seed) + ": ")
    {
        life.be(designs()[eye_named(name)]);
        while (!life.awake()) see();
        live(1.0f);
        while (pose.upper > life.style().upper_rest + 0.01f || life.casting()) see();
    }
    void see(float shaken = 0.0f)
    {
        before = pose;
        life.update(Refresh, true, shaken);
        pose = life.pose();
        need(pose == held(pose), who + "no face goes further than it can be drawn");
        // Behind a shut lid nobody sees it.
        need(shut() || std::fabs(pose.slant - before.slant) < 0.3f, who + "the lids never slant with a jump");
        blinks += shut() && before.upper <= 0.98f;
    }
    void live(float seconds, float shaken = 0.0f)
    {
        for (float time = 0.0f; time < seconds; time += Refresh) see(shaken);
    }
    bool shut() const
    {
        return pose.upper > 0.98f;
    }
};

// Always angry by a part, and wholly from the first jump of a fight until the blink that ends the glare.
void in_a_fight(uint32_t seed)
{
    Watched eye("itachi", seed);
    const Habits& habits = eye.life.habits();
    const float rest = habits.rest_slant * habits.anger_most, fight = habits.fight_slant * habits.anger_most;
    need(about(eye.pose.slant, rest), eye.who + "it is angry by a part when nothing happens");
    eye.live(0.25f, 0.8f);
    need(eye.life.fighting() && about(eye.pose.slant, fight), eye.who + "it is wholly angry with the first jump");
    eye.live(2.0f, 0.8f);
    bool glared = false;
    for (float time = 0.0f; !glared || !eye.shut(); time += Refresh) {
        need(time < 12.0f, eye.who + "a blink ends the glare");
        need(about(eye.pose.slant, fight), eye.who + "it stays angry until it has glared");
        glared |= eye.pose.glare > 0.9f;
        eye.see();
    }
    eye.live(0.6f);
    need(about(eye.pose.slant, rest), eye.who + "and then it is as before");
}

// Disturbed and dizzy it is worried, until the slow blink. Then its lids are level.
void when_it_is_shaken(uint32_t seed)
{
    for (const float strength : {0.3f, 1.0f}) {
        Watched eye("shisui", seed);
        const Habits& habits = eye.life.habits();
        const float worry    = habits.shaken_slant * habits.worry_most;
        need(worry < 0.0f && eye.pose.slant == 0.0f, eye.who + "nothing worries it when nobody shakes it");
        eye.live(0.6f, strength);
        need(about(eye.pose.slant, worry), eye.who + "the shaking worries it");
        eye.live(2.4f, strength);
        need(eye.life.sign() == (strength == 1.0f ? habits.daze : Sign::None), eye.who + "dizzy only when it is hard");
        need(about(eye.pose.slant, worry), eye.who + "for as long as it lasts");
        // The lids are level again behind a blink, and not before.
        eye.blinks = 0;
        for (float time = 0.0f; eye.blinks == 0; time += Refresh) {
            need(time < 12.0f, eye.who + "a blink ends it");
            need(about(eye.pose.slant, worry), eye.who + "it is worried until it blinks");
            eye.see();
        }
        eye.live(1.5f);
        need(eye.pose.slant == 0.0f, eye.who + "and then its lids are level");
    }
}

// A tap, a key and a finger end it, and nothing of it stays.
void cut_short(uint32_t seed)
{
    for (const char* name : {"itachi", "shisui", "izuna"}) {
        const float strength = 0.4f;
        Watched left(name, seed);
        const Habits& habits = left.life.habits();
        const float rest     = habits.rest_slant * (habits.rest_slant < 0.0f ? habits.worry_most : habits.anger_most);
        // The answer goes on for some time after the last shaking: the tap comes into the shaking or into that.
        for (const int late : {0, 3, 10, 30, 60}) {
            Watched tapped(name, seed);
            tapped.live(1.0f, strength);
            need(std::fabs(tapped.pose.slant - rest) > 0.1f, tapped.who + "its lids slant while it is shaken");
            for (int i = 0; i < late; ++i) tapped.see();
            tapped.life.cast(Effects().named("glow"));
            tapped.live(6.0f);
            while (tapped.life.casting() || tapped.life.gesturing()) tapped.see();
            tapped.live(1.0f);
            need(about(tapped.pose.slant, rest), tapped.who + "after a tap its lids are as at any other time");
        }
        left.live(1.0f, strength);
        const float first = std::fabs(left.pose.slant);
        float last        = first;
        for (int i = 0; i < 12; ++i) {
            left.life.update(Refresh, false);
            const float now = std::fabs(left.life.pose().slant);
            need(now <= last + 1e-6f, left.who + "the slant only fades when a key or a finger comes");
            need(last - now < 0.6f * first, left.who + "and does not jump");
            last = now;
        }
        need(last == 0.0f, left.who + "and is gone at once");
    }
}

// Shaking that is over before the eye has begun to answer it, in a blink for example, leaves nothing behind either.
void hardly_shaken(uint32_t seed)
{
    for (int early = 0; early < 8; ++early) {
        Watched eye("shisui", seed);
        while (eye.pose.upper < 0.5f) eye.see();  // The next blink has begun,
        for (int i = 0; i < early; ++i) eye.see();
        for (int i = 0; i < 2; ++i) eye.see(0.4f);  // and the hand moves in it.
        eye.live(2.0f);
        need(eye.pose.slant == 0.0f, eye.who + "a short stroke of the hand leaves its lids level");
    }
}

// A gesture after the fight, and none by itself. The anger of the fight is over when it begins.
void a_gesture_ends_it(uint32_t seed)
{
    Watched eye("izuna", seed);
    const Habits& habits = eye.life.habits();
    eye.live(2.0f, 0.9f);
    need(about(eye.pose.slant, habits.fight_slant * habits.anger_most), eye.who + "it is angry while it fights");
    float smile = 0.0f, time = 0.0f;
    for (; !eye.life.gesturing(); time += Refresh) eye.see(), need(time < 4.0f, eye.who + "a fight ends in a gesture");
    need(!eye.life.casting(), eye.who + "which is no use of its power");
    for (float shown = 0.0f; eye.life.gesturing(); shown += Refresh) {
        eye.see(), smile = std::max(smile, eye.pose.smile);
        need(shown < 0.8f || eye.pose.smile < 0.9f || std::fabs(eye.pose.slant) < 0.05f,
             eye.who + "it smiles without the anger of the fight");
    }
    need(about(smile, habits.smile_most), eye.who + "it is the gesture on its list");
    for (time = 0.0f; time < 200.0f; time += Refresh)
        eye.see(), need(!eye.life.gesturing(), eye.who + "it makes no gesture without a fight");
}

// An effect takes the lids the rest of the way, and lets them go to where they were.
void with_an_effect(uint32_t seed)
{
    Watched eye("itachi", seed);
    const Habits& habits = eye.life.habits();
    float most = 0.0f, least = 1.0f;
    need(eye.life.cast(Effects().named("moods")), eye.who + "it may use its power");
    for (float time = 0.0f; time < 0.1f || eye.life.casting(); time += Refresh)
        eye.see(), most = std::max(most, eye.pose.slant), least = std::min(least, eye.pose.slant);
    need(about(most, habits.anger_most), eye.who + "an angry effect makes it as angry as it gets");
    need(about(least, 0.0f), eye.who + "one that worries takes its anger away, and it does not worry");
    eye.live(1.0f);
    need(about(eye.pose.slant, habits.rest_slant * habits.anger_most), eye.who + "then it is angry by its part again");
}

// How far it smiles when its lids are open, and nothing happens.
float at_rest(const Habits& habits)
{
    return habits.rest_smile * habits.smile_most;
}

// It shows its power, or makes a gesture.
bool busy(const Watched& eye)
{
    return eye.life.casting() || eye.life.gesturing();
}

// It smiles from the first blink on, laughs a little in a blink, and has nothing of it while it fights and glares.
void smiles_at_rest(uint32_t seed)
{
    Life life(seed);
    life.be(designs()[eye_named("sarada")]);
    while (!life.awake()) {
        need(life.pose().smile == 0.0f, "until the first blink it is only a pattern");
        life.update(Refresh, true);
    }
    need(life.pose().smile > 0.0f, "behind the first blink it smiles at once");

    Watched eye("sarada", seed);
    const Habits& habits = eye.life.habits();
    const float shuts    = habits.rest_smile * habits.laugh_most;
    bool blinked         = false;
    float calm           = 0.0f;  // Seconds since it has done something.
    for (float time = 0.0f; time < 40.0f; time += Refresh) {
        eye.see();
        calm = busy(eye) ? 0.0f : calm + Refresh;
        if (calm < 1.5f) continue;
        need(eye.pose.smile >= at_rest(habits) - 0.001f && eye.pose.smile <= shuts + 0.001f,
             eye.who + "it goes on smiling, whatever it looks at");
        if (eye.shut()) blinked = true, need(about(eye.pose.smile, shuts), eye.who + "its shut lids bend up");
    }
    need(blinked, eye.who + "it blinks in that time");

    while (busy(eye)) eye.see();
    eye.live(1.5f, 0.9f);
    need(eye.life.fighting() && eye.pose.smile == 0.0f, eye.who + "it does not smile while it fights");
    bool glared = false;
    for (float time = 0.0f; !glared || !eye.shut(); time += Refresh) {
        need(time < 12.0f, eye.who + "a blink ends the glare");
        need(eye.pose.smile == 0.0f, eye.who + "nor while it glares");
        glared |= eye.pose.glare > 0.9f;
        eye.see();
    }
}

// While it shows its power it has the face of that, and no smile of its own. Then it smiles again.
void a_smile_and_its_power(uint32_t seed)
{
    Watched eye("sarada", seed);
    const Habits& habits = eye.life.habits();
    while (busy(eye)) eye.see();
    need(eye.life.cast(Effects().named("glow")), eye.who + "it may use its power");
    for (float time = 0.0f; time < 0.1f || eye.life.casting(); time += Refresh)
        eye.see(), need(time < 0.8f || eye.pose.smile == 0.0f, eye.who + "it does not smile while its power shows");
    for (float calm = 0.0f; calm < 1.5f; calm = busy(eye) ? 0.0f : calm + Refresh) eye.see();
    need(eye.pose.smile >= at_rest(habits) - 0.001f, eye.who + "but behind it");
}

// A gesture that smiles goes on from there, and one that worries or is angry takes it away.
void a_smile_and_a_gesture(uint32_t seed)
{
    Watched eye("sarada", seed);
    const Habits& habits = eye.life.habits();
    float most = 0.0f, angry = 1.0f, time = 0.0f;
    while (eye.life.gesturing()) eye.see();
    float before = 0.0f;  // Its smile when the gesture begins.
    for (; !eye.life.gesturing(); time += Refresh)
        before = eye.pose.smile, eye.see(), need(time < 600.0f, eye.who + "it makes a gesture by itself");
    need(before >= at_rest(habits) - 0.01f, eye.who + "and smiles before it");
    for (; eye.life.gesturing(); eye.see()) {
        if (eye.pose.upper < eye.life.style().upper_rest + 0.001f) most = std::max(most, eye.pose.smile);
        if (eye.pose.slant > 0.98f * habits.anger_most) angry = std::min(angry, eye.pose.smile);
        need(eye.pose.smile <= habits.laugh_most, eye.who + "two smiles do not add up");
    }
    need(about(most, habits.smile_most), eye.who + "it smiles as far as this eye does");
    need(angry < 0.02f, eye.who + "it does not smile while it is wholly angry");
}

// Under a finger the smile fades, and it is there again behind the first blink after that.
void a_smile_and_a_finger(uint32_t seed)
{
    Watched eye("sarada", seed);
    while (busy(eye) || eye.pose.smile < 0.9f * at_rest(eye.life.habits())) eye.see();
    float last = eye.pose.smile;
    for (int i = 0; i < 12; ++i) {
        eye.life.update(Refresh, false);
        const float now = eye.life.pose().smile;
        need(now <= last + 1e-6f && last - now < 0.6f * at_rest(eye.life.habits()), eye.who + "it fades, and no jump");
        last = now;
    }
    need(last == 0.0f, eye.who + "nothing of it is left under the finger");
    while (!eye.life.awake()) eye.see(), need(eye.life.awake() || eye.pose.smile == 0.0f, eye.who + "it waits");
    need(eye.life.pose().smile >= at_rest(eye.life.habits()) - 0.001f, eye.who + "it comes back behind a blink");
}

// An eye beside them, whose character says nothing of this.
void nobody_else(uint32_t seed)
{
    Watched eye("three_tomoe", seed);
    for (float time = 0.0f; time < 30.0f; time += Refresh)
        eye.see(time < 3.0f ? 1.0f : 0.0f),
            need(eye.pose.slant == 0.0f && eye.pose.smile == 0.0f, eye.who + "its lids are level");
}

}  // namespace

int main()
{
    for (uint32_t one = 1; one <= 12; ++one) {
        const uint32_t seed = one * 2654435761u;
        in_a_fight(seed), when_it_is_shaken(seed), cut_short(seed), hardly_shaken(seed), a_gesture_ends_it(seed),
            with_an_effect(seed);
        smiles_at_rest(seed), a_smile_and_its_power(seed), a_smile_and_a_gesture(seed), a_smile_and_a_finger(seed);
        nobody_else(seed);
    }
    std::puts("ok");
}
