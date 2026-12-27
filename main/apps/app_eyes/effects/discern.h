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
 * @brief It has noticed something about you. The lower lid comes up first, the upper one a little way after it, and the iris
 * draws together slowly, as an eye does that looks for a detail. It stays so, and then all of it lets go at once.
 *
 * It is small, and made for the list Gestures of a character: the grown Boruto Uzumaki, whose eye uncovers hidden details
 * and knows the next move of an opponent. The look does not leave you. There is no light and no anger in it.
 */
inline constexpr play::Effect discern = {
    .name   = "discern",
    .tracks = {
        {
            // The lids: the lower one does most of it.
            .keys = {
                {.to = {.times = 1.0f}, .pace = 7.0f},
                {.at = {.times = 2.6f, .varies = {0.85f, 1.15f}}, .to = {.times = 0.0f}, .pace = 16.0f},
            },
            .outs     = {{play::Channel::Lower, play::Mix::Add, 0.80f}, {play::Channel::Upper, play::Mix::Add, 0.20f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.25f, .left = 0.45f},
        },
        {
            // The iris goes on drawing together for as long as he looks.
            .keys = {
                {.at = {.times = 0.3f}, .to = {.of = {0.85f, 1.00f}}, .pace = 1.8f},
                {.at = {.times = 2.6f}, .to = {.of = {0.0f, 0.0f}}, .pace = 16.0f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.17f}, {play::Channel::Near, play::Mix::Add, 0.05f}},
            .cut_pace = 20.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.0f, .over = 0.25f, .left = 0.45f, .left_gone = 0.45f},
        },
    },
};
// clang-format on

}  // namespace effects

using Discern = play::PlayedAs<effects::discern>;

}  // namespace eyes
