/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, in which four eyes do not fight when the watch is shaken, one fights with
// its whole eye, two get dizzy and one is knocked out. Each has a character that says only that and leaves all else to
// the character of the pack (tests/eye_shaken_test.cpp).
// clang-format off
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/shaken/disturbed, itachi), (../../../../tests/packs/shaken/unmoved, shisui),              \
    (../../../../tests/packs/shaken/shuts, izuna), (../../../../tests/packs/shaken/rocked, nagato),                \
    (../../../../tests/packs/shaken/bold, sasuke), (../../../../tests/packs/shaken/dizzy, one_tomoe),                  \
    (../../../../tests/packs/shaken/knocked, madara), (../../../../tests/packs/shaken/steady, sarada)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
