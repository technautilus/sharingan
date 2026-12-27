/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// A hawk has found its prey. The eye fixes you: for a moment its rings draw together, slowly and without a sound. Then
// it is there, with one thrust and a flash of its light, stands still, and draws back as if nothing had been. How long
// it aims and how hard it strikes is different every time.
//
// The first track is the ball, the second its light. The light comes with the thrust, not before: both begin at the
// same part of the time.
// clang-format off
inline constexpr play::Effect hawk_strike = {
    .name   = "hawk_strike",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.030f, 0.045f}}, .pace = 5.0f},  // It aims,
            {.at = {.times = 0.55f}, .to = {.of = {0.115f, 0.145f}}, .pace = 62.0f},  // strikes,
            {.at = {.times = 0.95f}, .to = {.times = 0.0f}, .pace = 7.0f},  // and lets go of you.
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 1.0f}, {play::Channel::Tight, play::Mix::Add, 0.9f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.002f,
        .after    = {.held = 0.20f, .over = 0.45f, .left = 0.65f, .left_gone = 0.65f},
    }, {
        .keys = {
            {.at = {.times = 0.55f}, .to = {.of = {0.80f, 1.00f}}, .pace = 55.0f},
            {.at = {.times = 0.75f}, .to = {.times = 0.0f}, .pace = 6.0f},
        },
        .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.30f, .over = 0.80f, .left = 0.80f, .left_gone = 0.80f},  // Nothing follows into the light.
    }},
};
// clang-format on

}  // namespace effects

using HawkStrike = play::PlayedAs<effects::hawk_strike>;

}  // namespace eyes
