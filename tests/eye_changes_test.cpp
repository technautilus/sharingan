/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What every change from one eye to another must keep (main/apps/app_eyes/changes/), and their list.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <limits>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

using namespace eyes;
using changes::Roster;

namespace {

bool mirrored(Span back, Span there)
{
    return std::fabs(back.from - (1.0f - there.to)) < 1e-6f && std::fabs(back.to - (1.0f - there.from)) < 1e-6f;
}

// The name of a change, as a pack writes it.
template <typename Kind>
std::string name_of()
{
    const std::string_view all = __PRETTY_FUNCTION__;  // "... [Kind = eyes::changes::Tomoe]", and a little more.
    const std::size_t from =
        all.find("eyes::changes::", all.find("Kind = ")) + std::string_view("eyes::changes::").size();
    return std::string(all.substr(from, all.find_first_of("];", from) - from));
}
template <typename... Kinds>
std::string name_in(const changes::List<Kinds...>*, int which)
{
    return std::array<std::string, sizeof...(Kinds)>{name_of<Kinds>()...}[which];
}
std::string name(int which)
{
    return name_in(static_cast<const Roster*>(nullptr), which);
}

// Whether a change says of any two eyes that it is theirs, alone and not asked by its list.
template <typename... Kinds>
bool made_for_eyes(const changes::List<Kinds...>*, int which)
{
    const auto asks = [which]<typename Kind>(Kind*) {
        for (const EyeDesign& from : designs())
            for (const EyeDesign& to : designs())
                if (&from != &to && Kind::between(from, to, Roster::numbers(which)) != Way::None) return true;
        return false;
    };
    return std::array<bool, sizeof...(Kinds)>{asks(static_cast<Kinds*>(nullptr))...}[which];
}

// The numbers of each change are ones that the drawing can use.
void numbers()
{
    for (int i = 0; i < Roster::Count; ++i) {
        const Change& c = *Roster::All[i];
        const auto has  = [&](bool kept, const char* what) { need(kept, "the change " + name(i) + ": " + what); };
        const char* const wrong = limits::wrong(c);
        has(wrong == nullptr, wrong ? wrong : "");
        has(!limits::too_long(c), "it takes longer than 4 seconds until the eye is at rest");
        // The way back is the way there, seen in a mirror: its pieces lie as far from the end as these from the
        // beginning.
        const Change back = c.reversed();
        assert(mirrored(back.morph, c.morph) && mirrored(back.rings, c.rings) && mirrored(back.swollen, c.swollen));
        assert(mirrored(back.guests, c.guests) && mirrored(back.spread, c.spread) && limits::wrong(back) == nullptr);
    }
    Change uneven{};  // The dark of those that there are lies in the middle of their way.
    uneven.darkened = uneven.sink = {0.1f, 0.3f};
    assert(mirrored(uneven.reversed().darkened, uneven.darkened) && mirrored(uneven.reversed().sink, uneven.sink));
    std::printf("%d changes have numbers that can be drawn\n", Roster::Count);
}

// Each limit: the last number that is allowed, and the first one that is not. With a word of what is wrong then.
void limited()
{
    constexpr Change Plain{.turn = 1.0f, .pace = 9.0f, .bounce = 0.0f, .morph = 1.0f, .shutter = 1.0f, .spread = 1.0f};
    static_assert(limits::wrong(Plain) == nullptr);
    constexpr float None = std::numeric_limits<float>::quiet_NaN(), Turn = limits::FullTurn;
    int tried          = 0;
    const auto refused = [&](const char* word, auto... set) {
        Change change = Plain;
        (set(change), ...);
        const char* const wrong = limits::wrong(change);
        need(wrong != nullptr && std::string_view(wrong).find(word) != std::string_view::npos,
             std::string("a change is refused for its ") + word + ", not for: " + (wrong ? wrong : "nothing"));
        ++tried;
    };
    const auto number = [&](const char* word, float Change::* its, std::initializer_list<float> good,
                            std::initializer_list<float> bad) {
        for (const float value : good) {
            Change change           = Plain;
            change.*its             = value;
            const char* const wrong = limits::wrong(change);
            need(wrong == nullptr,
                 std::string(word) + " " + std::to_string(value) + " is allowed, but: " + (wrong ? wrong : ""));
            ++tried;
        }
        for (const float value : bad) refused(word, [&](Change& change) { change.*its = value; });
        refused(word, [&](Change& change) { change.*its = None; });
    };
    number("turn", &Change::turn, {0.0f, 2.0f * Turn}, {-0.01f, 2.01f * Turn});
    number("pace", &Change::pace, {1.0f, 25.0f}, {0.0f, 0.99f, 25.1f, 250.0f});
    number("bounce", &Change::bounce, {0.0f, 0.49f}, {-0.01f, 0.5f});
    number("pull", &Change::pull, {0.0f, 0.99f}, {-0.01f, 1.0f});
    number("flare", &Change::flare, {0.0f, 1.0f}, {-0.01f, 1.01f});
    number("shutter", &Change::shutter, {0.01f, 1.0f}, {0.0f, 1.01f});
    number("smear", &Change::smear, {0.0f, Turn}, {-0.01f, 1.01f * Turn});
    number("dissolve", &Change::dissolve, {0.0f, 1.0f}, {-0.01f, 1.01f});
    number("swing", &Change::swing, {-Turn, Turn}, {-1.01f * Turn, 1.01f * Turn});
    number("swell", &Change::swell, {0.0f, feel::Reach}, {-0.01f, feel::Reach + 1.0f});
    number("pupil", &Change::pupil, {0.0f, feel::Reach}, {-0.01f, feel::Reach + 1.0f});
    number("dark", &Change::dark, {0.0f, 1.0f}, {-0.01f, 1.01f});
    // Each piece of the way.
    for (Span Change::* piece : {&Change::morph, &Change::rings, &Change::swollen, &Change::guests, &Change::spread,
                                 &Change::darkened, &Change::sink})
        for (const Span wrong :
             {Span{-0.1f, 0.5f}, Span{0.6f, 0.5f}, Span{0.5f, 1.1f}, Span{None, 0.5f}, Span{0.5f, None}})
            refused("piece of the way", [&](Change& change) { change.*piece = wrong; });
    // What still changes after the end of the way: rings and the dark take `dissolve` to be gone.
    refused("end of the way", [](Change& c) { c.smear = 1.0f, c.rings = {0.2f, 0.8f}, c.dissolve = 0.3f; });
    refused("end of the way", [](Change& c) { c.dark = 1.0f, c.darkened = {0.2f, 0.8f}, c.dissolve = 0.3f; });
    // A shape can do one thing.
    const auto ripples = [](Change& c) { c.colours = Colours::Ripples; };
    const auto guests  = [](Change& c) { c.guests = {0.0f, 0.5f}; };
    const auto stays   = [](Change& c) { c.in_place = true; };
    const auto sinks   = [](Change& c) { c.sink = {0.0f, 0.5f}; };
    refused("only one of these", ripples, guests), refused("only one of these", ripples, stays);
    refused("only one of these", ripples, sinks), refused("only one of these", guests, stays);
    refused("only one of these", guests, sinks), refused("only one of these", stays, sinks);
    std::printf("%d numbers beside the limits of a change are allowed or refused, as they should be\n", tried);
}

// How long a change keeps the eye busy, as limits::seconds() says it, and as the drawing takes it.
void lasts()
{
    const EyeDesign &from = designs().front(), &to = designs().back();
    const auto drawn = [&](const Change& change) {
        EyeFigure figure;
        figure.put(from, 0.0f);
        figure.show(to, 1, change);
        float time = 0.0f;
        // In the steps of the spring: a picture of the panel ends between two of them.
        for (; figure.changing() && time < 10.0f; time += limits::StepTime) figure.update(limits::StepTime);
        return time;
    };
    std::vector<Change> all;
    for (const Change* change : Roster::All) all.push_back(*change);
    for (const float pace : {1.0f, 2.0f, 5.0f, 9.6f, 25.0f})
        for (const float bounce : {0.0f, 0.046f, 0.3f, 0.49f})
            for (const float turn : {0.0f, 1.0f, limits::MostTurn})
                all.push_back(
                    {.turn = turn, .pace = pace, .bounce = bounce, .morph = 1.0f, .shutter = 1.0f, .spread = 1.0f});
    int refused = 0;
    for (const Change& change : all) {
        const float real = drawn(change), said = limits::seconds(change, 10.0f);
        need(std::isinf(said) ? real >= 10.0f - 0.01f : std::fabs(said - real) < 0.01f,
             "a change of the pace " + std::to_string(change.pace) + " takes " + std::to_string(real) +
                 " seconds, not " + std::to_string(said));
        need(limits::too_long(change) == !(said <= limits::LongestChange), "it is too long from 4 seconds on");
        refused += limits::too_long(change);
    }
    need(refused > 0 && refused < int(all.size()) - Roster::Count, "some of them take too long, and some do not");
    // What wrong() refuses: the spring shakes for ever.
    constexpr Change Stiff{
        .turn = 1.0f, .pace = 260.0f, .bounce = 0.0f, .morph = 1.0f, .shutter = 1.0f, .spread = 1.0f};
    need(limits::too_long(Stiff), "a change that never rests is too long");
    std::printf("%zu changes take as long as it was said, and %d of them too long\n", all.size(), refused);
}

int number(const Change& change)
{
    for (int i = 0; i < Roster::Count; ++i)
        if (Roster::All[i] == &change) return i;
    return -1;
}

// Any two eyes have a change, and the way back between them is the same change, the other way round.
void pairs()
{
    std::array<int, Roster::Count> used{};
    const auto all = designs();
    for (const EyeDesign& from : all) {
        for (const EyeDesign& to : all) {
            if (&from == &to) continue;
            const changes::Pick there = Roster::pick(from, to), back = Roster::pick(to, from);
            assert(number(there.change) >= 0);
            need(&there.change == &back.change && there.backward != back.backward && there.needs == back.needs,
                 "the change " + name(number(there.change)) + " from " + design_file(int(&from - all.data())) + " to " +
                     design_file(int(&to - all.data())) +
                     " is not the way back too: between() must take two eyes both ways, " +
                     "Forward one way and Backward the other, as upward(from, to) says it");
            ++used[number(there.change)];
        }
    }
    // The last of the list is what a change falls back on: it needs nothing.
    const EyeDesign& one = all[all.size() - 1];
    for (const EyeDesign& other : all) {
        const changes::Pick pick = Roster::pick(one, other);
        if (&pick.change == &Roster::plain()) assert(pick.needs == Needs::Nothing);
    }
    // A change that no two eyes get is dead, if it is not only that all of its eyes have one that is asked before it.
    for (int i = 0; i < Roster::Count; ++i) {
        if (used[i] > 0) continue;
        need(made_for_eyes(static_cast<const Roster*>(nullptr), i),
             "the change " + name(i) + " is for no two eyes: its between() says None of all of them");
        std::printf("%s gets no two eyes in this list: others are asked before it\n", name(i).c_str());
    }
    std::printf("each pair of the %zu eyes has one change, the same there and back\n", all.size());
}

// Between eyes that do not turn: nothing turns, nothing spins into rings and nothing swings, there and back alike.
void unturned()
{
    int own = 0, plain = 0;
    for (const EyeDesign& from : designs()) {
        for (const EyeDesign& to : designs()) {
            if (&from == &to) continue;
            const changes::Pick there = Roster::pick(from, to, false), back = Roster::pick(to, from, false);
            const changes::Pick spun = Roster::pick(from, to);
            const Change& c          = there.change;
            assert(c.turn == 0.0f && c.bounce == 0.0f && c.smear == 0.0f && c.swing == 0.0f);
            assert(&c == &back.change && there.backward != back.backward && there.needs == back.needs);
            // A change that can do without its turn stays the one of these two eyes.
            if (spun.change.lives_by_its_turn()) {
                ++plain;
            } else {
                assert(c.pace == spun.change.pace && c.morph.from == spun.change.morph.from &&
                       there.needs == spun.needs);
                ++own;
            }
        }
    }
    const Change& last = Roster::plain(false);
    assert(last.turn == 0.0f && !last.lives_by_its_turn());
    if (Roster::plain().lives_by_its_turn()) assert(last.swell == changes::Dilate::How.swell);
    std::printf("eyes that do not turn: %d pairs keep their change without its turn, and %d get another one\n", own,
                plain);
}

// A pair of eyes for each change: it is played there and back, and once more with a key in the middle of it. Every
// time it ends, with the right eye, and nothing of it is drawn outside the round screen.
void played()
{
    const auto all  = designs();
    const int count = int(all.size());
    Picture picture;
    int halfway = 0;  // Changes that did not find what they needed.
    int shown   = 0;
    const auto rests = [&](EyeScreen& screen, int eye) {
        for (int i = 0; i < 300; ++i) {
            draw(screen, picture);
            if (i % 7 == 0) {
                for (int y = 0; y < ScreenSize; ++y)
                    for (int x = 0; x < ScreenSize; ++x)
                        if (picture[y * ScreenSize + x] != 0) assert(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f);
            }
        }
        assert(screen.current() == eye && screen.figure().resting());
    };
    for (int kind = 0; kind < Roster::Count; ++kind) {
        int from = -1, to = -1;
        // The pair is asked for as the screen does it: an eye may name its own change, or not turn. Two that turn are
        // taken first.
        for (const bool turning : {true, false})
            for (int a = 0; a < count && from < 0; ++a)
                for (int b = 0; b < count && from < 0; ++b)
                    if (a != b && (!turning || characters::both_turn(all[a], all[b])) &&
                        Roster::place(changes::between(all[a], all[b]).change) == kind)
                        from = a, to = b;
        if (from < 0) continue;  // Every pair that the list gives it has named another one.
        ++shown;
        const auto screen = std::make_unique<EyeScreen>(from);
        rests(*screen, from);
        screen->step(to - from);
        rests(*screen, to);
        screen->step(from - to);
        rests(*screen, from);
        // In the middle of it, back again: it goes on from what is on the screen. A change that needs a whole eye
        // does not find one there, and the last of the list is taken in its place.
        screen->step(to - from);
        for (int i = 0; i < 6; ++i) draw(*screen, picture);
        const bool whole = screen->figure().formed();
        screen->step(from - to);
        // As the screen asks for it: between two eyes that do not turn the same change comes without its turn.
        const changes::Pick back = changes::between(all[to], all[from]);
        const bool turns         = characters::both_turn(all[to], all[from]);
        const Change& taken      = back.needs == Needs::Whole && !whole ? Roster::plain(turns) : back.change;
        const Change& runs       = screen->figure().change();
        assert(back.needs == Needs::Own || (runs.turn == taken.turn && runs.smear == taken.smear && runs.colours == taken.colours));
        halfway += back.needs == Needs::Whole && !whole;
        rests(*screen, from);
    }
    // A list without such a change has nothing to fall back from.
    bool asks = false;
    for (const EyeDesign& from : all)
        for (const EyeDesign& to : all) asks = asks || (&from != &to && changes::between(from, to).needs == Needs::Whole);
    assert(shown > 0 && (halfway > 0 || !asks));
    std::puts("every change ends with its eye, there, back, and when a key comes in the middle of it");
}

}  // namespace

int main()
{
    numbers();
    limited();
    lasts();
    unturned();
    pairs();
    played();
    std::puts("ok");
}
