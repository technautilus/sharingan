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
 * @brief The eye glows. The light comes up fast, stays for a moment, and goes out slowly, the more slowly the
 * stronger the eye is.
 *
 * This is all of it: a description, which engine/play/played.h carries out. It only says how much the eye glows. Iris
 * makes the iris lighter and hotter for it and lays its halo around it, and Halo puts what goes on past the lids into
 * the night: so a glow costs what that halo costs, in every picture in which something of it is left.
 */
inline constexpr play::Effect glow = {
    .name   = "glow",
    .tracks = {{
        .keys = {
            // It glows this much at least, of all that an eye can, and is there in a third of a second.
            {.to = {.of = {0.80f, 1.00f}}, .pace = 16.0f},
            // So many seconds after its beginning it begins to go out, at so many times the pace of the eye.
            {.at = {.times = 1.0f, .varies = {1.0f, 1.9f}},
             .to = {.of = {0.0f, 0.0f}}, .pace = 0.5f, .pace_per = play::Per::Pace},
        },
        .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,  // Cut short, it goes out at this pace: as fast as a lid moves.
        .gone     = 0.02f,  // Less than this nobody sees.
        // In 1 / the pace at which it goes out: two fifths of it are left, and the lids let go; a tenth is left, and
        // something else may follow; and here it is as good as gone.
        .after    = {.held = 2.0f, .over = 3.9f, .left = 5.9f, .left_gone = 5.9f, .per = play::Per::Key},
    }},
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Glow = play::PlayedAs<effects::glow>;

}  // namespace eyes
