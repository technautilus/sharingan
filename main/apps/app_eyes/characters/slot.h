/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// One character that a pack names beside its own, in its line EYES_CHARACTERS. characters.h includes this file once for
// each place that such a character can have, with the place as EYES_SLOT: so it must not be guarded against that.
//
// The file of the character is read with its namespace eyes::feel renamed to one inside that of the character of the
// pack. So a number that the file leaves out is found there, and one that the pack leaves out too in the engine.
#if EYES_SLOT <= EYES_CHARACTER_SLOTS

#define EYES_SLOT_NAMED EYES_APPLY(EYES_JOIN(EYES_PICK_, EYES_SLOT), (EYES_CHARACTERS))  // (file, eye, eye, ...)
#if !EYES_IN_BRACKETS(EYES_SLOT_NAMED)
#error "EYES_CHARACTERS is written as (character, eye, eye), (character, eye): each character in brackets with its eyes."
#endif
#define EYES_SLOT_FILE EYES_APPLY(EYES_HEAD, EYES_SLOT_NAMED)
#define EYES_SLOT_SPACE EYES_JOIN(slot_, EYES_SLOT)

#define feel characters::pack::EYES_SLOT_SPACE
#include EYES_FILE(., EYES_SLOT_FILE)
#undef feel

namespace eyes::characters {
namespace pack::EYES_SLOT_SPACE {
inline constexpr Answered To  = pack::To.with(Events);
inline constexpr Habits Whole = answering(EYES_HABITS_HERE, To);
inline constexpr Shares Share = shares_in<Shares>(To.effects(), EYES_TEXT(EYES_EFFECTS));
inline constexpr Shares Moves = shares_in<Shares>(To.gestures(), EYES_TEXT(EYES_EFFECTS));
EYES_LISTED_WELL;
inline constexpr std::string_view NotBuilt     = not_built(To.effects(), To.gestures(), EYES_TEXT(EYES_EFFECTS));
inline constexpr ::eyes::Places Ways           = places_in<::eyes::Places>(Changes, EYES_TEXT(EYES_CHANGES));
inline constexpr std::string_view WaysNotBuilt = not_built(Changes, EYES_TEXT(EYES_CHANGES));
inline constexpr Lists Said = {To.rows(), To.effects(), Never, gestures_said(To.gestures()), changes_said(Changes)};
// A file that the build has read before is not read again, and would be the character of the pack without a word.
static_assert(!same_places(EYES_HABIT_PLACES, Places) || std::string_view(EYES_TEXT(EYES_SLOT_FILE)) == EYES_TEXT(EYES_CHARACTER),
              "A character of EYES_CHARACTERS says nothing of its own: its file is named twice in the pack. Name it "
              "once, with all the eyes that have it.");
}  // namespace pack::EYES_SLOT_SPACE
template <>
inline constexpr Habits Slot<EYES_SLOT> = pack::EYES_SLOT_SPACE::Whole;
template <>
inline constexpr Shares SlotShare<EYES_SLOT> = pack::EYES_SLOT_SPACE::Share;
template <>
inline constexpr Shares SlotMoves<EYES_SLOT> = pack::EYES_SLOT_SPACE::Moves;
template <>
inline constexpr std::string_view SlotNotBuilt<EYES_SLOT> = pack::EYES_SLOT_SPACE::NotBuilt;
template <>
inline constexpr ::eyes::Places SlotWays<EYES_SLOT> = pack::EYES_SLOT_SPACE::Ways;
template <>
inline constexpr std::string_view SlotWaysNotBuilt<EYES_SLOT> = pack::EYES_SLOT_SPACE::WaysNotBuilt;
template <>
inline constexpr Lists SlotLists<EYES_SLOT> = pack::EYES_SLOT_SPACE::Said;
}  // namespace eyes::characters

#undef EYES_SLOT_NAMED
#undef EYES_SLOT_FILE
#undef EYES_SLOT_SPACE
#endif
#undef EYES_SLOT
