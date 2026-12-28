/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What an eye does by itself now and then, if its character has a list of gestures (engine/kinds/listed.h): in the pack
// tests/packs/gestures.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>

using namespace eyes;

namespace {

static_assert(characters::Gesture, "some eyes of this pack make gestures");

// In a build that is given its file, the effects are those of the file: they are there with its eyes.
const Effects Built = (designs(), Effects());
const int8_t Nod = Built.named("nod_off"), Shines = Built.named("glow"), Turns = Built.named("turn");

const EyeDesign& eye_of(const char* file)
{
    for (int eye = 0; eye < int(designs().size()); ++eye)
        if (std::string_view(design_file(eye)) == file) return designs()[eye];
    need(false, std::string("the pack has the eye ") + file);
    return designs().front();
}

// An eye that rests, and the gestures that it makes.
struct Watched {
    Life life;
    std::array<int, Effects::Count> made{};
    std::vector<int> lasted;  // Pictures of each gesture.
    float time = 0.0f, last = -1e6f, shortest = 1e6f;

    explicit Watched(const EyeDesign& eye, uint32_t seed) : life(seed)
    {
        life.be(eye);
    }
    bool shows(int8_t effect) const
    {
        return !life.effects()[effect].over();
    }
    void step(bool rest = true, float shaken = 0.0f)
    {
        const bool before = life.gesturing();
        life.update(Refresh, rest, shaken);
        time += Refresh;
        need(!(life.gesturing() && life.casting()), "a gesture is no use of the power");
        if (!life.gesturing()) return;
        if (!before) {
            for (int8_t i = 0; i < Effects::Count; ++i) made[i] += shows(i);
            shortest = std::min(shortest, time - last), last = time;
            lasted.push_back(0);
        }
        ++lasted.back();
    }
    // On to a moment in the middle of a gesture.
    void to_a_gesture(float into)
    {
        while (life.gesturing()) step();
        while (!life.gesturing()) step(), need(time < 3600.0f, "it makes a gesture within an hour");
        for (float gone = 0.0f; gone < into; gone += Refresh) step();
        need(life.gesturing(), "the gesture is still going on");
    }
    // The same while the watch is shaken so hard.
    void to_a_gesture_while(float shaken, float into)
    {
        while (life.gesturing()) step(true, shaken);
        for (int i = 0; !life.gesturing(); ++i)
            step(true, shaken), need(i < 200, "the next one comes within three seconds");
        for (float gone = 0.0f; gone < into; gone += Refresh) step(true, shaken);
    }
};

void they_come_by_themselves()
{
    // How long it sulks when nothing cuts it short. That it may be followed by something else comes long before.
    int whole = 0;
    {
        Sulk sulk;
        Dice dice(1);
        const Times times = sulk.plan({eye_of("nagato"), 5.0f}, dice);
        sulk.begin();
        for (sulk.update(Refresh); !sulk.over(); sulk.update(Refresh)) ++whole;
        need(float(whole) * Refresh > times.over + 1.0f, "the lid of this test comes back slowly");
    }
    int nods = 0, lights = 0;
    for (uint32_t seed = 1; seed <= 12; ++seed) {
        Watched itachi(eye_of("itachi"), seed * 2654435761u), shisui(eye_of("shisui"), seed * 2654435761u);
        Watched nagato(eye_of("nagato"), seed), tomoe(eye_of("three_tomoe"), seed);
        float sunk = 0.0f;
        while (itachi.time < 1200.0f) {
            itachi.step(), shisui.step(), nagato.step(), tomoe.step();
            if (itachi.life.gesturing()) sunk = std::max(sunk, itachi.life.pose().upper);
            if (shisui.life.gesturing())
                need(shisui.life.pose().turn == 0.0f, "a gesture turns no pattern that does not turn");
        }
        need(itachi.made[Nod] > 20 && sunk > 0.7f, "it nods off now and then: " + std::to_string(itachi.made[Nod]));
        need(itachi.shortest >= 8.0f, "not more often than GestureEvery: " + std::to_string(itachi.shortest));
        need(itachi.life.habits().gesture_every == 8.0f, "that is what its character says");
        // The eye may use its power by itself while the last of a gesture is there, and cuts that short.
        const auto uncut = std::count(nagato.lasted.begin(), nagato.lasted.end(), whole);
        need(nagato.lasted.size() > 20 && uncut > 0.8f * float(nagato.lasted.size()),
             "a gesture runs out as its effect does by itself: " + std::to_string(uncut) + " of " +
                 std::to_string(nagato.lasted.size()));
        nods += shisui.made[Nod], lights += shisui.made[Shines];
        need(shisui.made[Turns] == 0, "a gesture that turns the pattern is not for an eye that does not turn");
        need(std::all_of(tomoe.made.begin(), tomoe.made.end(), [](int made) { return made == 0; }),
             "an eye without a list makes none");
    }
    const float share = float(nods) / float(lights);
    need(lights > 150 && share > 2.5f && share < 3.6f,
         "of two gestures each comes as often as its share says: " + std::to_string(share));
}

// A tap in the middle of one: it is answered at once, and what the power shows begins when the gesture has gone.
void a_tap_ends_it()
{
    Watched eye(eye_of("itachi"), 11);
    for (float into = 0.05f; into < 2.6f; into += 0.15f) {
        eye.to_a_gesture(into);
        const Pose before = eye.life.pose();
        need(eye.life.cast(), "a tap is taken while a gesture goes on");
        eye.step();
        need(eye.life.casting(), "and the power begins in the next picture");
        for (int i = 0; i < 6; ++i) eye.step();
        const Pose now = eye.life.pose();
        need(std::fabs(now.upper - before.upper) > 0.01f || now.near > before.near + 0.005f,
             "which is seen within a tenth of a second");
        // Its power shows the same effect here.
        int gone = 0, again = 0;
        while (eye.life.casting()) {
            eye.step();
            if (!eye.shows(Nod))
                ++gone;
            else if (gone > 0)
                ++again;
        }
        need(gone > 0 && again > 60, "the effect begins anew when what was left of the gesture is over: " +
                                         std::to_string(again) + " pictures, " + std::to_string(into) + " s into it");
    }
}

void all_else_ends_it()
{
    for (const float into : {0.3f, 1.4f, 2.3f}) {
        Watched eye(eye_of("itachi"), 23);
        eye.to_a_gesture(into);
        Life key = eye.life, shaken = eye.life;
        for (float time = 0.0f; time < feel::QuickEnd + 2 * Refresh; time += Refresh) key.update(Refresh, false);
        need(key.quiet() && !key.gesturing(), "a key ends a gesture as it ends everything");
        shaken.update(Refresh, true, 1.0f);
        need(shaken.fighting(), "shaking is answered in the same picture");
        for (float time = 0.0f; time < 0.6f; time += Refresh) shaken.update(Refresh, true, 1.0f);
        need(!shaken.gesturing() && shaken.effects().left() == 0.0f, "and the gesture goes");

        Watched looks(eye_of("shisui"), 23);
        looks.to_a_gesture(0.1f);
        looks.life.touch({true, false, {-0.6f, 0.0f}});
        looks.step();
        for (float time = 0.0f; time < 0.6f; time += Refresh)
            looks.life.touch({true, true, {-0.6f, 0.0f}}), looks.life.update(Refresh, true);
        need(!looks.life.gesturing() && looks.life.pose().look.x < -0.3f,
             "a finger ends it, and the eye looks at that");
    }
}

// Its answer to shaking is its gesture, again and again until it is over.
void it_answers_with_one()
{
    constexpr float Weak = 0.3f;
    const auto seconds   = [](Watched& eye, float time, float shaken) {
        for (float gone = 0.0f; gone < time; gone += Refresh) eye.step(true, shaken);
    };
    for (uint32_t seed = 1; seed <= 20; ++seed) {
        Watched eye(eye_of("sasuke"), seed * 2654435761u);
        seconds(eye, 40.0f, 0.0f);
        need(eye.lasted.empty(), "it makes none by itself");
        while (eye.life.casting()) eye.step();  // Its power would end first.
        for (int i = 0; i < 40; ++i) eye.step(true, Weak);
        need(eye.life.answering() && eye.life.gesturing(), "it begins soon after the shaking does");
        float sunk = 0.0f, off = 0.0f;
        for (float gone = 0.0f; gone < 20.0f; gone += Refresh) {
            eye.step(true, Weak);
            need(!eye.life.fighting() && !eye.life.casting(), "it does nothing else");
            sunk = std::max(sunk, eye.life.pose().upper);
            if (!eye.life.gesturing()) off = std::max(off, std::fabs(eye.life.pose().look.x));
        }
        need(eye.made[Nod] >= 5 && sunk > 0.7f, "one after another: " + std::to_string(eye.made[Nod]));
        need(off < 0.001f, "and looks at you between two");
        // Nobody shakes it any more, somewhere in one: it makes that to its end, and then comes what AfterShake says.
        eye.to_a_gesture_while(Weak, 0.1f * float(seed));
        const int made = eye.made[Nod], whole = eye.lasted.front();
        while (eye.life.gesturing()) eye.step();
        need(eye.lasted.back() == whole, "the last one is not cut short: " + std::to_string(eye.lasted.back()) +
                                             " pictures of " + std::to_string(whole));
        bool blinked = false;
        for (float gone = 0.0f; gone < 3.0f; gone += Refresh) eye.step(), blinked |= eye.life.pose().upper == 1.0f;
        need(blinked && eye.made[Nod] == made && !eye.life.answering(), "it blinks, and makes no other one");
        // Hard shaking is something else, and comes at once.
        eye.to_a_gesture_while(Weak, 0.1f * float(seed));
        int pictures = 0;
        while (!eye.life.fighting() && ++pictures < 200) eye.step(true, 1.0f);
        need(float(pictures) * Refresh < 1.2f, "shaken hard it fights, also in the middle of one");
        seconds(eye, 1.5f, 1.0f);  // Its last bit goes as slowly as it does by itself.
        need(!eye.life.gesturing(), "and the gesture goes");

        // A tap is answered while it is shaken, and the gestures go on after that.
        Watched taps(eye_of("sasuke"), seed);
        seconds(taps, 5.0f, 0.0f), seconds(taps, 1.0f, Weak);
        need(taps.life.cast(), "it takes a tap while it is shaken");
        taps.step(true, Weak);
        need(taps.life.casting(), "and uses its power at once");
        while (taps.life.casting()) taps.step(true, Weak);
        const int before = taps.made[Nod];
        seconds(taps, 6.0f, Weak);
        need(taps.made[Nod] > before, "then it goes on with its gestures");

        // One that can show none of its gestures is not moved.
        Watched stuck(eye_of("madara"), seed);
        seconds(stuck, 5.0f, 0.0f), seconds(stuck, 2.0f, Weak);
        const Pose still = stuck.life.pose();
        for (int i = 0; i < 300; ++i) {
            stuck.step(true, Weak);
            const Pose now = stuck.life.pose();
            need(std::fabs(now.upper - still.upper) < 0.01f && now.look == still.look && now.near == 0.0f &&
                     stuck.life.answering(),
                 "without a gesture that it can show it is unmoved");
        }
    }
}

// Shaking that gets hard is seen at once, also by an eye that has the same answer to any shaking: the gesture that it
// makes goes, and the answer begins anew. Weak shaking lets it end.
void hard_shaking_breaks_one_off()
{
    constexpr float Weak = 0.3f, Hard = 1.0f;
    for (uint32_t seed = 1; seed <= 20; ++seed) {
        for (const bool shaken : {false, true}) {
            Watched weak(eye_of("sarada"), seed * 2654435761u);
            const float into = 0.08f * float(seed);
            shaken ? weak.to_a_gesture_while(Weak, into) : weak.to_a_gesture(into);
            Watched hard = weak;
            while (weak.life.gesturing()) weak.step(true, Weak);
            const int whole = weak.lasted.back();
            need(whole > 200, "weak shaking lets it end");
            // It takes a moment until the shaking counts as hard, and a fifth of a second until the lid is up.
            const int made = hard.made[Nod];
            float gone     = 0.0f;
            while (hard.life.gesturing()) hard.step(true, Hard), gone += Refresh;
            need(gone < 1.3f && hard.lasted.back() < whole, "hard shaking breaks it off: " + std::to_string(gone));
            for (gone = 0.0f; hard.made[Nod] == made; gone += Refresh) hard.step(true, Hard);
            need(gone < 2.0f, "and the answer begins: " + std::to_string(gone));
            // It is broken off once, and not each one again.
            while (hard.made[Nod] < made + 3) hard.step(true, Hard);
            need(hard.lasted[hard.lasted.size() - 2] == whole, "the gestures of the answer are whole");
        }
    }
}

// Only a gesture that glows is work: Life::heavy().
void a_light_is_heavy()
{
    Watched eye(eye_of("shisui"), 5);
    int nods = 0, lights = 0;
    while (nods < 5 || lights < 5) {
        eye.to_a_gesture(0.2f);
        const bool lit = eye.shows(Shines);
        if (!lit && eye.life.pose().glow > 0.0f) continue;  // Its own light from before is still going out.
        ++(lit ? lights : nods);
        need(eye.life.heavy() == lit, lit ? "a gesture that glows is one of the heavy scenes" : "a nod is none");
    }
}

// An eye that is asked for its lists says the same as its file.
void the_lists_are_read()
{
    const auto moves = [](const char* file) { return Effects::listed(eye_of(file), On::Rest, Does::Gesture).share; };
    need(moves("itachi")[Nod] == 1 && moves("shisui")[Nod] == 3 && moves("shisui")[Turns] == 9,
         "the shares are those of the file");
    need(Effects::listed(eye_of("shisui"), On::Tap).share[Nod] == 0, "a gesture is not on the list of the power");
    // This the build says of its own pack. A pack that comes from a file has names for the engine to look up.
    need(characters::Live || characters::NotBuilt[characters::place_of(eye_of("nagato"))] == "Cero",
         "a gesture that the pack does not build is found");
}

}  // namespace

int main()
{
    the_lists_are_read();
    they_come_by_themselves();
    a_tap_ends_it();
    all_else_ends_it();
    it_answers_with_one();
    hard_shaking_breaks_one_off();
    a_light_is_heavy();
    std::puts("ok");
}
