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
 * A decision, and one blow. The pattern draws together quickly and stands still, as a fist that closes, while the eye stays
 * where it is. Then the iris thumps once, hard and short, and is back at once.
 *
 * A heartbeat has two thumps to a beat, and beats again. A strike draws back first and stays before you. This one does
 * neither.
 */
inline constexpr play::Effect single_blow = {
    .name   = "single_blow",
    .tracks = {
        {
            // The fist. With the stare the pattern is drawn together by 0.17 at most.
            .keys = {
                {.to = {.of = {0.85f, 1.00f}}, .pace = 13.0f},
                {.at = {.times = 0.62f, .varies = {0.80f, 1.25f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 75.0f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.17f, play::Character::StareTight}},
            .cut      = play::Cut::Rest,
            .cut_pace = 16.0f,
            .gone     = 0.02f,
            .after    = {.held = 0.0f, .over = 0.10f, .left = 0.12f, .left_gone = 0.12f},
        },
        {
            // The blow, in the picture in which the fist lets go.
            .follows  = true,
            .keys     = {{.to = {.of = {0.92f, 1.00f}}, .pace = 75.0f, .held = 0.10f, .back = 11.0f}},
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.17f}, {play::Channel::Tight, play::Mix::Add, -0.19f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 16.0f,
            .gone     = 0.02f,
            // The lids stay firm for a moment after it.
            .after    = {.held = 0.35f, .over = 0.55f, .left = 0.55f, .left_gone = 0.55f},
        },
    },
};
// clang-format on

}  // namespace effects

using SingleBlow = play::PlayedAs<effects::single_blow>;

}  // namespace eyes
