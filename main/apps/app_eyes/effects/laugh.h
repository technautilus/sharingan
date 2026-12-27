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
 * @brief The eye laughs at you, and then it is there. The lower lid comes up as cheeks push it and the upper one
 * sinks a little, and the iris and the lower lid shake in four to six jerks, which never come evenly. It breaks off in
 * the middle, and for a moment only the grin is left. Then the lids fly open, and the iris is before you and stays.
 *
 * The leap begins with the last key of the grin: so the lids fly open in the picture in which it comes, whenever the
 * dice say that this is. The jerks are over before the earliest of these moments.
 */
inline constexpr play::Effect laugh = {
    .name   = "laugh",
    .tracks = {{
        // The jerks: towards you, and back at once.
        .beats    = {4, 6},
        .every    = {.times = 0.15f, .varies = {0.75f, 1.40f}},
        .keys     = {{.to = {.of = {0.55f, 1.00f}}, .pace = 55.0f, .held = 0.05f, .back = 45.0f}},
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.080f}, {play::Channel::Tight, play::Mix::Add, -0.060f},
                     {play::Channel::Lower, play::Mix::Add, 0.25f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.10f, .over = 0.20f, .left = 0.25f, .left_gone = 0.25f},
    }, {
        // The grin.
        .keys     = {{.to = {.of = {0.80f, 1.00f}}, .pace = 22.0f},
                     {.at = {.times = 1.0f, .varies = {1.40f, 2.00f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 75.0f}},
        .outs     = {{play::Channel::Smile}, {play::Channel::Lower, play::Mix::Add, 0.15f},
                     {play::Channel::Upper, play::Mix::Add, 0.16f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 20.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.0f, .over = 0.10f, .left = 0.12f, .left_gone = 0.12f},
    }, {
        // It is there.
        .follows  = true,
        .keys     = {{.to = {.of = {0.85f, 1.00f}}, .pace = 60.0f, .held = 0.90f, .back = 3.2f}},
        .outs     = {{play::Channel::Near, play::Mix::Add, 0.180f}, {play::Channel::Tight, play::Mix::Add, -0.070f},
                     {play::Channel::Upper, play::Mix::Add, -1.0f}, {play::Channel::Lower, play::Mix::Add, -1.0f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 16.0f,
        .gone     = 0.02f,
        .after    = {.held = 0.90f, .over = 1.90f, .left = 2.30f, .left_gone = 2.30f},
    }},
};
// clang-format on

}  // namespace effects

using Laugh = play::PlayedAs<effects::laugh>;

}  // namespace eyes
