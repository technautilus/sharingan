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
 * @brief The eye grins, and then it means it: the lower lid is pushed up from below, as cheeks do that, for a second.
 * Then both lids are wide open at once, the upper one a little angry, the iris comes nearer, and it looks straight at
 * you and does not blink.
 *
 * It is the signature of Naruto Uzumaki, who is cheerful and never goes back on his word. The lids do nearly all of it.
 * How far they smile, and how firm the look gets, is said by the character: SmileMost and AngerMost. An eye without a
 * smile only opens, and comes nearer.
 *
 * All of its moments are in 1 / the pace of the eye: the lids and the iris change together.
 */
inline constexpr play::Effect grin = {
    .name   = "grin",
    .tracks = {
        {
            // The grin.
            .keys = {
                {.to = {.times = 1.00f}, .pace = 26.0f},
                {.at = {.times = 5.0f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 45.0f},
            },
            .outs     = {{play::Channel::Smile}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.7f, .left = 1.3f},
        },
        {
            // Both lids fly open.
            .keys = {
                {.at = {.times = 5.0f, .per = play::Per::Pace}, .to = {.times = 1.00f}, .pace = 45.0f},
                {.at = {.times = 13.5f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 6.0f},
            },
            .outs     = {{play::Channel::Upper, play::Mix::Add, -1.0f}, {play::Channel::Lower, play::Mix::Add, -1.0f}},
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
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.11f, play::Character::StareNear},
                         {play::Channel::Slant, play::Mix::Add, 0.8f}},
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
