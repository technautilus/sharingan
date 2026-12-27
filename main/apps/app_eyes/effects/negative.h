/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// clang-format off
/**
 * @brief The power has struck: for a moment the picture is its negative. It begins as a point in the pupil and bursts
 * out to the rim of the screen, stays, and the picture comes back the same way, from the middle.
 *
 * This is all of it: a description, which engine/play/moved.h carries out. A place of the screen turns over once and
 * back once, never more: this is no flicker. Inversion draws it, and tones it down. Its edges go as Zone::burst()
 * says, and their times here fit the refresh of the panel: so each of them sends the whole screen in one picture only.
 */
inline constexpr play::Effect negative = {
    .name      = "negative",
    .closes_of = 6,
    .moves     = {
        .motion = play::Motion::Burst,
        // Six refreshes of the panel, less a little. So its edge is at the rim of the screen in the sixth picture, and
        // at half of the way in the fifth.
        .out    = 0.10f,
        .held   = {0.22f, 0.40f},
        // Three refreshes, less a little. It is the end of the same burst, without the beginning that is too small to
        // be seen. Cut short, it comes back in the same way, only sooner.
        .back   = 0.05f,
    },
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Negative = play::PlayedAs<effects::negative>;

}  // namespace eyes
