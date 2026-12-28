/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "engine/model/eye_order.h"
#include "engine/pack/table.h"
#include "take_words.h"
#include <cstdio>

// The file of the pack of a build, packs/<name>/pack.bin: how a front end takes its eyes. The watch does it when the
// app is opened, and the programs on the computer when they first ask for an eye (tools/eyes_pack/here.cpp).
//
// The watch and the page with the living eye have the styles, the characters, the effects and the changes from the
// file, and take any file. In most programs on the computer these are compiled and know the eyes by their places: so
// there the file must have as many eyes as the pack of the build. What the effects and the changes of the build ask for
// is looked up in the words of the file, whatever they are.

namespace eyes {

// The bytes of that file, at a multiple of 4. The build makes them a part of the program: choice.cmake.
std::span<const uint8_t> pack_bytes();

namespace pack {

// Puts the eyes of a file into a table (Table::fill()), gives its words to the effects and the changes
// (take_words()), and its own effects and changes to a build that plays them (take_effects(), take_changes()). Any
// sound file, with any number of eyes: for whoever has all that these eyes wear from the file too. If it cannot, the
// table and the words are as they were, and `why` says why.
template <typename Room>
bool take_any(std::span<const uint8_t> bytes, const Room& room, Table& table, char* why, std::size_t size, int eyes = 0)
{
    Table made;
    if (const Fault fault = made.fill(bytes, room)) {
        tell(fault, why, size);
        return false;
    }
    if (eyes > 0 && int(made.eyes().size()) != eyes) {
        std::snprintf(why, size, "it is the file of another pack: it has %d eyes, and not %d", int(made.eyes().size()),
                      eyes);
        return false;
    }
    table = made;
    take_words({made.words().kinds, made.words().tags});
    take_effects(made.effects(), made.at_30() != NoWordAt30, At30(made.at_30()));
    if constexpr (characters::Live) {
        const ChangesOfFile changes{made.changes().changes, made.changes().common};
        take_changes(&changes);
    }
    return true;
}
// The same for the file of the pack of a build. Where that pack is compiled, too, it must have as many eyes.
template <typename Room>
bool take(std::span<const uint8_t> bytes, const Room& room, Table& table, char* why, std::size_t size)
{
    return take_any(bytes, room, table, why, size, styles::Live && characters::Live ? 0 : names_in(Order));
}

}  // namespace pack

}  // namespace eyes
