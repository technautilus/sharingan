/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../characters/characters.h"
#include "../choice.h"
#include "awakening.h"
#include "bloom.h"
#include "../engine/kinds/change.h"
#include "dilate.h"
#include "eternal.h"
#include "kamui.h"
#include "kindle.h"
#include "new_pupil.h"
#include "rings.h"
#include "ripples.h"
#include "snap.h"
#include "surface.h"
#include "tomoe.h"
#include <array>

// The changes that are built, in the order in which they are asked, are a list of the pack of the build: EYES_CHANGES
// in choice.h. A new change is included above, and is in the watch of a pack that names it, before the first one that
// would take its eyes.
//
// The others are not in the watch as it comes. With three of them the list is:
// Ripples, Tomoe, Awakening, Eternal, Kamui, Snap, Dilate, Rings

namespace eyes::changes {

// What the list says about two eyes.
struct Pick {
    const Change& change;
    bool backward;
    Needs needs;
};

/**
 * @brief The changes from one eye to another: the one place that knows them all.
 *
 * The first in the list that says it is the change between two eyes is theirs. So a change for a few eyes stands
 * before one for many, and the last one needs nothing on the screen: it is also the change between any two eyes that
 * nobody else takes.
 */
template <typename... Kinds>
struct List {
    static constexpr int Count                            = sizeof...(Kinds);
    static constexpr std::array<const Change*, Count> All = {&Kinds::How...};

    // What each of them asks for, in the letters of its file and in the numbers of the pack that is shown.
    static constexpr std::array<AskedWords, Count> Words = {Kinds::Words...};
    static const Numbers& numbers(int which)
    {
        return _numbers[which];
    }
    // Looks the words up: once for a pack, see take_words.h.
    static void take_words(const WordLists& lists)
    {
        for (int i = 0; i < Count; ++i) _numbers[i] = asked_in(lists, Words[i]);
    }

    // Whether one of them makes the iris dark.
    static constexpr bool Darkens = ((Kinds::How.dark > 0.0f) || ...);

    // Whether eyes that do not turn can get a change that the list does not name: the last one lives by its turn.
    static constexpr bool Falls = All[Count - 1]->lives_by_its_turn();
    // The place in the list of a change that it gave, with its turn or without. -1 if the list does not name it.
    static int place(const Change& change)
    {
        for (int i = 0; i < Count; ++i)
            if (&change == All[i] || &change == &Unturned[i]) return i;
        return -1;
    }

    // The last of the list: what is taken when a change does not find on the screen what it needs. If that lives by its
    // turn, eyes that do not turn get the pupil that opens and closes: it goes between any two eyes.
    static const Change& plain(bool turns = true)
    {
        if (turns) return *All[Count - 1];
        return Falls ? Pupil : Unturned[Count - 1];
    }
    // The change between two eyes. If one of them does not turn, nothing does: the changes that live by their turn are
    // passed over, and the others run without it.
    static Pick pick(const EyeDesign& from, const EyeDesign& to, bool turns = true)
    {
        return turns ? choose<true>(from, to) : choose<false>(from, to);
    }
    // The same, known when the code is compiled: a build in which all eyes turn has nothing of the other half.
    template <bool turns>
    static Pick choose(const EyeDesign& from, const EyeDesign& to)
    {
        const Change* change = &plain(turns);
        Way way              = Way::Forward;
        Needs needs          = Needs::Nothing;
        int at               = 0;  // In the order of the list, one after the other.
        const auto is        = [&](const Change& how, Way its, Needs asks) {
            const int place = at++;
            if (its == Way::None || (!turns && how.lives_by_its_turn())) return false;
            change = turns ? &how : &Unturned[place], way = its, needs = asks;
            return true;
        };
        if (!(is(Kinds::How, Kinds::between(from, to, _numbers[at]), Kinds::Asks) || ...)) way = upward(from, to);
        return {*change, way == Way::Backward, needs};
    }

private:
    static constexpr std::array<Change, Count> Unturned         = {Kinds::How.unturned()...};
    static constexpr Change Pupil                               = Dilate::How.unturned();
    static inline constinit std::array<Numbers, Count> _numbers = {asked_in(BuildWords, Kinds::Words)...};
};

using Roster = List<EYES_CHANGES>;

// The change between two eyes of the build, by the list of its pack and by what the characters of the two say.
inline Pick between(const EyeDesign& from, const EyeDesign& to)
{
    if constexpr (characters::AllTurn)
        return Roster::choose<true>(from, to);
    else
        return Roster::pick(from, to, characters::both_turn(from, to));
}

}  // namespace eyes::changes
