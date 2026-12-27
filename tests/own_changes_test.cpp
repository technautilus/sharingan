/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The changes that a file brings, in a build that takes them (engine/kinds/own_change.h, changes/changes.h): the watch
// as it comes, with its six changes, is given others. That a file shows the same as the build of its pack is asked by
// the tests own_changes_*, which compare films. Here is what those cannot see:
//
//   - Which change a name is, if the file and the build both have one.
//   - A file that says nothing of changes, or names none for all, has a quiet one, and never those of the build.
//   - A change that two eyes cannot have is passed over.
//   - The pace: an even 30 from the first picture of a change to its last, also with a finger on the glass.
//   - It may take the light from the iris, which none of the build does.
//   - A file of a stranger: whatever is sound may be drawn. The dice write changes, the eyes go through them, and the
//     compiler watches the memory.
#include "eye_pictures.h"
#include "../main/apps/app_eyes/take_words.h"
#include <cmath>

// Whoever gives an eye its looks and its character is the test. They are those of the build, but for the changes that
// an eye names, and whether it turns.
namespace {
eyes::Places named;
const eyes::EyeDesign* names = nullptr;  // The one eye that does.
bool still                   = false;    // No eye turns.
}  // namespace
const eyes::Style& eyes::styles::given(const EyeDesign& eye)
{
    return built(eye);
}
const eyes::Style& eyes::styles::given_pack()
{
    return All[0];
}
const eyes::Habits& eyes::characters::given(const EyeDesign& eye)
{
    static Habits quiet;
    quiet       = built(eye);
    quiet.turns = 0;
    return still ? quiet : built(eye);
}
const eyes::Shares& eyes::characters::given_shares(const EyeDesign& eye)
{
    return built_shares(eye);
}
const eyes::Shares& eyes::characters::given_moves(const EyeDesign& eye)
{
    return built_moves(eye);
}
const eyes::Places& eyes::characters::given_ways(const EyeDesign& eye)
{
    static constexpr Places Nothing{};
    return &eye == names ? named : Nothing;
}

using namespace eyes;
using changes::name_of, changes::Roster;

namespace {

const EyeDesign& eye_of(const char* file)
{
    return designs()[place_in(Order, file)];
}
void give(std::span<const OwnChange> all, std::string_view common = {}, bool even = true)
{
    const ChangesOfFile file{all, common, even};
    take_changes(&file);
}

Change slow(float turn = 0.0f)
{
    return {.turn = turn, .pace = 7.0f, .bounce = 0.0f, .shutter = feel::Shutter};
}

void a_name_is_that_of_the_file()
{
    const Named list[] = {{"Mine"}, {"Tomoe"}, {"Nobody's"}, {"Rings"}, {"Mine"}};
    const int tomoe = place_in(EYES_TEXT(EYES_CHANGES), "Tomoe"), rings = place_in(EYES_TEXT(EYES_CHANGES), "Rings");
    take_changes(nullptr);
    Places places = places_given(list);
    need(places.at[0] == tomoe && places.at[1] == rings && places.at[2] == Places::None,
         "without a file a name is that of the build, and one that it does not have is passed over");
    const std::array<OwnChange, 2> all = {{{"Tomoe", slow()}, {"Mine", slow()}}};
    give(all);
    places = places_given(list);
    need(places.at[0] == Roster::Count + 1 && places.at[1] == Roster::Count && places.at[2] == rings &&
             places.at[3] == Places::None,
         "a name is that of the file before that of the build, and is asked once");

    const EyeDesign &one = eye_of("one_tomoe"), &three = eye_of("three_tomoe"), &eternal = eye_of("sasuke_eternal");
    names = &one, named = places;
    const changes::Pick pick = changes::between(one, three), back = changes::between(three, one);
    need(&pick.change == &all[1].how && name_of(pick.change) == "Mine" && !pick.backward, "an eye gets what it names");
    need(&back.change == &all[1].how && back.backward, "and the same one back, in a mirror");
    const Named own[] = {{"Rings"}};
    named             = places_given(own);
    need(&changes::between(one, three).change == &changes::Rings::How, "one that only the build has is that of it");
    names = nullptr;
    need(name_of(changes::between(three, eternal).change).empty(), "an eye that names none has none of these");
    take_changes(nullptr);
    need(name_of(changes::between(three, eternal).change) == "Awakening", "without the file the build has its own again");
}

// Every two eyes of the watch, there and back.
template <typename Asked>
void every_two(const Asked& asked)
{
    for (const EyeDesign& from : designs())
        for (const EyeDesign& to : designs())
            if (&from != &to) asked(from, to, changes::between(from, to));
}

void nothing_is_taken_from_the_build()
{
    // A file from before there were changes in it, one with changes of which none is for all, and one that nobody asks
    // for.
    const std::array<OwnChange, 1> mine = {{{"Tomoe", slow(3.0f)}}};
    for (const bool some : {false, true}) {
        give(some ? std::span<const OwnChange>(mine) : std::span<const OwnChange>());
        every_two([&](const EyeDesign& from, const EyeDesign& to, const changes::Pick& pick) {
            need(pick.change.turn == 0.0f && pick.needs == Needs::Nothing && !limits::wrong(pick.change),
                 "eyes for which the file says nothing have a quiet change, which does not turn");
            need(pick.backward == (upward(from, to) == Way::Backward), "and the way back is a mirror");
        });
        need(changes::plain(true).turn == 0.0f, "so has one that finds not on the screen what it needs");
    }
    // With the mark the engine is asked which eyes it is for, and the numbers are those of the file.
    std::array<OwnChange, 2> asked = {{{"Tomoe", slow(3.0f), true}, {"Common", slow(1.0f)}}};
    give(asked, "Common");
    int its = 0, others = 0;
    every_two([&](const EyeDesign& from, const EyeDesign& to, const changes::Pick& pick) {
        const bool meant =
            changes::Tomoe::between(from, to, Roster::numbers(place_in(EYES_TEXT(EYES_CHANGES), "Tomoe"))) != Way::None;
        need(name_of(pick.change) == asked[meant ? 0 : 1].name && pick.change.pace == 7.0f,
             "each has its own, and all others the common one");
        meant ? ++its : ++others;
    });
    need(its > 0 && others > 0, "both are there");
    // If nothing turns, a change goes without its turn, and one that lives by it gives way to the quiet one.
    still = true;
    every_two([&](const EyeDesign&, const EyeDesign&, const changes::Pick& pick) {
        need(pick.change.turn == 0.0f && !name_of(pick.change).empty(), "it is the same one without its turn");
    });
    for (OwnChange& one : asked) one.how.smear = 1.0f, one.how.rings = {0.4f, 0.6f}, one.how.dissolve = 0.2f;
    every_two([&](const EyeDesign&, const EyeDesign&, const changes::Pick& pick) {
        need(pick.change.smear == 0.0f && name_of(pick.change).empty(), "no blur stands in an eye that does not turn");
    });
    still = false;
}

// Shapes that join a pattern need an eye that has that pattern, whatever name the change has.
void not_every_two_can_have_it()
{
    Change joins                       = slow(2.0f);
    joins.guests                       = {0.2f, 0.8f};
    const std::array<OwnChange, 1> all = {{{"Mine", joins}}};
    give(all);
    const Named list[] = {{"Mine"}};
    named              = places_given(list);
    int can = 0, cannot = 0;
    for (const EyeDesign& eye : designs()) {
        names = &eye;
        for (const EyeDesign& other : designs()) {
            if (&other == &eye) continue;
            const changes::Pick pick = changes::between(eye, other);
            const bool grown = contains(eye, other), grows = contains(other, eye);
            need((name_of(pick.change) == "Mine") == (grown || grows),
                 "only an eye and what it has grown into have it");
            if (grown || grows)
                need(pick.needs == Needs::Own && pick.backward == grown, "and it runs towards the greater");
            grown || grows ? ++can : ++cannot;
        }
    }
    need(can > 0 && cannot > 0, "both are there");
    names = nullptr;
}

// An eye that is played as the watch plays it: each picture goes on by the refreshes that it has.
struct Played {
    std::unique_ptr<EyeScreen> screen;
    uint32_t now = 1000;
    bool finger  = false;
    int across   = 100;

    bool picture(Picture* seen = nullptr)
    {
        const bool at_30 = screen->at30();
        now += at_30 ? 34 : 17;
        if (finger) across += 9;
        screen->touch(finger, across, 300, now);
        const float seconds = (at_30 ? 2 : 1) * Refresh;
        if (seen)
            draw(*screen, *seen, seconds);
        else
            screen->update(seconds);
        return at_30;
    }
};

void the_pace_is_even()
{
    const std::array<OwnChange, 1> all = {{{"Mine", slow(2.0f)}}};
    for (const bool even : {true, false}) {
        give(all, "Mine", even);
        Played played{std::make_unique<EyeScreen>(place_in(Order, "one_tomoe"))};
        int pictures = 0;
        // All pictures until the change is over have the pace of the file, and the first after it has the usual one.
        const auto through = [&](const char* what, int until = 1000) {
            for (pictures = 0; pictures < until && (pictures == 0 || played.screen->figure().changing()); ++pictures) {
                need(played.picture() == even, std::string("the whole change has one pace: ") + what);
                if (pictures == 0) need(played.screen->figure().way() > 0.0f, "a key is seen in the next picture");
            }
            need(pictures > 5, "the change was seen");
        };
        played.picture();  // The first one is black: the eye is only made in it.
        through("the eye opens");
        for (int i = 0; i < 60; ++i) need(!played.picture(), "at rest it has the pace of the eye");
        played.screen->step(1), through("a key");
        need(!played.picture(), "after it the eye has its own pace");
        played.screen->step(1), through("a key in the middle of another", 6);
        played.screen->step(1), through("the second key");
        need(!played.picture(), "and after two of them");
        // A finger turns the pattern, and the change goes on beside it, in its own pace and for its own time.
        played.screen->step(1), through("without a finger");
        const int alone = pictures;
        played.finger = true, played.across = 100;
        played.screen->step(1), through("a finger turns the pattern");
        need(std::abs(pictures - alone) <= 1, "a finger makes a change neither longer nor shorter");
        need(played.screen->figure().turnedByHand() != 0.0f, "and the pattern goes with it");
        need(!played.picture(), "under a finger, too, the pace of the eye comes back");
    }
}

// None of the changes of this build takes light from the iris, and one of a file may.
void one_may_take_the_light()
{
    static_assert(Roster::Darkens);
    long lit[2];
    for (const bool dark : {false, true}) {
        std::array<OwnChange, 1> all = {{{"Mine", slow()}}};
        if (dark) all[0].how.dark = 1.0f, all[0].how.darkened = {0.0f, 0.6f}, all[0].how.dissolve = 0.2f;
        give(all, "Mine");
        Played played{std::make_unique<EyeScreen>(place_in(Order, "itachi"))};
        for (int i = 0; i < 260; ++i) played.picture();
        played.screen->step(1);
        Picture picture;
        while (played.screen->figure().way() < 0.3f || played.screen->figure().way() == 1.0f) played.picture(&picture);
        need(played.screen->figure().way() < 0.6f, "a picture in the middle of it was drawn");
        lit[dark] = std::count_if(picture.begin(), picture.end(), [](uint16_t pixel) { return pixel != 0; });
    }
    need(lit[0] > 1000 && lit[1] == 0, "the iris is as dark as the change says");
}

// Eyes with changes of the dice. Whatever the check lets through ends in time, with the right eye.
void a_stranger_may_write_what_is_sound(int count)
{
    Dice dice(20261228);
    Picture picture;
    int drawn = 0, thrown = 0, long_ones = 0;
    long lit         = 0;  // Of the last picture of each.
    const auto part  = [&] { return dice.between(0.0f, 1.0f); };
    const auto piece = [&] {
        const float one = part(), other = part();
        return Span{std::min(one, other), std::max(one, other)};
    };
    const auto one_in = [&](uint32_t many) { return dice.next() % many == 0; };
    while (drawn < count) {
        ++thrown;
        Change how = slow();
        if (!one_in(3)) how.turn = dice.between(0.0f, limits::MostTurn);
        how.pace     = dice.between(limits::SlowestPace, limits::FastestPace);
        how.bounce   = one_in(2) ? dice.between(0.0f, 0.49f) : 0.0f;
        how.pull     = dice.between(0.0f, 0.99f);
        how.flare    = part();
        how.morph    = piece();
        how.shutter  = dice.between(0.01f, 1.0f);
        how.dissolve = one_in(2) ? part() : 0.0f;
        if (one_in(3)) how.smear = dice.between(0.0f, limits::FullTurn), how.rings = piece();
        if (one_in(3)) {
            how.pupil   = dice.between(0.0f, feel::Reach);
            how.swell   = dice.between(0.0f, feel::Reach - how.pupil);
            how.swollen = piece();
        }
        if (one_in(4)) how.guests = piece();
        if (one_in(3)) how.swing = dice.between(-limits::FullTurn, limits::FullTurn);
        if (one_in(4)) how.colours = Colours::Ripples;
        how.spread   = piece();
        how.in_place = one_in(4);
        if (one_in(4)) how.sink = piece();
        if (one_in(3)) how.dark = part(), how.darkened = piece();
        if (limits::wrong(how)) continue;
        if (limits::too_long(how)) {
            ++long_ones;
            continue;
        }
        const std::array<OwnChange, 1> all = {{{"Mine", how}}};
        give(all, needs_of(how) == Needs::Nothing ? "Mine" : "");
        const int eye      = int(dice.next() % designs().size());
        const Named list[] = {{"Mine"}};
        named = places_given(list), names = &designs()[eye];
        still = one_in(4);
        Played played{std::make_unique<EyeScreen>(eye)};
        for (int i = 0; i < 260; ++i) played.picture();  // It opens.
        for (const int step : {1, -1}) {
            played.screen->step(step);
            float seconds = 0.0f;
            for (int i = 0; i == 0 || played.screen->figure().changing(); ++i) {
                played.picture(i % 3 == 0 ? &picture : nullptr), seconds += 2 * Refresh;
                need(seconds <= limits::LongestChange + 0.1f, "a change that the check lets through ends in time");
            }
            need(played.screen->figure().formed(), "with the whole eye");
        }
        // And with keys that do not wait.
        for (int i = 0; i < 4; ++i) {
            played.screen->step(one_in(2) ? 1 : -1);
            for (uint32_t k = dice.next() % 12; k > 0; --k) played.picture(k % 3 == 0 ? &picture : nullptr);
        }
        float seconds = 0.0f;
        for (; played.screen->figure().changing(); seconds += 2 * Refresh) {
            played.picture();
            need(seconds < 2 * limits::LongestChange, "and after quick keys the eye comes to rest");
        }
        ++drawn;
        lit += std::count_if(picture.begin(), picture.end(), [](uint16_t pixel) { return pixel != 0; });
    }
    names = nullptr, still = false;
    need(lit > 10000L * drawn, "the eyes are seen in the pictures");
    need(long_ones > 0, "some of what the dice write takes too long");
    std::printf("dice: %d changes drawn of %d written, %d of which take too long, %ld pixels lit in a picture\n", drawn,
                thrown, long_ones, lit / drawn);
}

}  // namespace

int main(int count, char** arguments)
{
    a_name_is_that_of_the_file();
    nothing_is_taken_from_the_build();
    not_every_two_can_have_it();
    the_pace_is_even();
    one_may_take_the_light();
    a_stranger_may_write_what_is_sound(count > 1 ? std::atoi(arguments[1]) : 300);
}
