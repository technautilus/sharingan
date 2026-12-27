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
 * @brief The eye has gathered its strength in stillness, and opens once: the iris comes nearer in one slow wave, the
 * pattern widens a little with it, stands for a moment, and sinks back as slowly. Nothing jumps, trembles or shines.
 *
 * It is made for the Sage Mode of Naruto Uzumaki, who must not move while he gathers the energy of nature. It only
 * moves the ball and never turns the pattern: a picture of it draws the shapes once.
 */
inline constexpr play::Effect gather = {
    .name   = "gather",
    .tracks = {{
        .keys = {
            // It is there after a second and a half: a pace of 47 arrives in a tenth of a second.
            {.to = {.of = {0.92f, 1.00f}}, .pace = 3.2f},
            // So many seconds after its beginning it begins to sink.
            {.at = {.times = 1.0f, .varies = {2.4f, 3.0f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 2.4f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.13f, play::Character::StareNear},
                     {play::Channel::Tight, play::Mix::Add, -0.10f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 12.0f,
        .gone     = 0.01f,  // An eighth of a pixel at the rim of the iris.
        // In 1 / the pace at which it sinks: the lids go back with it.
        .after    = {.held = 0.6f, .over = 4.0f, .left = 6.7f, .left_gone = 6.7f, .per = play::Per::Key},
    }},
};
// clang-format on

}  // namespace effects

using Gather = play::PlayedAs<effects::gather>;

}  // namespace eyes
