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
 * @brief The pattern is seen twice for a moment: an afterimage parts from it to both sides, fast, and the two go
 * together again slowly, the more slowly the stronger the eye is.
 *
 * This is all of it: a description, which engine/play/played.h carries out. It only says how far apart the two are.
 * EyeRaster draws them, each half as dark, with the second outline that it has for the blur of a turn: so an
 * afterimage costs what a fast turn costs, and is only seen while the pattern hardly turns.
 */
inline constexpr play::Effect afterimage = {
    .name   = "afterimage",
    // Shapes can be told apart when they are seen twice. Rings can not, and in the last eyes, which are rings from
    // corner to corner, the shapes are too small a part of the picture.
    .fits   = {.shapes = true, .greatest = Level::Eternal},
    .tracks = {{
        .keys = {
            // So many radians between the two images at most, a little more or less, which they reach fast,
            {.to = {.times = 0.32f, .of = {0.80f, 1.15f}}, .pace = 28.0f},
            // and keep for so many seconds. They go together at so many times the pace of the eye.
            {.at = {.times = 1.0f, .varies = {0.15f, 0.40f}},
             .to = {.of = {0.0f, 0.0f}}, .pace = 1.3f, .pace_per = play::Per::Pace},
        },
        .outs     = {{play::Channel::Split, play::Mix::Most, 1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,   // Cut short, they go together at this pace: as fast as a lid moves.
        .gone     = 0.006f,  // Radians: nearer than this nobody can tell them apart.
        // In 1 / the pace at which they go together: the lids hold their pose until here; from here on the two are as
        // good as one, and something else may follow; and then they are one, which it says from where they begin to
        // go together, and from where the lids have let go.
        .after    = {.held = 3.0f, .over = 5.0f, .left = 6.5f, .left_gone = 3.5f, .per = play::Per::Key},
    }},
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Afterimage = play::PlayedAs<effects::afterimage>;

}  // namespace eyes
