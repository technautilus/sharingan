/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <string_view>

// A list of names as the lines of a pack have it, read as letters: "one, two".

namespace eyes {

// How many names a list has, as the compiler writes it out: "one, two" has two.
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

// Whether a list has all of these names.
constexpr bool all_in(std::string_view list, std::string_view names)
{
    for (int i = 0; i < names_in(names); ++i)
        if (place_in(list, name_in(names, i)) < 0) return false;
    return true;
}

}  // namespace eyes
