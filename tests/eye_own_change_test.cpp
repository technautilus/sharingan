/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An eye whose character names its own change into the next eye: the list Changes (engine/kinds/listed.h). Built with
// the pack tests/packs/own_changes, and once more as a watch whose characters name none, with the file of that pack.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>

using namespace eyes;
using changes::Roster;

namespace {

const EyeDesign& eye(const char* name)
{
    return designs()[eye_named(name)];
}

// Two eyes have this change, there and back, and with its turn or without it.
void have(const char* one, const char* other, const Change& change, bool turns, const char* why)
{
    const changes::Pick there = changes::between(eye(one), eye(other)), back = changes::between(eye(other), eye(one));
    const std::string who = std::string(one) + " and " + other + ": " + why;
    need(changes::name_of(there.change) == changes::name_of(change) && !changes::name_of(change).empty(), who);
#ifdef EYES_CHARACTERS_LIVE
    need(Roster::place(there.change) < 0, who + ", and it is that of the file");
#endif
    need(&there.change == &back.change && there.backward != back.backward && there.needs == back.needs,
         who + ", and the way back is the same one");
    need(characters::both_turn(eye(one), eye(other)) == turns && there.change.turn == (turns ? change.turn : 0.0f),
         who + ", and whether it turns");
}

void named()
{
    using namespace changes;
    need(eye("itachi").white && eye("three_tomoe").white &&
             Kindle::between(eye("itachi"), eye("sasuke"), {}) == Way::None,
         "by its own rule Kindle is not for these eyes");
    have("itachi", "sasuke", Kindle::How, true, "the lesser one names Kindle, and is asked before the other");
    have("three_tomoe", "itachi", Kindle::How, true, "the lesser one names none, and the greater one Kindle");
    have("itachi", "sasuke_eternal", Kindle::How, true,
         "what the lesser one names goes before what they have grown into");
    have("sasuke", "sasuke_eternal", Bloom::How, true, "it has no blades for Snap, and names Bloom next");
    have("nagato", "itachi", Kindle::How, true, "a name goes before the first of the pack");
}

// What an eye names and cannot have is passed over, and then the list of the pack decides.
void not_had()
{
    using namespace changes;
    have("three_tomoe", "sasuke_eternal", Awakening::How, true,
         "Eternal is not for them, although one of them names it");
    have("shisui", "sasuke_eternal", Bloom::How, false,
         "one of them does not turn, and gets no Rings although it names them");
    have("one_tomoe", "three_tomoe", Tomoe::How, true, "nobody names one");
    have("one_tomoe", "nagato", Ripples::How, true, "nobody names one");
}

// The key shows it: there, back, and in the middle of it.
void shown()
{
    const int from    = eye_named("three_tomoe");
    const auto screen = std::make_unique<EyeScreen>(from);
    Picture picture;
    const auto run = [&](int pictures) {
        for (int i = 0; i < pictures; ++i) draw(*screen, picture);
    };
    run(300);
    for (const int step : {1, -1}) {
        screen->step(step);
        need(screen->figure().change().dark == changes::Kindle::How.dark, "the light goes out");
        run(200);
        need(screen->current() == from + (step > 0) && screen->figure().resting(), "and the other eye is there");
    }
    screen->step(1);
    run(8);
    screen->step(1);
    need(screen->figure().change().dark == changes::Kindle::How.dark, "also with a key in the middle of it");
    run(200);
    need(screen->current() == eye_named("sasuke") && screen->figure().resting(), "and the last eye is there");
}

}  // namespace

int main()
{
    static_assert(characters::NameWays);
#ifdef EYES_CHARACTERS_LIVE
    static_assert(!characters::names_ways(), "all that is seen here is said by the file");
#endif
    named();
    not_had();
    shown();
    std::puts("ok");
}
