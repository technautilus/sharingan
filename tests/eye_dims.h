/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that no pack has, for the tests of what takes light from the iris (Channel::Dim and Channel::Dark in
// engine/play/track.h). The build of eyes_dims has them as its only effects, beside Glow.
#pragma once
#include "../main/apps/app_eyes/engine/play/played.h"

namespace eyes {
namespace effects {

// clang-format off
// All of the iris gives half of its light, and gets it back.
inline constexpr play::Effect dusk = {
    .name   = "dusk",
    .tracks = {{.keys = {{.to = {.times = 0.5f}, .pace = 6.0f, .held = 1.5f, .back = 5.0f}},
                .outs = {{play::Channel::Dim}},
                .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}}},
};
// The dark runs from the pupil up to the rim, and back.
inline constexpr play::Effect nightfall = {
    .name   = "nightfall",
    .tracks = {{.keys = {{.to = {.times = 1.0f}, .pace = 5.0f, .held = 1.8f, .back = 5.0f}},
                .outs = {{play::Channel::Dark}},
                .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.2f, .left = 1.8f}}},
};
// clang-format on

}  // namespace effects

using Dusk      = play::PlayedAs<effects::dusk>;
using Nightfall = play::PlayedAs<effects::nightfall>;

}  // namespace eyes
