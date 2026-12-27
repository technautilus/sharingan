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
 * It looks up at the moon. The look is up there at once, a little to the side, always to the same one, and stays for
 * four or five seconds in which nothing moves. Then it is back at once. The lid only goes up as far as it follows the look.
 *
 * It is small, and made for the list Gestures of a character: Gaara, who does not sleep, sits awake at night and looks
 * at the moon.
 */
inline constexpr play::Effect moon_gaze = {
    .name   = "moon_gaze",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.90f, 1.00f}}, .pace = 40.0f},
            {.at = {.times = 4.6f, .varies = {0.85f, 1.15f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 40.0f},
        },
        .outs     = {{play::Channel::LookY, play::Mix::Add, -1.0f}, {play::Channel::LookX, play::Mix::Add, 0.42f}},
        .cut_pace = 40.0f,
        .gone     = 0.004f,
        .after    = {.held = 0.0f, .over = 0.20f, .left = 0.24f, .left_gone = 0.24f},
    }},
};
// clang-format on

}  // namespace effects

using MoonGaze = play::PlayedAs<effects::moon_gaze>;

}  // namespace eyes
