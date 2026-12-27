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
 * @brief The rings of an iris draw together slowly around the pupil, like a breath that is taken. Then they are driven
 * out in three pushes, one close behind the other and each weaker than the last, as rings on water, and settle.
 *
 * It is for an eye with a white, and every eye can do it. All of it lies inside the iris: the rim and the white stand
 * still. ring_push.h is its counterpart for an eye that is rings from corner to corner: that one brings the whole ball
 * nearer, and in an eye with a white the iris would grow over it.
 *
 * All rings move together, those near the pupil most and the rim not at all, and shapes go with them.
 *
 * This is all of it: a description, which engine/play/played.h carries out.
 */
inline constexpr play::Effect ring_wave = {
    .name   = "ring_wave",
    .tracks = {
        {
            .keys = {
                // The rings draw together by this part, slowly. The stare has begun with it.
                {.to = {.times = 0.16f, .less = play::Character::StareTight}, .pace = 3.5f},
                // After so many seconds, a little more or less, they let go, as fast as they are driven out.
                {.at = {.times = 1.3f, .varies = {0.80f, 1.15f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 40.0f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 1.0f}},
            .cut      = play::Cut::Rest,
            .cut_pace = play::Character::SettlePace,  // Cut short, they are back at once, softly.
            .gone     = 0.0005f,                      // Of the iris: less than this is not seen.
        },
        {
            .follows = true,
            .keys    = {
                // Below zero they are driven out beyond their places by this part, or nine tenths of it at least, for
                // so many seconds, and then they come back more slowly. The stare still draws them together: it is
                // taken off, so they really come so far. The drawing is right to 0.2.
                {.to = {.times = -0.17f, .of = {0.90f, 1.00f}, .less = play::Character::StareTight},
                 .pace = 40.0f, .held = 0.09f, .back = 13.0f},
                // The second push and the third have this part of the first.
                {.at = {.times = 0.27f, .varies = {0.90f, 1.10f}},
                 .to = {.times = 0.52f, .like = 0, .less = play::Character::StareTight},
                 .pace = 40.0f, .held = 0.09f, .back = 13.0f},
                {.at = {.times = 0.54f, .varies = {0.95f, 1.05f}},
                 .to = {.times = 0.28f, .like = 0, .less = play::Character::StareTight},
                 .pace = 40.0f, .held = 0.09f, .back = 9.0f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 1.0f}},
            .cut      = play::Cut::Rest,
            .cut_pace = play::Character::SettlePace,
            .gone     = 0.0005f,
            // So many seconds after the last push has let go, the lids do so, too. This is the time of both tracks.
            .after    = {.held = 0.30f, .over = 0.90f, .left = 0.90f},
        },
    },
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using RingWave = play::PlayedAs<effects::ring_wave>;

}  // namespace eyes
