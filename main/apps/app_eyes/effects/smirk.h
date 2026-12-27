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
 * @brief The eye grins, and is in no hurry. The upper lid sinks a little and slants, the lower one comes up as a cheek
 * pushes it, and so it stays for two to three seconds, with the look on you and without a blink. Then it lets go.
 *
 * It is small, and made for the list Gestures of a character: Grimmjow, who grins with lowered lids. How far the lids go
 * is said by the character: SmileMost and AngerMost. In an eye without them only the upper lid sinks.
 */
inline constexpr play::Effect smirk = {
    .name   = "smirk",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.85f, 1.00f}}, .pace = 9.0f},
            {.at = {.times = 1.0f, .varies = {2.0f, 3.0f}}, .to = {.times = 0.0f}, .pace = 7.0f},
        },
        .outs     = {{play::Channel::Smile}, {play::Channel::Slant, play::Mix::Add, 0.70f},
                     {play::Channel::Upper, play::Mix::Add, 0.16f}},
        .cut_pace = 16.0f,
        .gone     = 0.01f,
        .after    = {.over = 0.6f, .left = 1.0f, .left_gone = 1.0f},
    }},
};
// clang-format on

}  // namespace effects

using Smirk = play::PlayedAs<effects::smirk>;

}  // namespace eyes
