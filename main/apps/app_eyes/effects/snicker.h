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
 * @brief The eye laughs to itself. The look slides into a corner, the lower lid comes up as cheeks push it, and the iris
 * shakes two to four times, never evenly. Then it is back on you at once, and the grin goes last.
 *
 * It is small, and made for the list Gestures of a character: the Hollow in Ichigo, who laughs with nobody near. How far
 * the lid comes up is said by the character: SmileMost. Laugh is what he does with his power: there he comes at you.
 */
inline constexpr play::Effect snicker = {
    .name   = "snicker",
    .tracks = {
        {
            // The grin.
            .keys = {
                {.to = {.of = {0.85f, 1.00f}}, .pace = 20.0f},
                {.at = {.times = 1.45f}, .to = {.times = 0.0f}, .pace = 9.0f},
            },
            .outs     = {{play::Channel::Smile}, {play::Channel::Upper, play::Mix::Add, 0.12f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.4f, .left = 1.0f},
        },
        {
            // Into the corner, and back at you.
            .keys = {
                {.at = {.times = 0.10f}, .to = {.times = 0.55f, .other_way = 2}, .pace = 24.0f},
                {.at = {.times = 1.25f}, .to = {.times = 0.0f}, .pace = 75.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut_pace = 40.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.3f, .left = 0.4f},
        },
        {
            // It shakes.
            .beats    = {2, 4},
            .every    = {.times = 0.17f, .varies = {0.75f, 1.40f}},
            .keys     = {{.at = {.times = 0.30f}, .to = {.of = {0.60f, 1.00f}}, .pace = 55.0f, .held = 0.05f, .back = 40.0f}},
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.050f}, {play::Channel::Lower, play::Mix::Add, 0.14f}},
            .cut_pace = 20.0f,
            .gone     = 0.02f,
            .after    = {.over = 0.2f, .left = 0.25f, .left_gone = 0.25f},
        },
    },
};
// clang-format on

}  // namespace effects

using Snicker = play::PlayedAs<effects::snicker>;

}  // namespace eyes
