/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A character for the tests, which no part of the app has: curious, whose pattern turns here whatever its own file
// says. It is that of the pack of tests/packs/three_characters. There every eye has to turn: a change to or from one
// that does not has no turn, is over sooner, and all that the next eye does comes sooner. Then no eye of the pack would
// live as in a pack whose only character is its own.
#define Turns TurnsOfCurious
#include "../main/apps/app_eyes/characters/curious.h"
#undef Turns

namespace eyes::feel {

inline constexpr bool Turns = true;

}  // namespace eyes::feel
