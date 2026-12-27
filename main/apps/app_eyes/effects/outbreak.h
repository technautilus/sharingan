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
 * @brief Rage that is held back until it breaks out, and is stopped: the iris shrinks and trembles in its size, harder and
 * harder. Then it breaks open at once, near, with the lids torn wide. And at its height everything stops: for more than
 * six tenths of a second nothing moves at all. Then it lets go.
 *
 * It is the signature of Naruto Uzumaki when the Nine-Tails breaks out in him: in two fights he halts the blow himself.
 * How angry the lids get is said by the character: AngerMost.
 *
 * All of its moments are in 1 / the pace of the eye. At a pace of 3 the tremble comes seven times in a second, and the
 * eye stands still for 0.7 s.
 */
inline constexpr play::Effect outbreak = {
    .name   = "outbreak",
    .tracks = {
        {
            // How large the iris is. Below zero it is larger than it was.
            .keys = {
                {.to = {.of = {0.90f, 1.00f}}, .pace = 1.0f, .pace_per = play::Per::Pace},
                {.at = {.times = 6.2f, .per = play::Per::Pace}, .to = {.times = -0.72f}, .pace = 60.0f},
                // The outbreak is there after a tenth of a second, and stands.
                {.at = {.times = 8.8f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 1.4f, .pace_per = play::Per::Pace},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, -0.22f, play::Character::StareNear},
                         {play::Channel::Tight, play::Mix::Add, 0.15f, play::Character::StareTight}},
            .cut_pace = 20.0f,
            .gone     = 0.005f,
            .after    = {.held = 0.4f, .over = 5.4f, .left = 7.4f, .left_gone = 7.4f, .per = play::Per::Key},
        },
        {
            // The tremble: again and again it is nearly out, and is pulled back.
            .keys = {
                {.at = {.times = 2.60f, .per = play::Per::Pace}, .to = {.times = 0.30f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 3.02f, .per = play::Per::Pace}, .to = {.times = 0.40f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 3.44f, .per = play::Per::Pace}, .to = {.times = 0.50f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 3.86f, .per = play::Per::Pace}, .to = {.times = 0.60f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 4.28f, .per = play::Per::Pace}, .to = {.times = 0.70f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 4.70f, .per = play::Per::Pace}, .to = {.times = 0.80f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 5.12f, .per = play::Per::Pace}, .to = {.times = 0.90f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
                {.at = {.times = 5.54f, .per = play::Per::Pace}, .to = {.times = 1.00f}, .pace = 70.0f, .held = 0.035f, .back = 50.0f},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.055f}},
            .cut_pace = 20.0f,
            .gone     = 0.01f,
            .after    = {.over = 0.15f, .left = 0.18f},
        },
        {
            // The lids are torn open in a twentieth of a second, and go back when it lets go.
            .keys = {
                {.at = {.times = 6.2f, .per = play::Per::Pace}, .to = {.times = 1.0f}, .pace = 95.0f},
                {.at = {.times = 8.8f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 9.0f},
            },
            .outs     = {{play::Channel::Upper, play::Mix::Add, -1.0f}, {play::Channel::Lower, play::Mix::Add, -1.0f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.5f, .left = 0.9f},
        },
        {
            // The anger: the upper lid slants more and more while the iris shrinks. At the outbreak a part of it stays, through the
            // stop: all of it would hide that the lid is torn open.
            .keys = {
                {.to = {.times = 1.0f}, .pace = 1.1f, .pace_per = play::Per::Pace},
                {.at = {.times = 6.2f, .per = play::Per::Pace}, .to = {.times = 0.6f}, .pace = 95.0f},
                {.at = {.times = 8.8f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 5.0f},
            },
            .outs     = {{play::Channel::Slant}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.over = 0.9f, .left = 1.4f},
        },
    },
};
// clang-format on

}  // namespace effects

using Outbreak = play::PlayedAs<effects::outbreak>;

}  // namespace eyes
