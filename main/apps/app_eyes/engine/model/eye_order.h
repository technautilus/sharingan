/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include <array>
#include <string_view>

namespace eyes {

// The eyes of a build, as its pack names them (EYES_ORDER in choice.h): by the files of tools/eyes/patterns/ in which
// they are drawn, in the order in which the right key goes through them. The names are read here as letters, when the
// code is compiled: the watch itself never looks for a name.
inline constexpr std::string_view Order = EYES_TEXT(EYES_ORDER);

inline constexpr int FileLetters = 31;  // Of the name of a file, as tools/eyes/bake_eyes.py allows them.
using FileName = std::array<char, FileLetters + 1>;

// How many names a list has, as the compiler writes it out: "itachi, sasuke" has two.
constexpr int names_in(std::string_view list)
{
    int count = list.empty() ? 0 : 1;
    for (const char letter : list) count += letter == ',';
    return count;
}

// The name at a place of such a list, from 0 on.
constexpr std::string_view name_in(std::string_view list, int place)
{
    for (; place > 0; --place) list.remove_prefix(list.find(',') + 1);
    list = list.substr(0, list.find(','));
    while (!list.empty() && list.front() == ' ') list.remove_prefix(1);
    while (!list.empty() && list.back() == ' ') list.remove_suffix(1);
    return list;
}

// The place of a name in such a list, or -1.
constexpr int place_in(std::string_view list, std::string_view name)
{
    for (int place = 0; place < names_in(list); ++place)
        if (name_in(list, place) == name) return place;
    return -1;
}

// The eye that the watch begins with, as a place in designs(): the first of the list, unless the pack names another
// one of them.
#ifdef EYES_FIRST
inline constexpr int FirstEye = place_in(Order, EYES_TEXT(EYES_FIRST));
static_assert(FirstEye >= 0, "EYES_FIRST names an eye that EYES_ORDER does not have");
#else
inline constexpr int FirstEye = 0;
#endif

}  // namespace eyes
