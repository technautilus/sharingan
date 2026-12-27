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
 * @brief A pulse that grows, with light: three slow swells, each larger and brighter than the one before, and after each
 * the eye falls back a good way. The last one goes out slowly. chakra_surge.h climbs in steps and never falls back.
 *
 * One track drives the ball and the light, so they are always together. It never turns the pattern. The light costs what
 * that of the glow costs.
 */
inline constexpr play::Effect tide = {
    .name   = "tide",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.30f, 0.38f}}, .pace = 9.0f, .held = 0.35f, .back = 4.0f},
            {.at = {.times = 1.15f, .varies = {0.96f, 1.06f}},
             .to = {.of = {0.58f, 0.68f}}, .pace = 9.0f, .held = 0.38f, .back = 4.0f},
            {.at = {.times = 2.40f, .varies = {0.96f, 1.06f}},
             .to = {.of = {0.94f, 1.00f}}, .pace = 9.0f, .held = 0.55f, .back = 2.4f},
        },
        .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f},
                     {play::Channel::Near, play::Mix::Add, 0.070f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.90f, .over = 1.80f, .left = 2.60f, .left_gone = 2.60f},
    }},
};
// clang-format on

}  // namespace effects

using Tide = play::PlayedAs<effects::tide>;

}  // namespace eyes
