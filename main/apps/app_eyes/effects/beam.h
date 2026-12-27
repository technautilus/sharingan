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
 * @brief The eye beams at you: the lower lid comes up at once, as cheeks push it, the upper one stays high, and a light
 * is in the look for as long. Then the smile sinks and the light goes out after it.
 *
 * It is small, and made for the list Gestures of a character: Kyojuro Rengoku, bright and cheerful, has it when a fight
 * is over. How far the lid comes up is said by the character: SmileMost. An eye without a smile only shines.
 */
inline constexpr play::Effect beam = {
    .name   = "beam",
    .tracks = {
        {
            // The smile.
            .keys = {
                {.to = {.times = 1.00f}, .pace = 24.0f},
                {.at = {.times = 1.1f}, .to = {.times = 0.0f}, .pace = 6.0f},
            },
            .outs     = {{play::Channel::Smile}, {play::Channel::Upper, play::Mix::Add, -0.4f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 1.3f, .left = 2.1f},
        },
        {
            // The light.
            .keys = {
                {.to = {.of = {0.55f, 0.70f}}, .pace = 14.0f},
                {.at = {.times = 1.2f}, .to = {.times = 0.0f}, .pace = 3.5f},
            },
            .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
            .cut_pace = 20.0f,
            .gone     = 0.02f,
            .after    = {.over = 1.3f, .left = 2.4f, .left_gone = 2.4f},
        },
    },
};
// clang-format on

}  // namespace effects

using Beam = play::PlayedAs<effects::beam>;

}  // namespace eyes
