/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// Somebody kneels down there. The look sinks slowly, and the upper lid with it, further than the look asks for. It
// rests there for a while, and rises as slowly to you. How long that takes is different every time.
//
// It is a gesture of a ruler, made for Imu of One Piece, before whose throne the Five Elders bow down to the floor.
// Nothing of the iris moves, and there is no light in it.
// clang-format off
inline constexpr play::Effect from_above = {
    .name   = "from_above",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.88f, 1.00f}}, .pace = 2.4f},
            {.at = {.times = 3.2f, .varies = {0.85f, 1.25f}}, .to = {.times = 0.0f}, .pace = 2.4f},
        },
        .outs     = {{play::Channel::LookY}, {play::Channel::Upper, play::Mix::Add, 0.30f}},
        .cut_pace = 14.0f,
        .gone     = 0.004f,
        .after    = {.over = 2.0f, .left = 3.4f, .left_gone = 3.4f},
    }},
};
// clang-format on

}  // namespace effects

using FromAbove = play::PlayedAs<effects::from_above>;

}  // namespace eyes
