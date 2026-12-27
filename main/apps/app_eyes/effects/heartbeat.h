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
 * @brief The eye beats like a heart that is heard in the silence: two thumps close together, the second one weaker,
 * then a pause, and again. With each thump the whole iris swells towards you, its pattern is driven outwards and its
 * pupil widens; it is there at once, and sinks back more slowly.
 *
 * Every eye can beat, also one that is only rings. The stronger the eye, the more slowly its heart goes.
 *
 * This is all of it: a description, which engine/play/played.h carries out. It only moves the ball, a little nearer
 * than the stare brings it, and never turns the pattern: a picture of it draws the shapes once, as a look that moves
 * does.
 */
inline constexpr play::Effect heartbeat = {
    .name   = "heartbeat",
    .tracks = {{
        .beats = {2, 3},  // It beats twice, or three times.
        // From one beat to the next, a little more or less each time.
        .every = {.times = 4.4f, .varies = {0.88f, 1.12f}, .per = play::Per::Pace},
        .keys  = {
            // The first thump of a beat has this part of a full one at least. The iris swells for so many seconds,
            // which are four pictures, and then it sinks back more slowly.
            {.to = {.of = {0.80f, 1.00f}}, .pace = 60.0f, .held = 0.065f, .back = 16.0f},
            // The second one is close behind it, and has this part of the first.
            {.at = {.times = 1.40f, .varies = {0.88f, 1.12f}, .per = play::Per::Pace},
             .to = {.times = 0.55f, .like = 0}, .pace = 60.0f, .held = 0.065f, .back = 16.0f},
        },
        // With a full thump the iris is this part larger, and its pattern is driven out from the pupil by this part.
        .outs  = {{play::Channel::Near, play::Mix::Add, 0.080f}, {play::Channel::Tight, play::Mix::Add, -0.17f}},
        .cut   = play::Cut::Finish,  // No other thump. The last one sinks back as it does by itself.
        .gone  = 0.005f,             // Of a full thump: less than this is less than a tenth of a pixel.
        // The lids let go so many seconds after the last thump, and here nothing of it can be seen any more.
        .after = {.held = 0.20f, .over = 0.41f, .left = 0.41f},
    }},
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Heartbeat = play::PlayedAs<effects::heartbeat>;

}  // namespace eyes
