/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "awakening.h"
#include "change.h"
#include "eternal.h"
#include "rings.h"
#include "ripples.h"
#include "tomoe.h"
#include <array>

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
 * before one for many, and the last one is that between any two eyes, and needs nothing on the screen.
 */
template <typename... Kinds>
struct List {
    static constexpr int Count                            = sizeof...(Kinds);
    static constexpr std::array<const Change*, Count> All = {&Kinds::How...};

    // The last of the list: what is taken when a change does not find on the screen what it needs.
    static const Change& plain()
    {
        return *All[Count - 1];
    }
    // The change between two eyes.
    static Pick pick(const EyeDesign& from, const EyeDesign& to)
    {
        const Change* change = All[Count - 1];
        Way way              = Way::Forward;
        Needs needs          = Needs::Nothing;
        const auto is        = [&](const Change& how, Way its, Needs asks) {
            if (its == Way::None) return false;
            change = &how, way = its, needs = asks;
            return true;
        };
        (is(Kinds::How, Kinds::between(from, to), Kinds::Asks) || ...);
        return {*change, way == Way::Backward, needs};
    }
};

// To add a change, include its file above and put it into this list, before the first one that would take its eyes.
using Roster = List<Ripples, Tomoe, Awakening, Eternal, Rings>;

}  // namespace eyes::changes
