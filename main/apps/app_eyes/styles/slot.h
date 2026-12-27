/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// One style that a pack names beside its own, in its line EYES_STYLES. styles.h includes this file once for each
// place that such a style can have, with the place as EYES_SLOT: so it must not be guarded against that.
//
// The file of the style is read with its namespace eyes::feel renamed to one inside that of the style of the pack.
// So a number that the file leaves out is found there, and one that the pack leaves out too in the engine.
#if EYES_SLOT <= EYES_SLOTS

#define EYES_SLOT_NAMED EYES_APPLY(EYES_JOIN(EYES_PICK_, EYES_SLOT), (EYES_STYLES))  // (file, eye, eye, ...)
#if !EYES_IN_BRACKETS(EYES_SLOT_NAMED)
#error "EYES_STYLES is written as (style, eye, eye), (style, eye): each style in brackets with its eyes."
#endif
#define EYES_SLOT_FILE EYES_APPLY(EYES_HEAD, EYES_SLOT_NAMED)
#define EYES_SLOT_SPACE EYES_JOIN(slot_, EYES_SLOT)

#define feel styles::pack::EYES_SLOT_SPACE
#include EYES_FILE(., EYES_SLOT_FILE)
#undef feel
#undef EYES_RIGHT_EYE  // Of a right eye (mirror.h): the next style is not one because this one was.

namespace eyes::styles {
namespace pack::EYES_SLOT_SPACE {
inline constexpr Style Whole = EYES_STYLE_HERE;
// A file that the build has read before is not read again, and would be the style of the pack without a word.
static_assert(!same_places(EYES_STYLE_PLACES, Places) || std::string_view(EYES_TEXT(EYES_SLOT_FILE)) == EYES_TEXT(EYES_STYLE),
              "A style of EYES_STYLES says nothing of its own. Its file is named twice in the pack; or it is the "
              "right eye of a style that the pack names too: a pack cannot have both eyes of a pair yet.");
}  // namespace pack::EYES_SLOT_SPACE
template <>
inline constexpr Style Slot<EYES_SLOT> = pack::EYES_SLOT_SPACE::Whole;
}  // namespace eyes::styles

#undef EYES_SLOT_NAMED
#undef EYES_SLOT_FILE
#undef EYES_SLOT_SPACE
#endif
#undef EYES_SLOT
