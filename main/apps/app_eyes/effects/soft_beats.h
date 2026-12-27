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
 * @brief Two soft beats, felt more than seen: the iris swells a little, and a second later once more. The second one
 * sinks back so slowly that the look can rest in it. It is for an eye that holds your look and is moved by it. What
 * thumps like a heart in the silence, hard and in pairs, is heartbeat.h.
 *
 * It only moves the ball and its pattern, and lights nothing.
 */
inline constexpr play::Effect soft_beats = {
    .name   = "soft_beats",
    .tracks = {{
        .keys = {
            // It swells in a quarter of a second, not at once, and sinks back.
            {.to = {.of = {0.80f, 1.00f}}, .pace = 16.0f, .held = 0.22f, .back = 6.0f},
            {.at = {.times = 1.0f, .varies = {0.95f, 1.12f}},
             .to = {.of = {0.85f, 1.00f}}, .pace = 16.0f, .held = 0.22f, .back = 2.4f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.050f}, {play::Channel::Tight, play::Mix::Add, -0.110f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.01f,  // Of a full beat: a fifth of a pixel.
        // The look is held until nearly nothing is left of the second beat.
        .after    = {.held = 2.0f, .over = 2.4f, .left = 2.9f, .left_gone = 2.9f},
    }},
};
// clang-format on

}  // namespace effects

using SoftBeats = play::PlayedAs<effects::soft_beats>;

}  // namespace eyes
