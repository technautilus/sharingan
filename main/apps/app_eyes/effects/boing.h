/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// Somebody has poked something soft. The eye gives way, bulges out, and wobbles like a pudding on a plate until it is
// still: in, out, in, out, each time less. Its pattern is pressed together and driven apart with it, a little more than
// the iris, so that the pupil wobbles most. How hard the poke was is different every time.
//
// One track presses the eye in and the other drives it out, by turns, and the wobble is what lies between them. It
// cannot be one track that goes to and fro: the player takes a value that comes to rest from below zero for one that is
// there.
// clang-format off
inline constexpr play::Effect boing = {
    .name   = "boing",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.085f, 0.120f}}, .pace = 46.0f},  // The poke,
            {.at = {.times = 0.10f}, .to = {.times = 0.0f}, .pace = 34.0f},
            {.at = {.times = 0.32f}, .to = {.of = {0.045f, 0.060f}}, .pace = 34.0f},
            {.at = {.times = 0.47f}, .to = {.times = 0.0f}, .pace = 30.0f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, -1.0f}, {play::Channel::Tight, play::Mix::Add, 1.3f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 24.0f,
        .gone     = 0.002f,
        .after    = {.held = 0.05f, .over = 0.15f, .left = 0.22f, .left_gone = 0.22f},
    }, {
        .keys = {
            {.at = {.times = 0.10f}, .to = {.of = {0.070f, 0.095f}}, .pace = 34.0f},  // and the bulge after it.
            {.at = {.times = 0.26f}, .to = {.times = 0.0f}, .pace = 34.0f},
            {.at = {.times = 0.47f}, .to = {.of = {0.028f, 0.040f}}, .pace = 30.0f},
            {.at = {.times = 0.64f}, .to = {.times = 0.0f}, .pace = 20.0f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 1.0f}, {play::Channel::Tight, play::Mix::Add, -1.3f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 24.0f,
        .gone     = 0.002f,
        .after    = {.held = 0.05f, .over = 0.22f, .left = 0.32f, .left_gone = 0.32f},
    }},
};
// clang-format on

}  // namespace effects

using Boing = play::PlayedAs<effects::boing>;

}  // namespace eyes
