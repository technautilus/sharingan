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
 * @brief The eye looks you over. It jumps to a point above you, to one below on the other side, and back at you, and
 * stays on each for as long as on the others. Then the iris draws together: it has seen what there is to see. The lids
 * do nothing.
 *
 * It is small, and made for the list Gestures of a character: Ulquiorra, who analyses everything.
 */
inline constexpr play::Effect appraise = {
    .name   = "appraise",
    .tracks = {
        {
            // To one side and to the other: the dice say which comes first.
            .keys = {
                {.to = {.times = 0.45f, .other_way = 2}, .pace = 70.0f},
                {.at = {.times = 0.80f}, .to = {.times = -1.0f, .like = 0}, .pace = 70.0f},
                {.at = {.times = 1.60f}, .to = {.times = 0.0f}, .pace = 70.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut_pace = 40.0f,
            .gone     = 0.004f,
            .after    = {.over = 1.3f, .left = 1.7f},
        },
        {
            // Above, and below.
            .keys = {
                {.to = {.times = -0.70f}, .pace = 70.0f},
                {.at = {.times = 0.80f}, .to = {.times = 0.70f}, .pace = 70.0f},
                {.at = {.times = 1.60f}, .to = {.times = 0.0f}, .pace = 70.0f},
            },
            .outs     = {{play::Channel::LookY}},
            .cut_pace = 40.0f,
            .gone     = 0.004f,
            .after    = {.over = 1.3f, .left = 1.7f},
        },
        {
            // The verdict.
            .keys     = {{.at = {.times = 1.85f}, .to = {.times = 1.0f}, .pace = 9.0f, .held = 0.90f, .back = 4.0f}},
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.10f}},
            .cut_pace = 16.0f,
            .gone     = 0.02f,
            .after    = {.over = 0.3f, .left = 1.3f, .left_gone = 1.3f},
        },
    },
};
// clang-format on

}  // namespace effects

using Appraise = play::PlayedAs<effects::appraise>;

}  // namespace eyes
