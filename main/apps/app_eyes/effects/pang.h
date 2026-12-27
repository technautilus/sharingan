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
 * @brief A pain in the eye that comes twice, the second time harder: the iris draws together, and the lids press down on it.
 * After the second one they stay nearly shut and let go slowly, as somebody rests until it has gone.
 *
 * It is small, and made for the list Gestures of a character: Toneri Otsutsuki, whose eyes hurt while they change, in
 * pulses that get worse and go when he rests. The look stays where it is, and nothing shines: tide.h is the same pulse when
 * it is a power.
 */
inline constexpr play::Effect pang = {
    .name   = "pang",
    .tracks = {
        {
            // The lids.
            .keys = {
                {.to = {.of = {0.40f, 0.50f}}, .pace = 12.0f, .held = 0.20f, .back = 5.0f},
                {.at = {.times = 1.05f, .varies = {0.95f, 1.08f}}, .to = {.of = {0.82f, 0.90f}}, .pace = 12.0f,
                 .held = 1.00f, .back = 2.6f},
            },
            .outs     = {{play::Channel::Upper}, {play::Channel::Lower, play::Mix::Add, 0.45f}},
            .cut_pace = 14.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.0f, .over = 1.60f, .left = 2.10f, .left_gone = 2.10f},
        },
        {
            // The iris, together with them. It lets go sooner.
            .keys = {
                {.to = {.of = {0.45f, 0.55f}}, .pace = 14.0f, .held = 0.20f, .back = 5.0f},
                {.at = {.times = 1.05f, .varies = {0.95f, 1.08f}}, .to = {.of = {0.90f, 1.00f}}, .pace = 14.0f,
                 .held = 0.60f, .back = 3.0f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.12f}},
            .cut_pace = 14.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.0f, .over = 1.40f, .left = 1.90f, .left_gone = 1.90f},
        },
    },
};
// clang-format on

}  // namespace effects

using Pang = play::PlayedAs<effects::pang>;

}  // namespace eyes
