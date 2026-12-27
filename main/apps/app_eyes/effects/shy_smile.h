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
 * @brief The look sinks to the floor with worried lids, and stays there for a moment. Then it comes up again, softly, the
 * worry goes, and the lower lid rises in a small smile.
 *
 * It is small, and made for the list Gestures of a character: Hinata Hyuga, who is shy and afraid to be a burden, and
 * whom a smile has saved. It moves only the lids and the look. How far the lids worry and smile is said by the character:
 * WorryMost and SmileMost.
 */
inline constexpr play::Effect shy_smile = {
    .name   = "shy_smile",
    .tracks = {
        {
            // Down, not fast, and up again a little slower.
            .keys = {
                {.to = {.of = {0.70f, 0.90f}}, .pace = 9.0f},
                {.at = {.times = 1.50f, .varies = {0.90f, 1.15f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 7.0f},
            },
            .outs     = {{play::Channel::LookY}, {play::Channel::Upper, play::Mix::Add, 0.22f}},
            .cut_pace = 18.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.0f, .over = 0.60f, .left = 0.90f, .left_gone = 0.90f},
        },
        {
            // The worry comes with it and is gone when she looks at you.
            .keys = {
                {.to = {.of = {0.90f, 1.00f}}, .pace = 8.0f},
                {.at = {.times = 1.60f}, .to = {.of = {0.0f, 0.0f}}, .pace = 7.0f},
            },
            .outs     = {{play::Channel::Slant, play::Mix::Add, -1.0f}},
            .cut_pace = 16.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.0f, .over = 0.70f, .left = 0.95f, .left_gone = 0.95f},
        },
        {
            // The smile.
            .keys = {
                {.at = {.times = 2.15f}, .to = {.of = {0.88f, 1.00f}}, .pace = 6.0f},
                {.at = {.times = 3.90f, .varies = {0.95f, 1.10f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 4.0f},
            },
            .outs     = {{play::Channel::Smile}},
            .cut_pace = 16.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.20f, .over = 1.00f, .left = 1.60f, .left_gone = 1.60f},
        },
    },
};
// clang-format on

}  // namespace effects

using ShySmile = play::PlayedAs<effects::shy_smile>;

}  // namespace eyes
