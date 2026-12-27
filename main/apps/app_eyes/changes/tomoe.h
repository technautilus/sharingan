/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"
#include "../engine/model/words.h"

namespace eyes::changes {

// 1 <-> 2 <-> 3 tomoe: a calm turn. The new tomoe splits off from an old one, or melts into it.
//
// A change is three things. To make your own, copy this file, and put it into the list in changes.h.
struct Tomoe {
    // How it goes: change.h says what each number does.
    static constexpr Change How = {
        .turn    = 120.0f * feel::Degree,
        .pace    = feel::Pace,
        .bounce  = feel::Bounce,
        .pull    = 0.03f,
        .flare   = 0.06f,
        .morph   = {0.05f, 0.90f},
        .shutter = feel::Shutter,
        .spread  = 0.9f,
    };
    // What it needs on the screen when it begins in the middle of another change.
    static constexpr Needs Asks = Needs::Nothing;
    // Whether it is the change between these two eyes, and which way it runs then.
    static Way between(const EyeDesign& from, const EyeDesign& to)
    {
        constexpr uint8_t Kind = kind_of("tomoe");
        return is_kind(from, Kind) && is_kind(to, Kind) ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
