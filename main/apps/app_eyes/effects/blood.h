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
 * @brief The power has cost the eye blood. It wells up along the lower lid and runs down in two streaks, as far as
 * the rim of the screen; there it hangs for a while, and then it runs off. Only the eyes with the tag `bleeds` do so:
 * those whose power is of the kind that makes an eye bleed.
 *
 * This is how it goes: a description, which engine/play/moved.h carries out. Tears draws it.
 */
inline constexpr play::Effect blood = {
    .name      = "blood",
    .fits      = {.tags = tag_of("bleeds")},
    .closes_of = 4,
    .moves     = {
        .motion = play::Motion::Flow,
        .out    = 1.8f,          // Seconds until the last of it is at the rim.
        .held   = {0.9f, 2.0f},  // There it hangs for so long,
        .back   = 1.0f,          // and it has run off in so long: also when something cuts it short.
    },
};
// clang-format on

}  // namespace effects

// The roster of the effects is a list of classes: this is the one that plays the description.
using Blood = play::PlayedAs<effects::blood>;

}  // namespace eyes
