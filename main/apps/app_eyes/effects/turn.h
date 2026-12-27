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
 * @brief The pattern turns by itself, once around: pushed once, like a weight that comes to rest by itself. It is
 * fastest early and slower and slower after that, and then it lies exactly a whole turn further on, as it lay.
 *
 * The stronger the eye, the more slowly it turns. Nothing stops it: cut short, it still runs out.
 */
inline constexpr play::Effect turn = {
    .name   = "turn",
    .fits   = {.shapes = true},
    .tracks = {{
        // One turn, at the pace of the eye. One time in four it goes the other way: with the clock.
        .keys  = {{.to = {.other_way = 4}, .pace = 1.0f, .pace_per = play::Per::Pace, .curve = play::Curve::Settle}},
        // Once around, in radians, and against the clock: the heads of the tomoe lead.
        .outs  = {{play::Channel::Turn, play::Mix::Step, -6.2831853f}},
        .cut   = play::Cut::Finish,
        // In 1 / the pace of the eye: the last sixteenth runs out slowly, and the lids let go; and here it is there.
        .after = {.held = 4.5f, .over = play::SettleEnd, .left = play::SettleEnd, .per = play::Per::Key},
    }},
    // In an eye whose rings are pushed out, a turn alone would hardly be seen.
    .joins = "ring_push",
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Turn = play::PlayedAs<effects::turn>;

}  // namespace eyes
