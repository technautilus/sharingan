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
 * It fixes you. The eye stays where it is and as large as it is, and only its pattern draws together, very slowly, for
 * three seconds. Then it lets go.
 */
inline constexpr play::Effect killing_intent = {
    .name   = "killing_intent",
    .fits   = {.shapes = true},
    .tracks = {{
        .keys = {
            {.to = {.of = {0.92f, 1.00f}}, .pace = 1.5f},
            {.at = {.times = 3.2f, .varies = {0.92f, 1.10f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
        },
        // The drawing is right up to 0.2, with the stare, and not beyond.
        .outs     = {{play::Channel::Tight, play::Mix::Add, 0.195f, play::Character::StareTight}},
        .cut      = play::Cut::Rest,
        .cut_pace = 12.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.30f, .over = 1.0f, .left = 1.2f, .left_gone = 1.2f},
    }},
};
// clang-format on

}  // namespace effects

using KillingIntent = play::PlayedAs<effects::killing_intent>;

}  // namespace eyes
