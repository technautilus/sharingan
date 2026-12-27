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
 * @brief One deep breath: the upper lid sinks slowly while the pattern draws together a little, then the lid rises, a
 * little higher than it was, and both come to rest. Nothing jumps.
 *
 * It is a gesture, made for the Sage Mode of Naruto Uzumaki. His power, Gather, has other marks: there no lid moves while
 * the pattern draws together.
 */
inline constexpr play::Effect deep_breath = {
    .name   = "deep_breath",
    .tracks = {
        {
            .keys = {
                {.to = {.times = 0.48f}, .pace = 2.6f},
                {.at = {.times = 2.3f}, .to = {.times = -0.25f}, .pace = 2.4f},
                {.at = {.times = 4.3f}, .to = {.times = 0.0f}, .pace = 2.0f},
            },
            .outs     = {{play::Channel::Upper}, {play::Channel::Lower, play::Mix::Add, 0.25f}},
            .cut_pace = 8.0f,
            .gone     = 0.01f,
            .after    = {.over = 1.6f, .left = 2.6f},
        },
        {
            .keys = {
                {.to = {.times = 1.0f}, .pace = 1.8f},
                {.at = {.times = 2.3f}, .to = {.times = 0.0f}, .pace = 1.8f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.08f}},
            .cut_pace = 12.0f,
            .gone     = 0.01f,
            .after    = {.over = 3.2f, .left = 4.0f},
        },
    },
};
// clang-format on

}  // namespace effects

using DeepBreath = play::PlayedAs<effects::deep_breath>;

}  // namespace eyes
