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
// comes. A build may also give a single name, on top of the watch as it comes: EYES_STYLE=round. README.md says how
// to give them to the build of the watch and to that of the computer.
//
// This file holds names only. Who needs what they name includes it: model/feel.h the style and the character,
// effects/effects.h and changes/changes.h their lists, model/eye_order.h the eyes.

#define EYES_QUOTE(text) #text
#define EYES_FILE(folder, name) EYES_QUOTE(folder/name.h)
#define EYES_PACK_FILE(name) EYES_QUOTE(packs/name/pack.h)
// A list of names as one text: "itachi, sasuke".
#define EYES_TEXT_OF(...) #__VA_ARGS__
#define EYES_TEXT(...) EYES_TEXT_OF(__VA_ARGS__)

#ifdef EYES_PACK
#include EYES_PACK_FILE(EYES_PACK)
#endif
// What a pack leaves out is as in the watch as it comes.
#include "packs/uchiha/pack.h"
