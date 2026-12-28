/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include "names.h"
#include <array>
#include <string_view>

namespace eyes {

// The eyes of a build, as its pack names them (EYES_ORDER in choice.h): by the files of tools/eyes/patterns/ in which
// they are drawn, in the order in which the right key goes through them. The names are read here as letters, when the
// code is compiled: the watch itself never looks for a name.
inline constexpr std::string_view Order = EYES_TEXT(EYES_ORDER);

inline constexpr int FileLetters = 31;  // Of the name of a file, as tools/eyes/bake_eyes.py allows them.
using FileName = std::array<char, FileLetters + 1>;

// The eye that the watch begins with, as a place in designs(): the first of the list, unless the pack names another
// one of them.
#ifdef EYES_FIRST
inline constexpr int FirstEye = place_in(Order, EYES_TEXT(EYES_FIRST));
static_assert(FirstEye >= 0, "EYES_FIRST names an eye that EYES_ORDER does not have");
#else
inline constexpr int FirstEye = 0;
#endif

#ifdef EYES_MEASURED  // For the measuring firmware: pack_says.h.
static_assert(all_in(Order, EYES_TEXT(EYES_MEASURED)), "EYES_MEASURED names an eye that EYES_ORDER does not have");
#endif

}  // namespace eyes
