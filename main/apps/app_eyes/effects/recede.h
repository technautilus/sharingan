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
 * @brief The eye goes out. The iris draws far back, slowly and without a tremble, while the pupil opens in it. It stays
 * a small point in its ball for a breath or longer, and comes back as slowly. No light, and the lids do nothing.
 *
 * It is the nearest that the engine has to an iris that goes dark: an effect can add light and take none away.
 */
inline constexpr play::Effect recede = {
    .name   = "recede",
    .fits   = {.white = 1},  // Rings that go on to the corners leave no white to be small in.
    .tracks = {{
        .keys = {
            {.to = {.of = {0.94f, 1.00f}}, .pace = 2.6f},
            {.at = {.times = 1.0f, .varies = {2.2f, 3.3f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 2.4f},
        },
        // With what the stare has done: the ball a little less than half as large, and the pattern spread in it.
        .outs     = {{play::Channel::Near, play::Mix::Add, -0.46f, play::Character::StareNear},
                     {play::Channel::Tight, play::Mix::Add, -0.16f, play::Character::StareTight}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.005f,
        .after    = {.held = 1.6f, .over = 2.6f, .left = 3.4f, .left_gone = 3.4f},
    }},
};
// clang-format on

}  // namespace effects

using Recede = play::PlayedAs<effects::recede>;

}  // namespace eyes
