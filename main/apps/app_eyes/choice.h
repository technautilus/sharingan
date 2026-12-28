/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// What is built: the one door through which the content of a watch comes in. A pack names all of it, a folder of
// packs/: the shape of the eye, its character, the effects of its power, the changes between two eyes, and the eyes.
// The watch, the previews and the tests on the computer all read it here. packs/README.md says how to make a pack.
//
// A build names its pack: EYES_PACK=<name>, for packs/<name>/pack.h. Without one it is packs/uchiha, the watch as it
// comes. A build may also name one style or one character in place of that of its pack: EYES_STYLE=<name> and
// EYES_CHARACTER=<name>. choice.cmake takes the three for the watch and for the computer, and tells them to this file.
//
// The firmware takes none of that. It plays the file of a pack, pack.bin, and its engine is the same for every pack: it
// is built with EYES_OF_A_FILE. eyes_of_any_file() in choice.cmake says what goes with that.
//
// This file holds names only. Who needs what they name includes it: engine/model/feel.h the style and the character,
// effects/effects.h and changes/changes.h their lists, engine/model/eye_order.h the eyes.

#define EYES_QUOTE(text) #text
#define EYES_FILE(folder, name) EYES_QUOTE(folder/name.h)
#define EYES_PACK_FILE(name) EYES_QUOTE(packs/name/pack.h)
// A list of names as one text: "itachi, sasuke".
#define EYES_TEXT_OF(...) #__VA_ARGS__
#define EYES_TEXT(...) EYES_TEXT_OF(__VA_ARGS__)

#ifdef EYES_OF_A_FILE
#define EYES_ORDER nobody  // All that an eye has comes with it from the file. What is built is packs/left_out.h.
#elif defined(EYES_PACK)
#include EYES_PACK_FILE(EYES_PACK)
#else
#include "packs/uchiha/pack.h"
#endif
// What the build names itself comes before what its pack says.
#ifdef EYES_BUILD_STYLE
#undef EYES_STYLE
#define EYES_STYLE EYES_BUILD_STYLE
#endif
#ifdef EYES_BUILD_CHARACTER
#undef EYES_CHARACTER
#define EYES_CHARACTER EYES_BUILD_CHARACTER
#endif
// What a pack leaves out is that of nobody, and never that of another pack.
#include "packs/left_out.h"
// Which scenes have a picture in every second refresh of the panel, 30 in a second: Never, Heavy or Always. See At30 in
// engine/model/rhythm.h.
#ifndef EYES_AT_30
#define EYES_AT_30 Never
#endif
