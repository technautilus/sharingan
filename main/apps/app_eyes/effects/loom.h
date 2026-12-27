/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// Something comes nearer in the dark. The eye grows, slowly and without a stop: its rings widen, and its lids give way,
// so that all of the eye is nearer and not only the ball in it. Then it is too near. There it stays for a moment, and
// then it is back where it was. How long it takes, and how near it comes, is different every time.
//
// It begins so slowly that one sees late that it moves: the first key is a small part of the way at an easy pace, and
// the second takes over before that has come to rest.
// clang-format off
inline constexpr play::Effect loom = {
    .name   = "loom",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.30f, 0.40f}}, .pace = 1.8f},
            {.at = {.times = 0.7f, .varies = {0.85f, 1.30f}}, .to = {.of = {0.90f, 1.00f}}, .pace = 1.5f},
            {.at = {.times = 3.0f, .varies = {0.90f, 1.20f}}, .to = {.times = 0.0f}, .pace = 5.0f},
        },
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.27f}, {play::Channel::Tight, play::Mix::Add, -0.18f},
                     {play::Channel::Upper, play::Mix::Add, -1.0f}, {play::Channel::Lower, play::Mix::Add, -1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 14.0f,
        .gone     = 0.004f,
        .after    = {.held = 0.30f, .over = 1.20f, .left = 1.5f, .left_gone = 1.5f},
    }},
};
// clang-format on

}  // namespace effects

using Loom = play::PlayedAs<effects::loom>;

}  // namespace eyes
