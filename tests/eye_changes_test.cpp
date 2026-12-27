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
#include <memory>
#include <string>

using namespace eyes;
using changes::Roster;

namespace {

bool piece(Span span)
{
    return span.from >= 0.0f && span.from <= span.to && span.to <= 1.0f;
}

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
        has(std::isfinite(c.turn) && c.pace > 0.0f, "its pace must be above 0");
        has(c.bounce >= 0.0f && c.bounce < 0.5f, "its bounce must be a part of the way from 0 to less than a half");
        has(c.pull >= 0.0f && c.pull < 1.0f, "its pull must be a part from 0 to less than 1");
        has(c.shutter > 0.0f && c.shutter <= 1.0f,
            "its shutter must be a part above 0 and up to 1: feel::Shutter is the usual one");
        has(c.flare >= 0.0f && c.smear >= 0.0f && c.dissolve >= 0.0f && c.swell >= 0.0f && std::isfinite(c.swing),
            "flare, smear, dissolve and swell are never below 0");
        has(piece(c.morph) && piece(c.rings) && piece(c.swollen) && piece(c.guests) && piece(c.spread) &&
                piece(c.darkened) && piece(c.sink),
            "a piece of the way, such as morph or spread, must go from a smaller to a larger number, both from 0 to 1");
        has(c.dark >= 0.0f && c.dark <= 1.0f, "dark must be a part from 0 to 1");
        // It begins with the old eye and ends with the new one: nothing changes after the end of the way.
        has(c.begun() >= 0.0f && c.formed() <= 1.0f,
            "something of it still changes after the end of the way: with a smear, rings.to + dissolve must be 1 or "
            "less, and in the dark darkened.to + dissolve");
        // The way back is the way there, seen in a mirror: its pieces lie as far from the end as these from the
        // beginning.
        const Change back = c.reversed();
        assert(mirrored(back.morph, c.morph) && mirrored(back.rings, c.rings) && mirrored(back.swollen, c.swollen));
        assert(mirrored(back.guests, c.guests) && mirrored(back.spread, c.spread) && piece(back.morph) && piece(back.spread));
    }
    Change uneven{};  // The dark of those that there are lies in the middle of their way.
    uneven.darkened = uneven.sink = {0.1f, 0.3f};
    assert(mirrored(uneven.reversed().darkened, uneven.darkened) && mirrored(uneven.reversed().sink, uneven.sink));
    std::printf("%d changes have numbers that can be drawn\n", Roster::Count);
}

int number(const Change& change)
{
    for (int i = 0; i < Roster::Count; ++i)
        if (Roster::All[i] == &change) return i;
    return -1;
}

// Any two eyes have a change, and the way back between them is the same change, the other way round.
std::array<int, Roster::Count> pairs()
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
    return used;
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
void played(const std::array<int, Roster::Count>& used)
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
        if (used[kind] == 0) continue;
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
    unturned();
    played(pairs());
    std::puts("ok");
}
