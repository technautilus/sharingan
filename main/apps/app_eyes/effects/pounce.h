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
 * @brief A cat jumps. It grins and the lids sink further, the iris goes back a little, and it shifts to and fro on the
 * spot, as a cat does before it jumps. Then the lids fly open and it leaps at you in one go, lands a little less near,
 * stays there, and goes back when it likes.
 *
 * The second track begins with the last key of the first: so the leap comes in the picture in which the crouch ends,
 * whenever the dice say that this is.
 */
inline constexpr play::Effect pounce = {
    .name   = "pounce",
    .tracks = {{
        // The crouch.
        .keys = {
            {.to = {.of = {0.75f, 1.00f}}, .pace = 11.0f},
            {.at = {.times = 0.34f}, .to = {.times = 0.60f, .like = 0}, .pace = 26.0f},
            {.at = {.times = 0.46f}, .to = {.times = 1.00f, .like = 0}, .pace = 26.0f},
            {.at = {.times = 0.58f}, .to = {.times = 0.60f, .like = 0}, .pace = 26.0f},
            {.at = {.times = 0.70f}, .to = {.times = 1.10f, .like = 0}, .pace = 26.0f},
            {.at = {.times = 1.0f, .varies = {0.85f, 1.35f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 75.0f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, -0.090f}, {play::Channel::Tight, play::Mix::Add, 0.080f},
                     {play::Channel::Upper, play::Mix::Add, 0.260f},
                     {play::Channel::Smile, play::Mix::Add, 0.900f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.0f, .over = 0.10f, .left = 0.12f, .left_gone = 0.12f},
    }, {
        // The leap, and the landing.
        .follows  = true,
        .keys     = {
            {.to = {.of = {0.88f, 1.00f}}, .pace = 75.0f},
            {.at = {.times = 0.16f}, .to = {.times = 0.72f, .like = 0}, .pace = 20.0f},
            {.at = {.times = 1.0f, .varies = {1.10f, 1.90f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.240f}, {play::Channel::Tight, play::Mix::Add, -0.080f},
                     {play::Channel::Upper, play::Mix::Add, -1.0f}, {play::Channel::Lower, play::Mix::Add, -1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.10f, .over = 0.80f, .left = 1.20f, .left_gone = 1.20f},
    }},
};
// clang-format on

}  // namespace effects

using Pounce = play::PlayedAs<effects::pounce>;

}  // namespace eyes
