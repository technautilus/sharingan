/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Shows one effect much more often than the other two.
#include "../../../main/apps/app_eyes/engine/kinds/character.h"

namespace eyes::feel {

inline constexpr Listed Effects[] = {{"Afterimage"}, {"Turn", 6}, {"Glow"}};
// Three of these do not hold: tests/eye_sheet.cpp is to find them.
inline constexpr std::string_view Never[] = {"light", "looks away", "Glow", "blinks"};

}  // namespace eyes::feel
