/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A character that says only what it changes: an eye that rests on you and hardly moves. All else is as in the character
// of the pack that names it, for one eye or for all: how it blinks, what its power costs it, how it fights. It is the
// example of a character for single eyes: packs/example/pack.h gives it to one of three.
#include "../engine/kinds/character.h"

namespace eyes::feel {

inline constexpr int GlanceOf   = 8;       // Of a hundred times it glances aside only so often,
inline constexpr int AwayOf     = 0;       // and it never loses interest.
inline constexpr float HoldFrom = 4.0f;    // It rests on you for so many seconds before it blinks.
inline constexpr float HoldTo   = 9.0f;
inline constexpr float TinyJump = 0.012f;  // The tiny jumps of its look are a third of those of others.

// clang-format off
inline constexpr Event Events[] = {
    {On::Tap, Does::Power, {{"Glow"}}},  // Of all that its pack has, its power shows this and nothing else.
};
// clang-format on

}  // namespace eyes::feel
