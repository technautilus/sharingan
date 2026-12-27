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
 * It pleases him. The upper lid sinks a little and the lower one comes up in a small smile, both slowly. They stay so
 * for three or four seconds, and let go as slowly. The look rests on you all the time, and nothing shines.
 *
 * It is small, and made for the list Gestures of a character: Orochimaru, who smiles with narrowed eyes. How far the
 * lower lid comes up is said by the character: SmileMost. An eye without a smile only lowers its lid.
 */
inline constexpr play::Effect relish = {
    .name   = "relish",
    .tracks = {{
        .keys = {
            {.to = {.of = {0.85f, 1.00f}}, .pace = 3.2f},
            {.at = {.times = 3.8f, .varies = {0.80f, 1.20f}}, .to = {.of = {0.0f, 0.0f}}, .pace = 3.2f},
        },
        .outs     = {{play::Channel::Smile}, {play::Channel::Upper, play::Mix::Add, 0.26f}},
        .cut_pace = 12.0f,
        .gone     = 0.015f,
        .after    = {.held = 0.30f, .over = 1.2f, .left = 2.2f, .left_gone = 2.2f},
    }},
};
// clang-format on

}  // namespace effects

using Relish = play::PlayedAs<effects::relish>;

}  // namespace eyes
