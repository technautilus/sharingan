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
 * @brief The eye lights up at once, and sees something that you do not: its look jumps to a place beside you, the lids
 * narrow, and it stays there for a moment. Then it is on you again, and the light goes out slowly.
 *
 * It never turns or swells the pattern. The light costs what that of the glow costs.
 */
inline constexpr play::Effect omen = {
    .name   = "omen",
    .tracks = {
        // The light is there before the look goes, and still there when it is back.
        {.keys     = {{.to = {.of = {0.88f, 1.00f}}, .pace = 24.0f, .held = 3.1f, .back = 2.6f}},
         .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
         .cut_pace = 20.0f,
         .gone     = 0.02f,
         .after    = {.held = 0.8f, .over = 1.2f, .left = 1.8f, .left_gone = 1.8f}},
        // To one side or to the other, far, and a little up or down.
        {.keys     = {{.at = {.times = 0.75f, .varies = {0.85f, 1.25f}},
                       .to = {.of = {0.65f, 0.90f}, .other_way = 2}, .pace = 26.0f, .held = 1.7f, .back = 26.0f}},
         .outs     = {{play::Channel::LookX}, {play::Channel::LookY, play::Mix::Add, 0.35f}},
         .cut_pace = 26.0f,
         .gone     = 0.004f,
         .after    = {.held = 0.3f, .over = 0.5f, .left = 0.6f, .left_gone = 0.6f}},
        // The lids narrow while it looks there.
        {.keys     = {{.at = {.times = 0.85f}, .to = {.of = {0.80f, 1.00f}}, .pace = 12.0f, .held = 1.7f, .back = 8.0f}},
         .outs     = {{play::Channel::Upper, play::Mix::Add, 0.16f}, {play::Channel::Lower, play::Mix::Add, 0.22f}},
         .cut_pace = 16.0f,
         .gone     = 0.01f,
         .after    = {.held = 0.4f, .over = 0.6f, .left = 0.9f, .left_gone = 0.9f}},
    },
};
// clang-format on

}  // namespace effects

using Omen = play::PlayedAs<effects::omen>;

}  // namespace eyes
