/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/model/feel.h"
#include "../engine/kinds/change.h"

namespace eyes::changes {

// Between an eye with a pupil and one without: the pupil opens as wide as in the dark, until only a thin ring of the
// iris is left, and when it closes again the new eye lies around it. The eye hardly turns, and every line stays sharp:
// the old pattern becomes the new one where nobody sees it.
//
// A key in the middle of it finds the pupil open. It stays as wide as it is, until the next change has opened it all
// the way and closes it on the last eye: what is black goes into the old colours of that change (Iris::show). An eye
// with a red middle keeps that for a moment longer.
struct Dilate {
    static constexpr Change How = {
        .turn     = 60.0f * feel::Degree,
        .pace     = 11.0f,
        .bounce   = feel::Bounce,
        .flare    = 0.10f,
        .morph    = {0.45f, 0.55f},  // Only while the pupil is open.
        .shutter  = feel::Shutter,
        .dissolve = 0.42f,   // It opens and closes with an even movement.
        .swell    = 168.0f,  // As wide as this it leaves a ring of about 10 pixels on the screen.
        .swollen  = {0.44f, 0.56f},
        .spread   = {0.41f, 0.59f},
        .pupil    = 38.833f,
    };
    static constexpr Needs Asks = Needs::Nothing;
    // It asks for no word of the pack.
    static constexpr AskedWords Words = {};
    static Way between(const EyeDesign& from, const EyeDesign& to, const Numbers&)
    {
        return (from.pupil > 0.0f) != (to.pupil > 0.0f) ? upward(from, to) : Way::None;
    }
};

}  // namespace eyes::changes
