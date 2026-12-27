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
 * @brief It has judged you. Both lids come a little together at once, the upper one slants as if in anger, and they stay so
 * without a move, for as long every time. Then they are as before.
 *
 * It is small, and made for the list Gestures of a character: Neji Hyuga in the exams, who reads people and tells them what
 * their fate is. The look does not leave you, and nothing shines. How far the lid slants is said by the character:
 * AngerMost.
 */
inline constexpr play::Effect verdict = {
    .name   = "verdict",
    .tracks = {
        {
            .keys = {
                {.to = {.times = 1.0f}, .pace = 30.0f},
                {.at = {.times = 1.9f}, .to = {.times = 0.0f}, .pace = 14.0f},
            },
            .outs     = {{play::Channel::Upper, play::Mix::Add, 0.16f}, {play::Channel::Lower, play::Mix::Add, 0.22f},
                         {play::Channel::Slant}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.25f, .left = 0.50f},
        },
    },
};
// clang-format on

}  // namespace effects

using Verdict = play::PlayedAs<effects::verdict>;

}  // namespace eyes
