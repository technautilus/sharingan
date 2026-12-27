/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "engine/model/eye_order.h"
#include "engine/model/words.h"
#include "engine/pack/table.h"
#include <cstdio>

// The file of the pack of a build, packs/<name>/pack.bin: how a front end takes its eyes. The watch does it when the app
// is opened, and the programs on the computer when they first ask for an eye (tools/eyes_pack/here.cpp).
//
// The style, the character, the effects and the changes of a pack are still compiled, and know its eyes by their places
// and its words by their numbers. So the file must be that of the pack of the build.

namespace eyes {

// The bytes of that file, at a multiple of 4. The build makes them a part of the program: choice.cmake.
std::span<const uint8_t> pack_bytes();

namespace pack {

// Whether a list of the file, "tomoe mangekyo", has the words of one of the build, "tomoe, mangekyo".
constexpr bool same_words(std::string_view file, std::string_view build)
{
    if (count_of(file) != names_in(build)) return false;
    for (int i = 0; !file.empty(); ++i)
        if (next_word(file) != name_in(build, i)) return false;
    return true;
}

// Puts the eyes of a file into a table: see Table::fill(). If it cannot, the table is as it was, and `why` says why.
template <typename Room>
bool take(std::span<const uint8_t> bytes, const Room& room, Table& table, char* why, std::size_t size)
{
    Table made;
    if (const Fault fault = made.fill(bytes, room)) {
        tell(fault, why, size);
        return false;
    }
    if (!same_words(made.words().kinds, KindWords) || !same_words(made.words().tags, TagWords) ||
        int(made.eyes().size()) != names_in(Order)) {
        std::snprintf(why, size, "it is the file of another pack, or of this one as it was before");
        return false;
    }
    table = made;
    return true;
}

}  // namespace pack

}  // namespace eyes
