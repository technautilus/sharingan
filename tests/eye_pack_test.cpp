/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What every pack must keep (main/apps/app_eyes/packs/), whatever it names. The test is built once for every folder
// there, and for the eye as the build has chosen it: a new pack is tested without a line anywhere.
//
// It says that a pack is whole: it has eyes, the keys go through them, and each of them lives, fights and uses its
// power in pictures that the panel can show. What those pictures cost on the watch, in time and in fast memory, no
// test on the computer can say: a pack is measured there before its README calls it measured.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../main/apps/app_eyes/engine/model/eye_order.h"
#include "../main/apps/app_eyes/engine/model/words.h"
#include "eye_pictures.h"
#include "eye_unfit.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>
#include <string>
#include <string_view>

using namespace eyes;
using changes::Roster;

namespace {

// The eyes: at least one, none of them twice, and the watch begins with one of them.
void named()
{
    const int count = int(designs().size());
    need(count > 0, "EYES_ORDER names no eye.");
    assert(FirstEye >= 0 && FirstEye < count && names_in(Order) == count);
    for (int a = 0; a < count; ++a) {
        assert(name_in(Order, a) == design_file(a));
        for (int b = 0; b < a; ++b)
            need(std::string_view(design_file(a)) != design_file(b),
                 std::string("EYES_ORDER names the eye ") + design_file(a) + " twice.");
    }
    std::printf("%d %s, and the watch begins with %s\n", count, count == 1 ? "eye" : "eyes", design_file(FirstEye));
}

// If the pack has kinds, every eye is of one of them: the price of its power and its place among the others hang on that.
// Its tags are looked at by tools/eyes/bake_eyes.py --check, which can still read the words.
void of_a_kind()
{
    if (names_in(KindWords) == 0) return;
    for (int eye = 0; eye < int(designs().size()); ++eye)
        need(designs()[eye].kind < names_in(KindWords), std::string("the eye ") + design_file(eye) +
             " is of no kind that EYES_KINDS lists: " + std::string(KindWords) + ".");
}

// Every word that an effect or a change of the pack asks for is one that the pack lists. A misspelt word would be no fault to
// the engine: the effect would never be seen, and nobody would say why.
void its_own_words()
{
    const auto listed = [](const std::string& who, bool there, const char* words, const char* list, std::string_view has) {
        need(there, who + " asks for \"" + words + "\", and " + list + " does not list that: it has \"" + std::string(has) +
                        "\". Is the word misspelt, or does the pack need it, or not need who asks?");
    };
    int asked = 0;
    [&]<typename... Kinds>(const std::tuple<Kinds...>*) {
        const auto look = [&]<typename Kind>(const Kind& effect) {
            if constexpr (requires { Kind::Words; }) {
                listed(std::string("the effect ") + effect.name(), (Kind::numbers() & NoTag) == 0, Kind::Words, "EYES_TAGS", TagWords);
                asked += Kind::Words[0] != 0;
            }
        };
        (look(Kinds()), ...);
    }(static_cast<const Effects::Roster*>(nullptr));
    for (int i = 0; i < Roster::Count; ++i) {
        const AskedWords& words = Roster::Words[i];
        const Numbers& numbers  = Roster::numbers(i);
        const std::string who   = "the change at place " + std::to_string(i + 1) + " of EYES_CHANGES";
        listed(who, words.kind[0] == 0 || numbers.kind != NoKind, words.kind, "EYES_KINDS", KindWords);
        listed(who, (numbers.tags & NoTag) == 0, words.tags, "EYES_TAGS", TagWords);
        asked += words.kind[0] != 0 || words.tags[0] != 0;
    }
    std::printf("%d effects and changes ask for words, and the pack has them\n", asked);
}

// Every eye has a power. An eye whose character says no list has all effects of the pack that it can show: then it
// needs two that come first, or it would show the same one every time. A character with a list of its own has chosen:
// one is enough, or none if it says so. All that it names must be built. And what the lists carry for nothing is told:
// an effect that no eye of the pack can show, a change that no two of them get.
void used()
{
    const auto all    = designs();
    const auto screen = std::make_unique<EyeScreen>(FirstEye);
    const Effects& effects = screen->life().effects();
    for (std::size_t place = 0; place < characters::NotBuilt.size(); ++place)
        need(characters::NotBuilt[place].empty(),
             "a character of the pack, " +
                 (place == 0 ? std::string(EYES_TEXT(EYES_CHARACTER))
                             : "number " + std::to_string(place) + " of EYES_CHARACTERS") +
                 ", has " + std::string(characters::NotBuilt[place]) +
                 " in a row of its table Events, and EYES_EFFECTS does not name that. Is it misspelt?");
    // Each row with a gesture or a power after shaking names one that the eye can show. Else the eye does nothing where
    // its file says that it does something, and nobody is told.
    for (int eye = 0; eye < int(all.size()); ++eye) {
        const Habits& his      = characters::of(all[eye]);
        const std::string whom = std::string("the character of the eye ") + design_file(eye);
        const auto can         = [&](On on, Does does) {
            const Shares given = Effects::listed(all[eye], on, does);
            for (int i = 0; i < Effects::Count; ++i)
                if (given.share[i] > 0 && effects.fits(i, all[eye])) return true;
            return false;
        };
        const bool often = his.gesture_of > 0;
        need(often == (his[On::Rest] == Does::Gesture),
             whom + (often ? " says GestureOf, and has no row {On::Rest, Does::Gesture}: none comes by itself."
                           : " has a row {On::Rest, Does::Gesture}, and GestureOf is 0: none of them comes."));
        need(his.stare_of > 0 || characters::list_of(all[eye], On::Rest, Does::Power).empty(),
             whom + " has a row {On::Rest, Does::Power}, and StareOf is 0: its power by itself comes after a stare.");
        for (int i = 0; i < EventCount; ++i) {
            const On on       = On(i);
            const bool strikes = his[on] == Does::Power && (on == On::AfterShakeLight || on == On::AfterShakeHard);
            if (his[on] != Does::Gesture && !strikes) continue;
            need(can(on, his[on]), whom + " answers to " + std::string(EventNames[i]) + " with " +
                                       (strikes ? "its power" : "a gesture") +
                                       ", and none of the names on that list is one that this eye can show.");
        }
    }
    for (std::size_t place = 0; place < characters::WaysNotBuilt.size(); ++place)
        need(characters::WaysNotBuilt[place].empty(),
             "a character of the pack, " +
                 (place == 0 ? std::string(EYES_TEXT(EYES_CHARACTER))
                             : "number " + std::to_string(place) + " of EYES_CHARACTERS") +
                 ", has " + std::string(characters::WaysNotBuilt[place]) +
                 " on its list Changes, and EYES_CHANGES does not name that. Is it misspelt?");
    for (int eye = 0; eye < int(all.size()); ++eye) {
        const Shares given = Effects::listed(all[eye], On::Tap);
        if (!given.every) {
            int listed = 0, shows = 0;
            for (int i = 0; i < Effects::Count; ++i) 
                listed += given.share[i] > 0, shows += given.share[i] > 0 && effects.fits(i, all[eye]);
            need(listed == 0 || shows > 0,
                 std::string("the eye ") + design_file(eye) +
                     " can show none of the effects that its character has on its list: a tap shows nothing.");
            continue;
        }
        // As Effects::pick() counts them: what joins another effect that the eye can show only comes together with that.
        const auto joins = [&](int8_t effect) {
            const int8_t other = effects[effect].joins() ? effects.named(effects[effect].joins()) : Effects::None;
            return other != Effects::None && effects.fits(other, all[eye]);
        };
        int first = 0;
        for (int8_t i = 0; i < Effects::Count; ++i)
            first += effects[i].closes() == 0 && effects.fits(i, all[eye]) && !joins(i);
        need(first >= 2, std::string("EYES_EFFECTS has ") + (first == 0 ? "no effect" : "only one effect") +
                             " that the eye " + design_file(eye) +
                             " can show first. It needs two: with " +
                             (first == 0 ? "none, a tap shows nothing." : "one, every tap shows the same."));
    }
    for (int8_t i = 0; i < Effects::Count; ++i) {
        bool fits = false;
        for (const EyeDesign& eye : all)
            fits = fits || effects.shows(i, eye) || effects.moves(i, eye);
        if (!fits)
            std::printf("carried for nothing: the effect %s, which no eye of the pack shows\n", effects[i].name());
    }
    std::array<bool, Roster::Count> taken{};
    for (const EyeDesign& from : all) {
        for (const EyeDesign& to : all) {
            const int place = Roster::place(changes::between(from, to).change);
            if (place >= 0) taken[place] = true;
        }
    }
    // Not a fault: the eyes have a change all the same. But it is not one that the pack has chosen. tools/check.py
    // shows this line at the end of the tests.
    if (const std::string found = without_a_change(); !found.empty()) std::printf("NOTICE: %s\n", found.c_str());
    int idle = 0;
    for (int i = 0; i < Roster::Count; ++i) idle += !taken[i];
    if (idle > 0) std::printf("carried for nothing: %d of the %d changes, which no two eyes of the pack get\n", idle, Roster::Count);
    std::puts("every eye has a power to show");
}

// Nothing of a picture lies outside the round screen. How many of its pixels are lit.
int lit(const Picture& picture)
{
    int count = 0;
    for (int y = 0; y < ScreenSize; ++y) {
        for (int x = 0; x < ScreenSize; ++x) {
            if (picture[y * ScreenSize + x] == 0) continue;
            assert(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f);
            ++count;
        }
    }
    return count;
}

// The right key goes through all eyes and comes back to the first, and the left key goes the same way back. Every
// change on the way ends, with its eye at rest. With one eye the key shows that eye again. If one of the two eyes does
// not turn, nothing turns on the way.
void keys()
{
    const int count   = int(designs().size());
    const auto screen = std::make_unique<EyeScreen>(FirstEye);
    Picture picture;
    int pictures = 0;
    const auto rests = [&](int eye, bool turns) {
        constexpr int Longest = 600;  // Ten seconds: no change takes a third of that.
        int i = 0;
        for (; i < Longest && (i < 30 || !screen->figure().resting()); ++i, ++pictures) {
            draw(*screen, picture);
            if (i % 5 == 0) lit(picture);
            need(
                turns || (screen->figure().turned() == 0.0f && screen->figure().speed() == 0.0f),
                std::string("the change to the eye ") + design_file(eye) + " turns, and one of the two eyes does not.");
        }
        need(i < Longest && screen->current() == eye,
             std::string("the change to the eye ") + design_file(eye) + " does not come to rest.");
    };
    rests(FirstEye, true);
    for (const int direction : {1, -1}) {
        for (int step = 1; step <= count; ++step) {
            const EyeDesign& from = designs()[screen->current()];
            screen->step(direction);
            rests(((FirstEye + direction * step) % count + count) % count,
                  characters::both_turn(from, designs()[screen->current()]));
        }
    }
    std::printf("the keys go through the eyes and back: %d pictures\n", pictures);
}

// Every eye lives for a while, is shaken and is asked for its power. The panel shows each picture as it is, nothing
// lies outside the round screen, the open eye is never all dark, and the power ends. An eye without a white is nothing
// but its iris: an effect that takes the light of that puts it out, and then its light must come back.
void living()
{
    const int count = int(designs().size());
    for (int eye = 0; eye < count; ++eye) {
        const auto screen = std::make_unique<EyeScreen>(eye);
        Picture picture;
        Panel panel;
        uint32_t now = 0;
        const auto out = [&] {
            const Pose pose = screen->life().pose();
            return !designs()[eye].white && std::max(pose.dim, pose.dark) > 0.8f;
        };
        for (int i = 0; i < 560 || (out() && i < 1200); ++i) {
            const bool finger = i >= 330 && i < 334;  // A tap.
            screen->shake(i >= 180 && i < 260 ? 0.8f : 0.0f);
            screen->touch(finger, 233, 300, now += 17);
            panel.show(*screen, picture);
            need(panel.wrong(picture).empty(), std::string("the panel does not show a picture of the eye ") +
                                                   design_file(eye) + " as it was drawn.");
            const int light = lit(picture);
            // The first blink shuts the round pattern: the eye is open once its white is there.
            const Pose pose = screen->life().pose();
            if (i > 60 && pose.white > 0.0f && pose.upper < 0.9f && !out())
                need(light > 1000, std::string("the open eye ") + design_file(eye) + " is dark.");
        }
        need(!out(), std::string("the light of the eye ") + design_file(eye) + " comes back after its power.");
        need(panel.seams == 0, std::string("a strip of the eye ") + design_file(eye) + " changed where the panel was only sent it again.");
    }
    std::printf("%d %s: each lives, fights and uses its power\n", count, count == 1 ? "eye" : "eyes");
}

}  // namespace

int main()
{
    named();
    of_a_kind();
    its_own_words();
    used();
    keys();
    living();
    std::puts("ok");
}
