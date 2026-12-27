/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, with seven characters that say which effects they have
// (tests/eye_lists_test.cpp), and some of them what they never do (tests/eye_sheet.cpp). All other eyes have the character of the watch, which says no list: so they show
// every effect of the pack, as before.
// clang-format off
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/own_lists/one, itachi),                                                                   \
    (../../../../tests/packs/own_lists/mostly, sasuke, three_tomoe),                                                   \
    (../../../../tests/packs/own_lists/alone, nagato),                                                                 \
    (../../../../tests/packs/own_lists/ends, shisui),                                                                  \
    (../../../../tests/packs/own_lists/only_ends, sasuke_eternal),                                                     \
    (../../../../tests/packs/own_lists/nothing, izuna),                                                                \
    (../../../../tests/packs/own_lists/stranger, sarada)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
