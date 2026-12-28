/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that no pack of a watch has, for the tests of the inks that an effect lights up (Channel::Ink1 to Ink4 in
// engine/play/track.h). The pack tests/packs/inks has them, beside Glow.
#pragma once
#include "../main/apps/app_eyes/engine/play/played.h"

namespace eyes {
namespace effects {

// clang-format off
// The first ink lights up, stays so for a second, and goes out.
inline constexpr play::Effect kindle = {
    .name   = "kindle",
    .tracks = {{.keys = {{.to = {.times = 1.0f}, .pace = 5.0f, .held = 1.8f, .back = 4.0f}},
                .outs = {{play::Channel::Ink1}},
                .cut_pace = 16.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.6f, .left = 2.6f}}},
};
// The same with the third one, which not every eye has.
inline constexpr play::Effect third = {
    .name   = "third",
    .tracks = {{.keys = {{.to = {.times = 1.0f}, .pace = 5.0f, .held = 1.8f, .back = 4.0f}},
                .outs = {{play::Channel::Ink3}},
                .cut_pace = 16.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.6f, .left = 2.6f}}},
};
// And with a glow, which every eye can show.
inline constexpr play::Effect both = {
    .name   = "both",
    .tracks = {{.keys = {{.to = {.times = 1.0f}, .pace = 5.0f, .held = 1.8f, .back = 4.0f}},
                .outs = {{play::Channel::Ink4}, {play::Channel::Glow}},
                .cut_pace = 16.0f, .gone = 0.004f, .after = {.held = 0.3f, .over = 1.6f, .left = 2.6f}}},
};
// clang-format on

}  // namespace effects

using Kindle = play::PlayedAs<effects::kindle>;
using Third  = play::PlayedAs<effects::third>;
using Both   = play::PlayedAs<effects::both>;

}  // namespace eyes
