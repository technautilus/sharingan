/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The character that a maker gives to an eye. It is that of an eye of any pack of the repository, with its powers and
// its gestures, and it stays with the eye in whatever pack that is shown. A module has only what its own pack names. So
// the module of the other pack writes that character into bytes, and this one reads them with the reader of the watch.
#pragma once
#include "own_eyes.h"

namespace eyes::own {

// The file of a pack with one character in it: that of an eye of the pack of this build, by its place there, with the
// effects on its lists. A file has an eye and a style as well: they are a bare one of the same kind, and that of the
// pack.
std::vector<uint8_t> packed_character(int eye);
// Such a file with one effect that the pack of this build has, by its name in EYES_EFFECTS, and nobody's character.
std::vector<uint8_t> packed_power(std::string_view effect);
// What that character is, for the page: a text of JSON. eye_api.h says what is in it. Below zero it is nobody's.
std::string told_character(int eye);
// The numbers of a character by their names, as in there.
std::string told_numbers(const Habits& habits);
// What it does at each event, by the names of both.
std::string told_answers(const Habits& habits);
// Gives a character another number, by its number in the table: as near to this one as its type and its range go.
void write_number(Habits& habits, int number, double value);
// The table of the numbers of a character, in the same way.
std::string character_fields();
// And the events, with the answers that each may have.
std::string character_events();

// A character that was taken: a guest in this module.
struct Guest {
    std::vector<uint32_t> bytes;
    std::vector<pack::Eye> room;
    pack::Pack<pack::Eye> said;  // It points into those two.
    Habits habits;
    Shares shares, moves;  // Its lists in the numbers of this build: see below.
    const pack::Character& character() const
    {
        return said.characters.characters[0];
    }
};
// Takes such a file out of this many bytes, and returns the number of the guest: -1 if it is no sound one, and -2 if
// there is no room for its effects. An effect that the pack of this build has is that one. Each other one gets a number
// behind those of the build, as the effects of a file do: for guests there are as many as for a file (MostOwnEffects).
int take_guest(std::span<const uint8_t> file);
const Guest* guest(int which);
// None is there any more, and no eye that was made: as after visit(), which does the same. No eye may be on a screen.
void forget_guests();

// A list of names of the build as a file has it: "tomoe mangekyo" for "tomoe, mangekyo".
std::string with_spaces(std::string_view list);
// The place of each tag that is in `mask` of one list of words, in another list. NoTag is among them if it has none.
uint16_t tags_there(uint16_t mask, std::string_view from, std::string_view to);

}  // namespace eyes::own
