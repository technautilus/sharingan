/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An effect that no pack has, for the tests of the faces of the lids (Channel::Smile and Channel::Slant in
// engine/play/track.h). The build of eyes_faces has it beside Glow, which has none.
#pragma once
#include "../main/apps/app_eyes/engine/play/played.h"

namespace eyes {
namespace effects {

// clang-format off
// It smiles, laughs with shut lids and smiles again, and then it worries, and gets angry.
inline constexpr play::Effect moods = {
    .name   = "moods",
    .tracks = {
        {.keys = {{.to = {.times = 1.0f}, .pace = 8.0f, .held = 2.2f, .back = 8.0f}},
         .outs = {{play::Channel::Smile}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 2.6f, .over = 4.6f, .left = 5.2f}},
        {.keys = {{.at = {.times = 1.0f}, .to = {.times = 1.0f}, .pace = 20.0f, .held = 0.6f, .back = 14.0f}},
         .outs = {{play::Channel::Upper}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 1.6f, .over = 3.6f, .left = 4.2f}},
        {.keys = {{.at = {.times = 3.2f}, .to = {.times = -1.0f}, .pace = 8.0f},
                  {.at = {.times = 4.4f}, .to = {.times = 1.0f}, .pace = 10.0f, .held = 0.9f, .back = 8.0f}},
         .outs = {{play::Channel::Slant}},
         .cut_pace = 20.0f, .gone = 0.004f, .after = {.held = 1.0f, .over = 1.8f, .left = 2.4f}}},
};
// clang-format on

}  // namespace effects

using Moods = play::PlayedAs<effects::moods>;

}  // namespace eyes
