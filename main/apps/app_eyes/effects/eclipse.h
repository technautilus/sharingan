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
 * @brief The light goes out. The dark runs slowly from the pupil over the iris until only a thin ring of it is left at
 * the rim, stays for a breath, and the colour comes back from the rim. The eye does not move, and there is no light.
 */
inline constexpr play::Effect eclipse = {
    .name   = "eclipse",
    .fits   = {.white = 1},  // Rings that go on to the corners have no rim that could be left.
    .tracks = {{
        .keys = {
            {.to = {.of = {0.76f, 0.79f}}, .pace = 2.6f},
            {.at = {.times = 1.0f, .varies = {2.4f, 3.4f}}, .to = {.times = 0.0f}, .pace = 2.4f},
        },
        .outs     = {{play::Channel::Dark}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.005f,
        .after    = {.held = 1.6f, .over = 2.6f, .left = 3.4f, .left_gone = 3.4f},
    }},
};
// clang-format on

}  // namespace effects

using Eclipse = play::PlayedAs<effects::eclipse>;

}  // namespace eyes
