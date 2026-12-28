/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The list of effects of a character (engine/kinds/listed.h), in a pack whose eyes have seven of them
// (tests/packs/own_lists). An eye shows nothing that is not on the list of its character: not first, not after another
// effect, not together with one, and not at the end. What is on it comes as often as the list says.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../main/apps/app_eyes/effects/effects.h"
#include "eye_pictures.h"
#include <map>
#include <set>
#include <string>

using namespace eyes;

namespace {

constexpr int Uses = 6000;

// What is no list is refused when the character is compiled.
constexpr Listed Good[] = {{"Glow", 2}, {"Turn"}}, Twice[] = {{"Glow"}, {"Turn"}, {"Glow"}};
constexpr Listed More[] = {{"Glow"}, {NoEffect}}, Never[] = {{"Glow", 0}}, Every[] = {{EveryEffect}};
static_assert(sound_list(Good) && sound_list(Every), "a list that says what it means is one");
static_assert(!sound_list(Twice), "a list names an effect once");
static_assert(!sound_list(More), "a list with an effect is not none");
static_assert(!sound_list(Never), "what never comes is not on a list");

// A build has room for as many effects as it names, whatever their number is, and for no more.
constexpr std::string_view Forty =
    "a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, "
    "c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, d0, d1, d2, d3, d4, d5, d6, d7, d8, d9";
static_assert(SharesOf<names_in(Forty)>::Room == 40, "forty effects have forty places");
constexpr Listed Late[] = {{"a3"}, {.effect = "d9", .share = 7, .closes_of = 5}};
constexpr auto LateOnes = shares_in<SharesOf<names_in(Forty)>>(Late, Forty);
constexpr auto EveryOne = shares_in<SharesOf<names_in(Forty)>>(Every, Forty);
static_assert(LateOnes.share[3] == 1 && LateOnes.share[39] == 7 && LateOnes.closes_of[39] == 5 &&
                  LateOnes.share[38] == 0,
              "the last of forty effects is found as the first ones are");
static_assert(EveryOne.every && EveryOne.share[0] == 1 && EveryOne.share[39] == 1, "every one of forty is every one");
static_assert(Shares::Room == Effects::Count, "a character has a share for each effect that there can be, and no more");

// So many uses of the power of an eye, one after the other.
struct Counted {
    std::map<std::string, int> first, any, last;  // How often each effect begins a use, is in it, and is its last.
    std::set<std::string> names;
    int empty = 0, twice = 0, ends_with_two = 0;
};
const EyeDesign& eye_of(const char* file)
{
    const int at = place_in(Order, file);
    need(at >= 0, std::string("the pack of this test has the eye ") + file);
    return designs()[at];
}
// The name that an effect has in its description. One that comes from the file has only that of the lists, and stands
// for the one that the build has by that name.
std::string name_of(const Effects& effects, int which)
{
    for (int i = 0; which >= Effects::Built && i < Effects::Built; ++i)
        if (name_in(EYES_TEXT(EYES_EFFECTS), i) == effects[which].name()) return effects[i].name();
    return effects[which].name();
}
Counted count(const char* file)
{
    const EyeDesign& eye = eye_of(file);
    const Effects effects;
    Dice dice(11);
    Counted all;
    int8_t last = Effects::None;
    for (int use = 0; use < Uses; ++use) {
        const Effects::Program program = effects.pick(eye, On::Tap, last, dice);
        if (program.count == 0) {
            ++all.empty;
            continue;
        }
        for (int i = 0; i < program.count; ++i) {
            const std::string name = name_of(effects, program.parts[i].effect);
            ++all.any[name], all.names.insert(name);
        }
        const int8_t first = program.parts[0].effect;
        all.twice += first == last;
        ++all.first[name_of(effects, first)];
        ++all.last[name_of(effects, program.parts[program.count - 1].effect)];
        last = first;
    }
    return all;
}
void has(const char* file, const std::set<std::string>& names)
{
    const Counted all = count(file);
    std::string found;
    for (const std::string& name : all.names) found += " " + name;
    need(all.names == names,
         std::string(file) + " shows what its character has on its list, and nothing else: it shows" + found);
}
bool about(int count, float part)
{
    return std::fabs(count - part * Uses) < 0.03f * Uses;
}

// What a life shows in the pose, for a while in which it is asked for its power again and again.
struct Seen {
    bool glow = false, split = false, turn = false, negative = false, blood = false, stare = false;
};
Seen lives(const char* file)
{
    Life life(5);
    life.be(eye_of(file));
    Seen seen;
    for (int picture = 0; picture < int(90.0f / Refresh); ++picture) {
        life.cast();
        life.update(Refresh, true);
        const Pose pose = life.pose();
        seen.split |= pose.split != 0.0f, seen.turn |= pose.turn != 0.0f, seen.glow |= pose.glow > 0.0f;
        seen.negative |= pose.negative.to > 0.0f, seen.blood |= pose.blood.to > 0.0f, seen.stare |= pose.near > 0.01f;
    }
    return seen;
}

}  // namespace

int main()
{
    const Effects effects;
    // An eye whose character says no list has all that it can show, each as often as the others.
    has("madara", {"turn", "afterimage", "glow", "negative"});
    need(count("madara").twice == 0, "without a list nothing comes twice running");

    has("itachi", {"glow"});
    need(count("itachi").empty == 0, "an eye with one effect shows it every time");
    need(effects[effects.named("blood")].fits(eye_of("itachi")) &&
             !effects.shows(effects.named("blood"), eye_of("itachi")),
         "an eye does not bleed if its character does not have that on its list, also if it can");

    // Six parts of eight. After one of the others it does not come again at once, so it is a little more than that; and
    // one of the two small ones never comes twice running, but the large one does.
    const Counted mostly = count("sasuke");
    has("sasuke", {"turn", "afterimage", "glow"});
    need(mostly.first.at("turn") > 0.72f * Uses && mostly.first.at("turn") < 0.84f * Uses,
         "what has six shares of eight comes about so often: " + std::to_string(mostly.first.at("turn")) + " of " +
             std::to_string(Uses));
    need(std::abs(mostly.first.at("glow") - mostly.first.at("afterimage")) < 0.03f * Uses,
         "equal shares come equally often");
    need(mostly.twice > Uses / 2, "what an eye mostly shows may come twice running");

    has("nagato", {"ring_push", "glow"});  // The turn goes with the push of the rings, and is not on the list.

    const Counted ends = count("shisui");
    has("shisui", {"turn", "negative"});
    need(about(ends.last.at("negative"), 0.5f) && ends.first.count("negative") == 0,
         "an effect that closes the power comes as often as the list says, and at the end: " +
             std::to_string(ends.last.at("negative")) + " of " + std::to_string(Uses));
    const Counted only = count("sasuke_eternal");
    has("sasuke_eternal", {"blood"});
    need(only.empty == 0 && only.first.at("blood") == Uses,
         "an effect that closes the power is all there is, if the list has no other");

    has("izuna", {});
    need(count("izuna").empty == Uses, "a list with the word none is no effect");
    has("sarada", {"glow", "afterimage"});
    // This the build says of its own pack. A pack that comes from a file has names for the engine to look up.
    need(characters::Live || (characters::NotBuilt[characters::place_of(eye_of("sarada"))] == "Cero" &&
                              characters::NotBuilt[characters::place_of(eye_of("sasuke"))].empty()),
         "what a list names and the pack does not build is known by its name");

    // A film may ask for any effect that the eye can show, also for one that is not on the list.
    Dice dice(3);
    const Effects::Program wish = effects.pick(eye_of("itachi"), On::Tap, Effects::None, dice, effects.named("turn"));
    need(wish.count == 1 && wish.parts[0].effect == effects.named("turn"), "who asks for one effect gets it");

    // And the life of an eye shows it so.
    const Seen none = lives("izuna"), one = lives("nagato"), blood = lives("sasuke_eternal");
    need(none.stare && !none.split && !none.turn && !none.negative && !none.blood,
         "a tap still makes an eye without an effect look at you");
    need(!one.turn && !one.split && !one.negative && !one.blood && one.glow,
         "an eye shows its list, and nothing else, as it lives");
    need(blood.blood && !blood.turn && !blood.split && !blood.negative,
         "an eye whose one effect is an ending shows that");
    std::puts("ok");
}
