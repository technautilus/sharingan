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
#include <string_view>

namespace eyes {

inline constexpr int MostOwnChanges = 16;  // Of a pack.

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

}  // namespace eyes
