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
 * Sand closes around somebody from all sides, and presses. The edge of the iris draws in slowly, in one movement
 * without a step, and stands there, while the lids do not move at all. Then it presses once, hard and short, and both lids
 * come in with it, as a hand that closes. Iris and lids let go slowly, together.
 *
 * The eye never comes nearer, and is never larger than it was: by that it differs from a clench, which trembles and
 * springs open. The edge can only move with the whole iris (`Near`, below zero): `Tight` leaves it where it is, and moves
 * what lies inside it.
 */
inline constexpr play::Effect sand_coffin = {
    .name   = "sand_coffin",
    .fits   = {.white = 1},  // Rings that go on to the corners have no edge that could close in.
    .tracks = {
        {
            // How far it has closed: 1 is all that the press does.
            .keys = {
                {.to = {.of = {0.52f, 0.60f}}, .pace = 1.7f},
                // It has nearly come to rest. Three pictures, and it has pressed.
                {.at = {.times = 3.0f, .varies = {0.93f, 1.07f}}, .to = {.of = {0.94f, 1.00f}}, .pace = 75.0f,
                 .held = 0.30f, .back = 2.3f},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, -0.34f}, {play::Channel::Tight, play::Mix::Add, 0.16f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 12.0f,
            .gone     = 0.01f,
            // The lids and the look wait until it has let go.
            .after    = {.held = 2.0f, .over = 2.3f, .left = 2.9f, .left_gone = 2.9f},
        },
        {
            // The lids, in the picture in which it presses. They do not shut: the eye goes on looking.
            .follows  = true,
            .keys     = {{.to = {.of = {0.92f, 1.00f}}, .pace = 60.0f, .held = 0.30f, .back = 3.2f}},
            .outs     = {{play::Channel::Upper, play::Mix::Add, 0.32f}, {play::Channel::Lower, play::Mix::Add, 0.70f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 12.0f,
            .gone     = 0.01f,
            .after    = {.held = 1.5f, .over = 2.0f, .left = 2.1f, .left_gone = 2.1f},
        },
    },
};
// clang-format on

}  // namespace effects

using SandCoffin = play::PlayedAs<effects::sand_coffin>;

}  // namespace eyes
