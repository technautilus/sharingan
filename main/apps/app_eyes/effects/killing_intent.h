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
// One moment for the lids and the pattern: counted in paces of the eye, which both have in common, and varies with it.
inline constexpr play::Time ItLetsGo = {.times = 13.6f, .per = play::Per::Pace};

/**
 * It fixes you. The look stays on you and the eye as near as it is. The upper lid sinks, so slowly that you see it only
 * after a moment, the lower one rises to meet it, and the pattern draws together with them, until only a narrow gap
 * looks at you. There everything stands still. Then it lets go.
 */
inline constexpr play::Effect killing_intent = {
    .name   = "killing_intent",
    .fits   = {.shapes = true},
    .tracks = {
        {
            .keys = {
                {.to = {.of = {0.92f, 1.00f}}, .pace = 1.3f},
                {.at = ItLetsGo, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
            },
            // The drawing is right up to 0.2, with the stare, and not beyond.
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.195f, play::Character::StareTight}},
            .cut      = play::Cut::Rest,
            .cut_pace = 12.0f,
            .gone     = 0.02f,
            .after    = {.held = 0.30f, .over = 1.0f, .left = 1.2f, .left_gone = 1.2f},
        },
        {
            // How far the lids close: the upper one goes nearly the whole of the way by itself.
            .keys = {
                {.to = {.of = {0.90f, 1.00f}}, .pace = 1.3f},
                {.at = ItLetsGo, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
            },
            .outs     = {{play::Channel::Upper, play::Mix::Add, 0.32f}, {play::Channel::Lower, play::Mix::Add, 0.95f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 12.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.30f, .over = 1.1f, .left = 1.7f, .left_gone = 1.7f},
        },
    },
};
// clang-format on

}  // namespace effects

using KillingIntent = play::PlayedAs<effects::killing_intent>;

}  // namespace eyes
