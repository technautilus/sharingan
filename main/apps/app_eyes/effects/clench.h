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
 * brief The eye clenches: its iris shrinks, slower and slower, until it stands small in the white, its pattern drawn
 * close around a narrow pupil, and trembles under the strain, harder and harder. Then it gives way: the iris springs
 * open, larger than it was, and quivers until it is as it was.
 *
 * All of its moments are in 1 / the pace of the eye: so the tremble ends when the iris springs open, however long that
 * takes this time, and a strong eye holds out longer.
 *
 * Nothing here is fast along the circle: the tremble goes no further in a picture than the drawing shows without a
 * blur. So a picture of it draws the shapes once, and not twice as in a turn or an afterimage.
 */
inline constexpr play::Effect clench = {
    .name   = "clench",
    .fits   = {.shapes = true, .greatest = Level::Eternal},  // The rings of the last eyes leave no white to be small in.
    .tracks = {
        {
            // How hard it clenches. Below zero it is wider open than it was.
            .keys = {
                {.to = {.of = {0.80f, 1.00f}}, .pace = 0.7f, .pace_per = play::Per::Pace},
                // It gives way, and quivers: each time to the other side, and less far.
                {.at = {.times = 7.0f, .per = play::Per::Pace},
                 .to = {.times = -0.75f, .like = 0}, .pace = 6.0f, .pace_per = play::Per::Pace},
                {.at = {.times = 7.5f, .per = play::Per::Pace},
                 .to = {.times = 0.35f, .like = 0}, .pace = 6.0f, .pace_per = play::Per::Pace},
                {.at = {.times = 8.0f, .per = play::Per::Pace},
                 .to = {.times = -0.15f, .like = 0}, .pace = 6.0f, .pace_per = play::Per::Pace},
                {.at = {.times = 8.5f, .per = play::Per::Pace},
                 .to = {.times = 0.0f}, .pace = 4.0f, .pace_per = play::Per::Pace},
            },
            // The iris gets a quarter smaller at most, and its pattern is drawn together. The stare has brought the
            // ball nearer and drawn its pattern together already: less that. The drawing is right to a fifth of a
            // pixel up to 0.2 of `Tight`, with the stare, and not beyond.
            .outs     = {{play::Channel::Near, play::Mix::Add, -0.25f, play::Character::StareNear},
                         {play::Channel::Tight, play::Mix::Add, 0.165f, play::Character::StareTight}},
            .cut      = play::Cut::Rest,
            .cut_pace = 20.0f,   // Cut short, it lets go at this pace, without a spring.
            .gone     = 0.005f,  // A fifth of a pixel at the rim of the iris.
            // The lids let go when it has quivered. In 1 / the pace of the last key: it is as it was.
            .after    = {.over = 5.4f, .left = 5.4f, .left_gone = 5.4f, .per = play::Per::Key},
        },
        {
            // The tremble: a jerk to one side or the other, as the dice say, and back at once. Each goes further than
            // the one before, and comes sooner after it.
            .keys = {
                {.at = {.times = 3.40f, .per = play::Per::Pace}, .to = {.times = 0.20f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 3.95f, .per = play::Per::Pace}, .to = {.times = 0.30f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 4.45f, .per = play::Per::Pace}, .to = {.times = 0.40f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 4.93f, .per = play::Per::Pace}, .to = {.times = 0.52f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 5.39f, .per = play::Per::Pace}, .to = {.times = 0.64f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 5.83f, .per = play::Per::Pace}, .to = {.times = 0.76f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 6.25f, .per = play::Per::Pace}, .to = {.times = 0.88f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
                {.at = {.times = 6.65f, .per = play::Per::Pace}, .to = {.times = 1.00f, .other_way = 2}, .pace = 70.0f, .held = 0.035f, .back = 60.0f},
            },
            .outs     = {{play::Channel::Turn, play::Mix::Step, 0.034f}},  // So many radians, at last.
            .cut      = play::Cut::Rest,
            .cut_pace = 20.0f,
            .gone     = 0.02f,
            .after    = {.over = 0.10f, .left = 0.10f},
        },
    },
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Clench = play::PlayedAs<effects::clench>;

}  // namespace eyes
