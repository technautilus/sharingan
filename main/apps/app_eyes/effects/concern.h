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
 * Somebody is on her mind. The look goes aside with wide, worried lids and stays there for a moment. Then it is back,
 * the worry goes, and she smiles a little: all is well.
 *
 * It is small, and made for the list Gestures of a character: Sakura, who worries about others. It begins as her
 * `single_blow` does, and ends in relief and not in a decision. How far the lids worry and smile is said by the
 * character: WorryMost and SmileMost.
 */
inline constexpr play::Effect concern = {
    .name   = "concern",
    .tracks = {
        {
            // Somebody is there, at one side or the other.
            .keys = {
                {.to = {.of = {0.60f, 0.85f}, .other_way = 2}, .pace = 26.0f},
                {.at = {.times = 1.20f}, .to = {.of = {0.0f, 0.0f}}, .pace = 30.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.0f, .over = 0.25f, .left = 0.30f, .left_gone = 0.30f},
        },
        {
            // The worry: wide lids that slant. It goes when the look is back.
            .keys = {
                {.to = {.of = {0.90f, 1.00f}}, .pace = 20.0f},
                {.at = {.times = 1.35f}, .to = {.of = {0.0f, 0.0f}}, .pace = 9.0f},
            },
            .outs     = {{play::Channel::Slant, play::Mix::Add, -1.0f}, {play::Channel::Upper, play::Mix::Add, -0.70f},
                         {play::Channel::Lower, play::Mix::Add, -0.60f}},
            .cut_pace = 16.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.0f, .over = 0.60f, .left = 0.80f, .left_gone = 0.80f},
        },
        {
            // The relief.
            .keys = {
                {.at = {.times = 1.65f}, .to = {.of = {0.90f, 1.00f}}, .pace = 10.0f},
                {.at = {.times = 2.90f, .varies = {0.92f, 1.10f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
            },
            .outs     = {{play::Channel::Smile}},
            .cut_pace = 16.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.20f, .over = 0.90f, .left = 1.40f, .left_gone = 1.40f},
        },
    },
};
// clang-format on

}  // namespace effects

using Concern = play::PlayedAs<effects::concern>;

}  // namespace eyes
