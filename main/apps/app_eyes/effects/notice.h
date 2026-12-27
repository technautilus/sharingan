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
 * @brief The look jumps up and aside to a place where there is nothing, and the lids narrow a little while it holds the
 * place. Then it is back on you, and the lids are as before. To which side is up to the dice, and it is only one.
 *
 * It is a gesture, made for the Six Paths Sage Mode of Naruto Uzumaki: his power, Sense, begins in the same way, and goes
 * on with a wider eye and a light. Here is neither.
 */
inline constexpr play::Effect notice = {
    .name   = "notice",
    .tracks = {
        {
            .keys = {
                {.to = {.times = 0.92f, .other_way = 2}, .pace = 110.0f},
                {.at = {.times = 3.2f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 110.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut_pace = 60.0f,
            .gone     = 0.002f,
            .after    = {.over = 0.08f, .left = 0.10f},
        },
        {
            .keys = {
                {.to = {.of = {0.30f, 0.45f}}, .pace = 110.0f},
                {.at = {.times = 3.2f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 110.0f},
            },
            .outs     = {{play::Channel::LookY, play::Mix::Add, -1.0f}},
            .cut_pace = 60.0f,
            .gone     = 0.002f,
            .after    = {.over = 0.08f, .left = 0.10f},
        },
        {
            // The lids: a fifth of the way narrower while it looks there.
            .keys = {
                {.at = {.times = 0.3f, .per = play::Per::Pace}, .to = {.times = 0.20f}, .pace = 14.0f},
                {.at = {.times = 3.3f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 14.0f},
            },
            .outs     = {{play::Channel::Upper}, {play::Channel::Lower, play::Mix::Add, 0.5f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.20f, .left = 0.50f},
        },
    },
};
// clang-format on

}  // namespace effects

using Notice = play::PlayedAs<effects::notice>;

}  // namespace eyes
