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
 * @brief The eye grins, and then it means it: the lower lid comes up and the upper one meets it a little, for a second.
 * Then both are wide open at once, the iris comes nearer, and it looks straight at you and does not blink.
 *
 * It is the signature of Naruto Uzumaki, who is cheerful and never goes back on his word. The lids do nearly all of it.
 * A description cannot say a smile yet, so the grin is only as good as a lower lid that comes up.
 *
 * All of its moments are in 1 / the pace of the eye: the two lids and the iris change together.
 */
inline constexpr play::Effect grin = {
    .name   = "grin",
    .tracks = {
        {
            // The lower lid.
            .keys = {
                {.to = {.times = 1.00f}, .pace = 26.0f},
                {.at = {.times = 5.0f, .per = play::Per::Pace}, .to = {.times = -1.00f}, .pace = 45.0f},
                {.at = {.times = 13.5f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 6.0f},
            },
            .outs     = {{play::Channel::Lower}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.7f, .left = 1.3f},
        },
        {
            // The upper one.
            .keys = {
                {.to = {.times = 0.12f}, .pace = 26.0f},
                {.at = {.times = 5.0f, .per = play::Per::Pace}, .to = {.times = -1.00f}, .pace = 45.0f},
                {.at = {.times = 13.5f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 6.0f},
            },
            .outs     = {{play::Channel::Upper}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.7f, .left = 1.3f},
        },
        {
            // The firm look.
            .keys = {
                {.at = {.times = 5.0f, .per = play::Per::Pace}, .to = {.of = {0.85f, 1.00f}}, .pace = 24.0f},
                {.at = {.times = 13.5f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 5.0f},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.11f, play::Character::StareNear}},
            .cut_pace = 16.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.10f, .over = 0.80f, .left = 1.35f, .left_gone = 1.35f},
        },
    },
};
// clang-format on

}  // namespace effects

using Grin = play::PlayedAs<effects::grin>;

}  // namespace eyes
