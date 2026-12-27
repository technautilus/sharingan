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
 * @brief The Cero of a Hollow. Light gathers in the eye, slowly, while the iris is drawn in; how long, nobody knows.
 * Then it is let go: the iris is thrown forward and all of its light with it, and both sink back.
 *
 * The two are two tracks, and each throws its own dice. So the light that gathers waits until the shot has come for
 * certain. It hides behind that one, which is brighter.
 */
inline constexpr play::Effect cero = {
    .name   = "cero",
    .tracks = {{
        // The shot. Below zero the iris is drawn in, and above it is thrown forward and glows.
        .keys = {
            {.to = {.of = {-0.80f, -0.55f}}, .pace = 2.6f},
            {.at = {.times = 1.0f, .varies = {1.1f, 2.3f}},
             .to = {.of = {0.90f, 1.00f}}, .pace = 50.0f, .held = 0.20f, .back = 4.2f},
        },
        .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f},
                     {play::Channel::Near, play::Mix::Add, 0.075f},
                     {play::Channel::Tight, play::Mix::Add, -0.11f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.01f,
        .after    = {.held = 0.45f, .over = 1.00f, .left = 1.60f, .left_gone = 1.60f, .per = play::Per::Second},
    }, {
        // The light that gathers.
        .keys = {
            {.to = {.of = {0.40f, 0.55f}}, .pace = 1.7f},
            {.at = {.times = 2.4f}, .to = {.of = {0.0f, 0.0f}}, .pace = 5.0f},
        },
        .outs     = {{play::Channel::Glow, play::Mix::Most, 1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.35f, .over = 0.80f, .left = 1.20f, .left_gone = 1.20f, .per = play::Per::Second},
    }},
};
// clang-format on

}  // namespace effects

using Cero = play::PlayedAs<effects::cero>;

}  // namespace eyes
