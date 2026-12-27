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
 * @brief The eye gathers its strength in stillness, and lets it go: for two to three seconds the pattern draws together,
 * slowly and evenly, and nothing else moves. Then the lids open wide, slowly, the iris comes nearer in one
 * wave while the pattern widens again, and all of it sinks back. Nothing jumps, trembles or shines.
 *
 * It is made for the Sage Mode of Naruto Uzumaki, who must not move while he gathers the energy of nature. It only
 * moves the ball and never turns the pattern: a picture of it draws the shapes once.
 *
 * All of its moments are in 1 / the pace of the eye, so the wave begins when the pattern lets go.
 */
inline constexpr play::Effect gather = {
    .name   = "gather",
    .tracks = {
        {
            // The gathering. One key would be fast at first and slow at the end: seven small ones make it even.
            .keys = {
                {.to = {.times = 0.16f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 1.1f, .per = play::Per::Pace}, .to = {.times = 0.32f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 2.2f, .per = play::Per::Pace}, .to = {.times = 0.48f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 3.3f, .per = play::Per::Pace}, .to = {.times = 0.64f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 4.4f, .per = play::Per::Pace}, .to = {.times = 0.80f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 5.5f, .per = play::Per::Pace}, .to = {.times = 0.96f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 6.6f, .per = play::Per::Pace}, .to = {.times = 1.12f}, .pace = 1.5f, .pace_per = play::Per::Pace},
                {.at = {.times = 7.6f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 1.2f, .pace_per = play::Per::Pace},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.17f, play::Character::StareTight}},
            .cut      = play::Cut::Rest,
            .cut_pace = 12.0f,
            .gone     = 0.01f,
            .after    = {.over = 4.0f, .left = 6.7f, .left_gone = 6.7f, .per = play::Per::Key},
        },
        {
            // It lets go.
            .keys = {
                {.at = {.times = 7.6f, .per = play::Per::Pace}, .to = {.of = {0.95f, 1.00f}}, .pace = 1.3f, .pace_per = play::Per::Pace},
                {.at = {.times = 11.2f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 0.8f, .pace_per = play::Per::Pace},
            },
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.13f, play::Character::StareNear}},
            .cut      = play::Cut::Rest,
            .cut_pace = 12.0f,
            .gone     = 0.01f,  // An eighth of a pixel at the rim of the iris.
            // In 1 / the pace at which it sinks: the lids go back with it.
            .after    = {.held = 0.6f, .over = 4.0f, .left = 6.7f, .left_gone = 6.7f, .per = play::Per::Key},
        },
        {
            // And only now the lids open, all the way and slowly, and sink back.
            .keys = {
                {.at = {.times = 7.6f, .per = play::Per::Pace}, .to = {.times = 1.0f}, .pace = 1.2f, .pace_per = play::Per::Pace},
                {.at = {.times = 11.6f, .per = play::Per::Pace}, .to = {.times = 0.0f}, .pace = 0.9f, .pace_per = play::Per::Pace},
            },
            .outs     = {{play::Channel::Upper, play::Mix::Add, -1.0f}, {play::Channel::Lower, play::Mix::Add, -1.0f}},
            .cut_pace = 8.0f,
            .gone     = 0.004f,
            .after    = {.over = 4.0f, .left = 7.8f, .left_gone = 7.8f, .per = play::Per::Key},
        },
    },
};
// clang-format on

}  // namespace effects

using Gather = play::PlayedAs<effects::gather>;

}  // namespace eyes
