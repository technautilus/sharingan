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

// The numbers of each change are ones that the drawing can use.
void numbers()
{
    for (const Change* change : Roster::All) {
        const Change& c = *change;
        assert(std::isfinite(c.turn) && c.pace > 0.0f && c.bounce >= 0.0f && c.bounce < 0.5f);
        assert(c.pull >= 0.0f && c.pull < 1.0f && c.flare >= 0.0f && c.shutter > 0.0f && c.shutter <= 1.0f);
        assert(c.smear >= 0.0f && c.dissolve >= 0.0f && c.swell >= 0.0f && std::isfinite(c.swing));
        assert(piece(c.morph) && piece(c.rings) && piece(c.swollen) && piece(c.guests) && piece(c.spread));
        // It begins with the old eye and ends with the new one: nothing changes after the end of the way.
        assert(c.begun() >= 0.0f && c.formed() <= 1.0f);
        // The way back is the way there, seen in a mirror: its pieces lie as far from the end as these from the
        // beginning.
        const Change back = c.reversed();
        assert(mirrored(back.morph, c.morph) && mirrored(back.rings, c.rings) && mirrored(back.swollen, c.swollen));
        assert(mirrored(back.guests, c.guests) && mirrored(back.spread, c.spread) && piece(back.morph) && piece(back.spread));
    }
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
            assert(&there.change == &back.change && there.backward != back.backward && there.needs == back.needs);
            ++used[number(there.change)];
        }
    }
    // The last of the list is what a change falls back on: it needs nothing.
    const EyeDesign& one = all[all.size() - 1];
    for (const EyeDesign& other : all) {
        const changes::Pick pick = Roster::pick(one, other);
        if (&pick.change == &Roster::plain()) assert(pick.needs == Needs::Nothing);
    }
    for (int i = 0; i < Roster::Count; ++i) assert(used[i] > 0);  // A change that no two eyes get is dead.
    std::printf("each pair of the %zu eyes has one change, the same there and back\n", all.size());
    return used;
}

// A pair of eyes for each change: it is played there and back, and once more with a key in the middle of it. Every
// time it ends, with the right eye, and nothing of it is drawn outside the round screen.
void played()
{
    const auto all  = designs();
    const int count = int(all.size());
    Picture picture;
    int halfway = 0;  // Changes that did not find what they needed.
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
        for (int a = 0; a < count && from < 0; ++a)
            for (int b = 0; b < count && from < 0; ++b)
                if (a != b && number(Roster::pick(all[a], all[b]).change) == kind) from = a, to = b;
        assert(from >= 0);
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
        const changes::Pick back = Roster::pick(all[to], all[from]);
        const Change& taken      = back.needs == Needs::Whole && !whole ? Roster::plain() : back.change;
        const Change& runs       = screen->figure().change();
        assert(back.needs == Needs::Own || (runs.turn == taken.turn && runs.smear == taken.smear && runs.colours == taken.colours));
        halfway += back.needs == Needs::Whole && !whole;
        rests(*screen, from);
    }
    // A list without such a change has nothing to fall back from.
    bool asks = false;
    for (const EyeDesign& from : all)
        for (const EyeDesign& to : all) asks = asks || (&from != &to && Roster::pick(from, to).needs == Needs::Whole);
    assert(halfway > 0 || !asks);
    std::puts("every change ends with its eye, there, back, and when a key comes in the middle of it");
}

}  // namespace

int main()
{
    numbers();
    pairs();
    played();
    std::puts("ok");
}
