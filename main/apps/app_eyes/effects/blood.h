/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../engine/play/played.h"
#include <algorithm>
#include <array>
#include <string_view>

namespace eyes {
namespace effects {

// clang-format off
/**
 * @brief The power has cost the eye blood. It wells up along the lower lid and runs down in two streaks, as far as
 * the rim of the screen; there it hangs for a while, and then it runs off.
 *
 * This is how it goes: a description, which engine/play/moved.h carries out. Tears draws it.
 */
inline constexpr play::Effect blood = {
    .name      = "blood",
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

/**
 * @brief The class that plays the description, for the roster of the effects, which is a list of classes.
 *
 * Only the eyes bleed that have Amaterasu, the black flames that burn what the eye looks at: that is the power which
 * makes an eye bleed. A description cannot say yet which eyes it is for, so their names stand here.
 */
class Blood final : public play::PlayedAs<effects::blood> {
public:
    // The eyes that have Amaterasu, by their names: Itachi's, and the two of Sasuke.
    static constexpr std::array<std::string_view, 3> Eyes = {"宇智波鼬", "宇智波佐助", "佐助 · 永恒"};

    bool fits(const EyeDesign& eye) const override
    {
        return std::find(Eyes.begin(), Eyes.end(), std::string_view(eye.name)) != Eyes.end();
    }
};

}  // namespace eyes
