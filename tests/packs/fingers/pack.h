/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, in which the patterns of five eyes do not turn. Each has a character that
// says only that, and what it does under a finger instead (tests/eye_finger_test.cpp). One of them has an above and a
// below: sennin.
// clang-format off
#define EYES_ORDER three_tomoe, itachi, sasuke_eternal, sennin, shisui, nagato
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/fingers/looks, itachi, sasuke_eternal, sennin),                                               \
    (../../../../tests/packs/fingers/pushed, shisui),                                                                \
    (../../../../tests/packs/fingers/waits, nagato)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
