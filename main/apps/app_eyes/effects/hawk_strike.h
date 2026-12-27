/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// One clean cut, after the sword of Mihawk in One Piece. The eye has not moved. Then it is there, with one thrust,
// stands still, and draws back as if nothing had been. There is no light in it, and no second thrust. How hard it
// strikes, and how long it stands, is different every time.
//
// The measuring before it belongs to the character: its lids narrow in the stare that begins every power.
// clang-format off
inline constexpr play::Effect hawk_strike = {
    .name   = "hawk_strike",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.160f, 0.200f}}, .pace = 62.0f},
            {.at = {.times = 0.45f, .varies = {0.80f, 1.40f}}, .to = {.times = 0.0f}, .pace = 7.0f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 1.0f}, {play::Channel::Tight, play::Mix::Add, 0.4f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.002f,
        .after    = {.held = 0.20f, .over = 0.45f, .left = 0.65f, .left_gone = 0.65f},
    }},
};
// clang-format on

}  // namespace effects

using HawkStrike = play::PlayedAs<effects::hawk_strike>;

}  // namespace eyes
