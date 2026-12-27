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
 * Worried, a decision, one blow. The lids are wide and slant in worry, and the look goes aside, as if to somebody. It
 * comes back, both lids close to a firm line that slants in anger, and the pattern draws together and stands, as a fist
 * that closes. Then the iris thumps once, hard and short, and is back at once.
 *
 * A heartbeat has two thumps to a beat, and beats again. A strike draws back first and stays before you. This one does
 * neither. All times count from the beginning: the decision is one moment for the lids and for the fist. How far the
 * lids worry and get angry is said by the character: WorryMost and AngerMost.
 */
inline constexpr play::Effect single_blow = {
    .name   = "single_blow",
    .tracks = {
        {
            // Somebody is there, at one side or the other, and a little below.
            .keys = {
                {.to = {.of = {0.62f, 0.80f}, .other_way = 2}, .pace = 26.0f},
                {.at = {.times = 0.78f, .varies = {0.90f, 1.08f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 34.0f},
            },
            .outs     = {{play::Channel::LookX}},
            .cut      = play::Cut::Rest,
            .cut_pace = 20.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.0f, .over = 0.25f, .left = 0.30f, .left_gone = 0.30f},
        },
        {
            // The lids: as wide and as worried as they go while she looks there, and then firm until the blow is over.
            .keys = {
                {.to = {.of = {-1.0f, -1.0f}}, .pace = 24.0f},
                {.at = {.times = 0.98f}, .to = {.of = {0.30f, 0.36f}}, .pace = 22.0f},
                {.at = {.times = 2.25f}, .to = {.of = {0.0f, 0.0f}}, .pace = 6.0f},
            },
            .outs     = {{play::Channel::Upper, play::Mix::Add, 0.80f}, {play::Channel::Lower}, {play::Channel::Slant}},
            .cut      = play::Cut::Rest,
            .cut_pace = 16.0f,
            .gone     = 0.004f,
            .after    = {.held = 0.0f, .over = 0.70f, .left = 1.10f, .left_gone = 1.10f},
        },
        {
            // The fist, and the anger with it. With the stare the pattern is drawn together by 0.17 at most.
            .keys = {
                {.at = {.times = 1.05f}, .to = {.of = {0.85f, 1.00f}}, .pace = 13.0f},
                {.at = {.times = 1.68f, .varies = {0.95f, 1.07f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 75.0f},
            },
            .outs     = {{play::Channel::Tight, play::Mix::Add, 0.17f, play::Character::StareTight},
                         {play::Channel::Slant, play::Mix::Add, 0.64f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 16.0f,
            .gone     = 0.02f,
            .after    = {.held = 0.0f, .over = 0.10f, .left = 0.12f, .left_gone = 0.12f},
        },
        {
            // The blow, in the picture in which the fist lets go.
            .follows  = true,
            .keys     = {{.to = {.of = {0.92f, 1.00f}}, .pace = 75.0f, .held = 0.10f, .back = 11.0f}},
            .outs     = {{play::Channel::Near, play::Mix::Add, 0.17f}, {play::Channel::Tight, play::Mix::Add, -0.19f}},
            .cut      = play::Cut::Rest,
            .cut_pace = 16.0f,
            .gone     = 0.02f,
            // The lids stay firm for a moment after it.
            .after    = {.held = 0.35f, .over = 0.55f, .left = 0.55f, .left_gone = 0.55f},
        },
    },
};
// clang-format on

}  // namespace effects

using SingleBlow = play::PlayedAs<effects::single_blow>;

}  // namespace eyes
