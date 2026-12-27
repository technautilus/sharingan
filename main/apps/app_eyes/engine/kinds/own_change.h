/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A change that the file of a pack brings itself. It has the numbers of a Change and no code: which eyes get it is said
// by the eyes that name it, and by the file.
#include "../model/feel.h"
#include "change.h"
#include "listed.h"
#include <span>
#include <string_view>

namespace eyes {

struct OwnChange {
    std::string_view name;
    // What a file leaves out is what a change of the build leaves out, and what such a change must say: no turn, and an
    // even pace.
    Change how{.turn = 0.0f, .pace = 7.0f, .bounce = 0.0f, .shutter = feel::Shutter};
    // Not only for eyes that name it, but also for those that the change of the engine by this name is meant for. An
    // engine that has none by this name shows it only to eyes that name it.
    bool asked = false;
};

// What a change needs on the screen follows from its numbers.
constexpr Needs needs_of(const Change& change)
{
    return change.guests.to > change.guests.from ? Needs::Own
           : change.colours == Colours::Ripples  ? Needs::Whole
                                                 : Needs::Nothing;
}

// The changes of the file that is shown. changes/changes.h asks them before its own.
struct GivenChanges {
    std::span<const OwnChange> changes;
    int common = -1;  // The place of the one that every two eyes get when nothing says another one. -1: the quiet one.
    bool even  = false;  // Every change has an even 30 pictures in a second, from the first one to the last.
    bool given = false;  // A file is shown. Else the build has its own changes, and this is empty.

    // The place of the one with this name, or -1.
    int place(std::string_view name) const
    {
        for (std::size_t i = 0; i < changes.size(); ++i)
            if (name == changes[i].name) return int(i);
        return -1;
    }
};
namespace taken {
inline constinit GivenChanges changes;
}
inline const GivenChanges& given_changes()
{
    return taken::changes;
}

// The changes that a character of the file names for itself, in the numbers of this build: first those of EYES_CHANGES,
// then those of the file. Of two with one name that of the file is meant.
inline Places places_given(std::span<const Named> list)
{
    constexpr std::string_view Built = EYES_TEXT(EYES_CHANGES);
    return places_by<Places>(list, [&](std::string_view name) {
        const int place = given_changes().place(name);
        return place >= 0 ? names_in(Built) + place : place_in(Built, name);
    });
}

}  // namespace eyes
