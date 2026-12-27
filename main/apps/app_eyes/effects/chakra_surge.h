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
 * @brief The chakra wells up in three waves, each larger than the one before: the iris comes nearer in steps and gets
 * brighter with each. At the top it holds still for a moment, and then it lets all of it go.
 *
 * The waves are never quite the same: how strong the first ones are, and when they come, is thrown each time. The light
 * only rises until the end, so nothing flickers.
 *
 * It only moves the ball and lights the iris, and never turns the pattern. The light costs what that of the glow costs.
 */
inline constexpr play::Effect chakra_surge = {
    .name   = "chakra_surge",
    .tracks = {
        // The iris swells with every wave, and stays there until the next.
        {
            .keys = {
                {.to = {.of = {0.24f, 0.40f}}, .pace = 22.0f},
                {.at = {.times = 1.0f, .varies = {0.50f, 0.66f}}, .to = {.of = {0.52f, 0.70f}}, .pace = 22.0f},
                {.at = {.times = 1.0f, .varies = {1.06f, 1.26f}}, .to = {.of = {1.00f, 1.00f}}, .pace = 26.0f},
                {.at = {.times = 1.0f, .varies = {1.90f, 2.40f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.085f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 16.0f,
            .gone     = 0.02f,
            .after    = {.held = 0.35f, .over = 0.80f, .left = 1.20f, .left_gone = 1.20f},
        },
        // Its light comes with the last two of them, and goes with the last.
        {
            .keys = {
                {.at = {.times = 1.0f, .varies = {0.50f, 0.66f}}, .to = {.of = {0.25f, 0.40f}}, .pace = 9.0f},
                {.at = {.times = 1.0f, .varies = {1.06f, 1.26f}}, .to = {.of = {0.90f, 1.00f}}, .pace = 20.0f},
                {.at = {.times = 1.0f, .varies = {1.90f, 2.40f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 4.0f},
            },
            .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 20.0f,
            .gone     = 0.02f,
            .after    = {.held = 0.40f, .over = 0.85f, .left = 1.30f, .left_gone = 1.30f},
        },
    },
};
// clang-format on

}  // namespace effects

using ChakraSurge = play::PlayedAs<effects::chakra_surge>;

}  // namespace eyes
