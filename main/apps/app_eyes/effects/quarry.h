/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// It has seen something that nobody else sees. The lids narrow a little, and the look is there with one jump. It
// follows slowly what runs there, to the other side, and never lets go of it. Then it is back on you with one jump, and
// the lids go back to their rest. Which way it runs, how far, and how long it is followed, is different every time.
//
// It is a gesture of a hunter, made for Mihawk of One Piece, who finds in a crowd at war the one who runs too fast for
// all others. Nothing of the iris moves, and there is no light in it.
// clang-format off
inline constexpr play::Effect quarry = {
    .name   = "quarry",
    .tracks = {
        {
            // The look.
            .keys = {
                {.at = {.times = 0.45f}, .to = {.of = {0.50f, 0.75f}, .other_way = 2}, .pace = 62.0f},
                {.at = {.times = 0.95f}, .to = {.times = -0.85f, .like = 0}, .pace = 1.5f},
                {.at = {.times = 3.30f, .varies = {0.90f, 1.15f}}, .to = {.times = 0.0f}, .pace = 62.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.6f, .left = 0.8f},
        },
        {
            // The lids. They let go when the look is back.
            .keys = {
                {.to = {.of = {0.13f, 0.17f}}, .pace = 9.0f},
                {.at = {.times = 3.90f}, .to = {.times = 0.0f}, .pace = 9.0f},
            },
            .outs     = {{play::Channel::Upper}, {play::Channel::Lower, play::Mix::Add, 1.3f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.5f, .left = 1.0f, .left_gone = 1.0f},
        },
    },
};
// clang-format on

}  // namespace effects

using Quarry = play::PlayedAs<effects::quarry>;

}  // namespace eyes
