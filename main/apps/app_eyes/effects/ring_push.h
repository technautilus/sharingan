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
 * @brief The power of the last eyes. They are rings from corner to corner, and their lids hardly move: a turn alone,
 * of the little that turns in them, would not be seen. The rings around the pupil draw together slowly, like a
 * breath that is taken. Then all of them are pushed out at once, as far as the corners, and come back.
 *
 * This is all of it: a description, which engine/play/played.h carries out. It adds to what the stare does to the ball
 * already: its pattern is drawn together more, and then the ball is nearer.
 */
inline constexpr play::Effect ring_push = {
    .name   = "ring_push",
    .fits   = {.least = Level::Rinnegan},
    .tracks = {
        {
            .keys = {
                // The rings around the pupil draw together by this part, slowly,
                {.to = {.times = 0.16f, .less = play::Character::StareTight}, .pace = 3.5f},
                // for so many seconds, a little more or less. They let go as fast as all rings are pushed out, and
                // after that they come back softly.
                {.at = {.times = 1.3f, .varies = {0.80f, 1.15f}},
                 .to = {.of = {0.0f, 0.0f}}, .pace = 40.0f, .held = 0.15f, .back = play::Character::SettlePace},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 1.0f}},
            .cut      = play::Cut::Rest,
            .cut_pace = play::Character::SettlePace,  // Cut short, they are back at once, softly.
            .gone     = 0.0005f,                      // Of the ball's size: less than this is not seen.
        },
        {
            .follows = true,
            .keys    = {
                // Then all rings are this part further out, as if the ball came nearer, or three quarters of it at
                // least: fast. They stay there for so many seconds, and come back.
                {.to = {.times = 0.12f, .of = {0.75f, 1.00f}, .less = play::Character::StareNear},
                 .pace = 40.0f, .held = 0.15f, .back = play::Character::SettlePace},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, 1.0f}},
            .cut      = play::Cut::Rest,
            .cut_pace = play::Character::SettlePace,
            .gone     = 0.0005f,
            // They come back in so many seconds, before the lids let go. This is the time of both tracks.
            .after    = {.held = 0.6f, .over = 0.6f, .left = 0.6f},
        },
    },
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using RingPush = play::PlayedAs<effects::ring_push>;

}  // namespace eyes
