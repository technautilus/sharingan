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
 * @brief The lower lid creeps up, stays, and lets go. The upper one goes a little way to meet it.
 *
 * It is a gesture, made for Naruto Uzumaki with the chakra of the Nine-Tails. How far the lower lid comes is said by
 * SmileMost of the character. With an angry upper lid it is a sneer: in an eye with level lids it would be a smile.
 */
inline constexpr play::Effect sneer = {
    .name   = "sneer",
    .tracks = {
        {
            .keys = {
                {.to = {.times = 1.0f}, .pace = 7.0f},
                {.at = {.times = 1.5f, .varies = {0.85f, 1.20f}}, .to = {.times = 0.0f}, .pace = 13.0f},
            },
            .outs     = {{play::Channel::Smile}, {play::Channel::Upper, play::Mix::Add, 0.12f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.30f, .left = 0.70f},
        },
    },
};
// clang-format on

}  // namespace effects

using Sneer = play::PlayedAs<effects::sneer>;

}  // namespace eyes
