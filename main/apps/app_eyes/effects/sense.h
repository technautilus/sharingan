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
 * @brief The eye has noticed what nobody else sees: its look is up and aside at once, stays there for about a second while
 * the upper lid sinks a little, and is back on you. Only then the lids open wider than at rest, and the iris swells and
 * lights up once, calmly.
 *
 * It is the signature of Naruto Uzumaki in Six Paths Sage Mode, who can sense the shadows of an invisible world.
 *
 * All of its moments are in 1 / the pace of the eye, so the look, the lids and the light keep together. The dice say to
 * which side it looks; it is always above the level.
 */
inline constexpr play::Effect sense = {
    .name   = "sense",
    .tracks = {
        {
            .keys = {
                {.to = {.times = 0.92f, .other_way = 2}, .pace = 110.0f},
                {.at = {.times = 3.2f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 110.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut_pace = 60.0f,
            .gone     = 0.002f,
            .after    = {.over = 0.08f, .left = 0.10f},
        },
        {
            .keys = {
                {.to = {.of = {0.30f, 0.45f}}, .pace = 110.0f},
                {.at = {.times = 3.2f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 110.0f},
            },
            .outs     = {{play::Channel::LookY, play::Mix::Add, -1.0f}},
            .cut_pace = 60.0f,
            .gone     = 0.002f,
            .after    = {.over = 0.08f, .left = 0.10f},
        },
        {
            // The lids: a little narrower while it looks there, and then a little wider than at rest.
            .keys = {
                {.at = {.times = 0.3f, .per = play::Per::Pace}, .to = {.times = 0.20f}, .pace = 14.0f},
                {.at = {.times = 3.3f, .per = play::Per::Pace}, .to = {.times = -0.60f}, .pace = 22.0f},
                {.at = {.times = 8.6f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 4.0f},
            },
            .outs     = {{play::Channel::Upper}, {play::Channel::Lower, play::Mix::Add, 0.5f}},
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.2f, .over = 1.0f, .left = 1.9f},
        },
        {
            // One even swell.
            .keys = {
                {.at = {.times = 4.2f, .per = play::Per::Pace}, .to = {.of = {0.80f, 1.00f}}, .pace = 5.0f},
                {.at = {.times = 8.0f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 3.6f},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.07f, play::Character::StareNear},
                         {play::Channel::Glow, play::Mix::Most, 0.75f}},
            .cut_pace = 16.0f,
            .gone     = 0.01f,
            .after    = {.held = 0.3f, .over = 1.2f, .left = 1.85f, .left_gone = 1.85f},
        },
    },
};
// clang-format on

}  // namespace effects

using Sense = play::PlayedAs<effects::sense>;

}  // namespace eyes
