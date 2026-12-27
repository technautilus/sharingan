// SPDX-License-Identifier: MIT
#pragma once
#include "../engine/play/played.h"

namespace eyes {
namespace effects {

// The first glint fades almost to darkness before the stronger one. The same spring drives the light and
// the small outward movement of the pattern, so the two settle together even if the finger interrupts them.
// clang-format off
inline constexpr play::Effect twinkle = {
    .name   = "twinkle",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.42f, 0.56f}}, .pace = 36.0f},
            {.at = {.times = 0.16f}, .to = {.times = 0.0f}, .pace = 18.0f},
            {.at = {.times = 0.40f}, .to = {.of = {0.90f, 1.00f}}, .pace = 30.0f},
            {.at = {.times = 0.68f}, .to = {.times = 0.0f}, .pace = 7.0f},
        },
        .outs = {{play::Channel::Glow, play::Mix::Most, 1.0f},
                 {play::Channel::Near, play::Mix::Add, 0.055f},
                 {play::Channel::Tight, play::Mix::Add, -0.14f}},
        .cut      = play::Cut::Rest,
        .cut_pace = 22.0f,
        .gone     = 0.005f,
        .after    = {.held = 0.26f, .over = 0.78f, .left = 1.08f, .left_gone = 1.08f},
    }},
};
// clang-format on

}  // namespace effects

using Twinkle = play::PlayedAs<effects::twinkle>;

}  // namespace eyes
