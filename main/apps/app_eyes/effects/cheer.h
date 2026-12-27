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
 * @brief The eye is glad to see you: a fast blink, a laugh with shut lids, and a grin that stays for a moment.
 *
 * It is a gesture, made for Naruto Uzumaki, who wants to be noticed. It moves only the lids. How far the shut lids bend up
 * is said by LaughMost of the character, and how far the grin goes by SmileMost.
 */
inline constexpr play::Effect cheer = {
    .name   = "cheer",
    .tracks = {
        {
            // A fast blink, and then the lids are shut for as long as he laughs.
            .keys = {
                {.to = {.times = 1.0f}, .pace = 90.0f, .held = 0.09f, .back = 45.0f},
                {.at = {.times = 0.30f}, .to = {.times = 1.0f}, .pace = 60.0f, .held = 0.55f, .back = 26.0f},
            },
            .outs     = {{play::Channel::Upper}},
            .cut_pace = 30.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.20f, .left = 0.40f},
        },
        {
            // The grin. It is there before the lids are shut again, so they shut as a bow.
            .keys = {
                {.at = {.times = 0.20f}, .to = {.times = 1.0f}, .pace = 40.0f},
                {.at = {.times = 1.90f}, .to = {.times = 0.0f}, .pace = 9.0f},
            },
            .outs     = {{play::Channel::Smile}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.30f, .left = 1.0f},
        },
    },
};
// clang-format on

}  // namespace effects

using Cheer = play::PlayedAs<effects::cheer>;

}  // namespace eyes
