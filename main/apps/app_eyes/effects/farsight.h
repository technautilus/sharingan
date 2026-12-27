/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {

namespace effects {

/**
 * @brief The eye sees far away, like a telescope: the iris comes nearer in two short pulls, each of them sharp and with
 * a rest behind it, looks for a moment at what it has found, and goes back softly. With each pull the pattern draws
 * together a little, as an eye does that focuses, and it opens again on the way back.
 *
 * It is made for the Byakugan, which sees for miles, and needs no pattern at all: the pale eye at rest shows it, too.
 */
inline constexpr play::Effect farsight = {
    .name   = "farsight",
    .tracks = {{
        .keys =
            {
                {.to = {.of = {0.45f, 0.60f}}, .pace = 26.0f},
                {.at = {.times = 0.45f, .varies = {0.75f, 1.30f}}, .to = {.of = {0.90f, 1.00f}}, .pace = 30.0f},
                {.at = {.times = 1.35f, .varies = {0.90f, 1.35f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
            },
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.18f}, {play::Channel::Tight, play::Mix::Add, 0.12f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.004f,
        .after    = {.held = 0.1f, .over = 0.9f, .left = 1.3f, .left_gone = 1.3f},
    }},
};

}  // namespace effects

using Farsight = play::PlayedAs<effects::farsight>;

}  // namespace eyes
