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
 * @brief The eye is sad for a while. Its upper lid sinks slowly and slants, with the inner corner up, hangs there for
 * one to two seconds, and comes back as slowly. The look stays on you, and nothing else moves.
 *
 * It is small, and made for the list Gestures of a character: Ulquiorra in his second release. How far the lid slants is
 * said by the character: WorryMost. In an eye without a worry it only sinks.
 */
inline constexpr play::Effect sorrow = {
    .name   = "sorrow",
    .tracks = {{
        .keys = {
            {.to = {.times = 1.0f}, .pace = 2.4f},
            {.at = {.times = 1.0f, .varies = {2.7f, 3.6f}}, .to = {.times = 0.0f}, .pace = 2.0f},
        },
        .outs     = {{play::Channel::Slant, play::Mix::Add, -1.0f}, {play::Channel::Upper, play::Mix::Add, 0.30f}},
        .cut_pace = 12.0f,
        .gone     = 0.01f,
        .after    = {.over = 2.0f, .left = 3.4f, .left_gone = 3.4f},
    }},
};
// clang-format on

}  // namespace effects

using Sorrow = play::PlayedAs<effects::sorrow>;

}  // namespace eyes
