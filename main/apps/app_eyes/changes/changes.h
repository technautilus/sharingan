/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "awakening.h"
#include "change.h"
#include "dilate.h"
#include "eternal.h"
#include "kamui.h"
#include "rings.h"
#include "ripples.h"
#include "snap.h"
#include "tomoe.h"
#include <array>

// The changes that are built, in the order in which they are asked. To add one, include its file above and put it into
// this list, before the first one that would take its eyes.
//
// A build may give another list to the compiler, as it may give other effects: -DEYES_CHANGES=Tomoe,Rings.
//
// Kamui, Snap and Dilate are not on the watch. With all three of them the list is:
// Ripples, Tomoe, Awakening, Eternal, Kamui, Snap, Dilate, Rings
#ifndef EYES_CHANGES
#define EYES_CHANGES Ripples, Tomoe, Awakening, Eternal, Rings
#endif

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
        if (!(is(Kinds::How, Kinds::between(from, to), Kinds::Asks) || ...)) way = upward(from, to);
        return {*change, way == Way::Backward, needs};
    }
};

using Roster = List<EYES_CHANGES>;

}  // namespace eyes::changes
