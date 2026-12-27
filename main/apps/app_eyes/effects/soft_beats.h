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
 * @brief A look that slips away once more, comes back and holds yours, and while it holds it two soft beats, felt more
 * than seen: the iris swells a little, and a second later once more. The second one sinks back so slowly that the look
 * can rest in it. It is for an eye that is shy of you and moved by you. What thumps like a heart in the silence, hard
 * and in pairs, is heartbeat.h.
 *
 * It moves the look, the lid, the ball and its pattern, and lights nothing.
 */
inline constexpr play::Effect soft_beats = {
    .name   = "soft_beats",
    .tracks = {
        // The look slips down, and the lid sinks with it. One quick movement brings it back.
        {.keys     = {{.to = {.of = {0.75f, 1.00f}}, .pace = 11.0f, .held = 0.36f, .back = 20.0f}},
         .outs     = {{play::Channel::LookY, play::Mix::Add, 0.80f}, {play::Channel::Upper, play::Mix::Add, 0.30f}},
         .cut_pace = 18.0f,
         .gone     = 0.004f,
         .after    = {.held = 0.3f, .over = 0.5f, .left = 0.7f, .left_gone = 0.7f}},
        // A little aside as well, to one side or to the other.
        {.keys     = {{.to = {.of = {0.25f, 0.60f}, .other_way = 2}, .pace = 11.0f, .held = 0.36f, .back = 20.0f}},
         .outs     = {{play::Channel::LookX}},
         .cut_pace = 18.0f,
         .gone     = 0.004f,
         .after    = {.held = 0.3f, .over = 0.5f, .left = 0.7f, .left_gone = 0.7f}},
        // Then it is on you, and the iris swells twice, in a quarter of a second and not at once.
        {.keys = {
            {.at = {.times = 2.7f},
             .to = {.of = {0.80f, 1.00f}}, .pace = 16.0f, .held = 0.22f, .back = 6.0f},
            {.at = {.times = 3.7f, .varies = {0.97f, 1.03f}},
             .to = {.of = {0.85f, 1.00f}}, .pace = 16.0f, .held = 0.22f, .back = 2.2f},
         },
         .outs     = {{play::Channel::Near, play::Mix::Add, 0.050f}, {play::Channel::Tight, play::Mix::Add, -0.110f}},
         .cut_pace = 16.0f,
         .gone     = 0.01f,  // Of a full beat: a fifth of a pixel.
         // The look is held until nearly nothing is left of the second beat.
         .after    = {.held = 1.9f, .over = 1.9f, .left = 3.2f, .left_gone = 3.2f}},
    },
};
// clang-format on

}  // namespace effects

using SoftBeats = play::PlayedAs<effects::soft_beats>;

}  // namespace eyes
