/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that no pack of a watch has, for the tests of the pupil that moves (Channel::Pupil in engine/play/track.h). The
// pack tests/packs/pupils has them, beside Glow.
#pragma once
#include "../main/apps/app_eyes/engine/play/played.h"

namespace eyes {
namespace effects {

// clang-format off
// The pupil draws together to a hair, stays so, and lets go.
inline constexpr play::Effect narrow = {
    .name   = "narrow",
    .tracks = {{.keys = {{.to = {.times = -0.8f}, .pace = 9.0f, .held = 1.2f, .back = 5.0f}},
                .outs = {{play::Channel::Pupil}},
                .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}}},
};
// The pupil opens to a circle, and draws together again.
inline constexpr play::Effect open = {
    .name   = "open",
    .tracks = {{.keys = {{.to = {.times = 1.0f}, .pace = 5.0f, .held = 1.6f, .back = 4.0f}},
                .outs = {{play::Channel::Pupil}},
                .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}}},
};
// clang-format on

}  // namespace effects

using Narrow = play::PlayedAs<effects::narrow>;
using Open   = play::PlayedAs<effects::open>;

}  // namespace eyes
