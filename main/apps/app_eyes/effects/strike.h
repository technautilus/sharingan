/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"

namespace eyes {

namespace effects {

// A snake strikes. The eye draws back and its pattern draws together, slowly, as a snake coils, and the lids close in
// on it. Then it is before you: in three pictures the lids are wide open, the iris is larger than it ever is, and its
// slit wide. It sinks back slowly.
//
// The coil is one track and the strike another. The coil must end in the picture in which the strike comes, and two
// tracks throw their own dice: so that moment is counted in paces of the eye, which both have in common, and varies
// with it. A strong eye takes its time.
inline constexpr play::Time TheStrike = {.times = 5.2f, .per = play::Per::Pace};

inline constexpr play::Effect strike = {
    .name = "strike",
    .tracks =
        {{
             .keys     = {{.to = {.of = {0.70f, 1.00f}}, .pace = 3.6f},
                          {.at = TheStrike, .to = {.of = {0.0f, 0.0f}}, .pace = 75.0f}},
             .outs     = {{play::Channel::Near, play::Mix::Add, -0.120f},
                          {play::Channel::Tight, play::Mix::Add, 0.100f},
                          {play::Channel::Upper, play::Mix::Add, 0.250f},
                          {play::Channel::Lower, play::Mix::Add, 0.300f}},
             .cut      = play::Cut::Rest,
             .cut_pace = 16.0f,
             .gone     = 0.02f,
             .after    = {.held = 0.0f, .over = 0.10f, .left = 0.12f, .left_gone = 0.12f},
         },
         {
             .keys     = {{.at = TheStrike, .to = {.of = {0.80f, 1.10f}}, .pace = 75.0f, .held = 0.20f, .back = 3.6f}},
             .outs     = {{play::Channel::Near, play::Mix::Add, 0.130f},
                          {play::Channel::Tight, play::Mix::Add, -0.150f},
                          {play::Channel::Upper, play::Mix::Add, -0.900f},
                          {play::Channel::Lower, play::Mix::Add, -0.900f}},
             .cut      = play::Cut::Rest,
             .cut_pace = 16.0f,
             .gone     = 0.02f,
             .after    = {.held = 0.70f, .over = 1.4f, .left = 1.7f, .left_gone = 1.7f},
         }},
};

}  // namespace effects

using Strike = play::PlayedAs<effects::strike>;

}  // namespace eyes
