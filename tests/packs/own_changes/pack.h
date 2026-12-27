/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: seven eyes of the watch as it comes, of which four have a character that says nothing but which
// change is their own (tests/eye_own_change_test.cpp).
// clang-format off
#define EYES_ORDER one_tomoe, three_tomoe, itachi, sasuke, shisui, sasuke_eternal, nagato
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/own_changes/kindles, itachi),                                                             \
    (../../../../tests/packs/own_changes/blooms, sasuke),                                                              \
    (../../../../tests/packs/own_changes/spins, shisui),                                                               \
    (../../../../tests/packs/own_changes/grows, sasuke_eternal)
#define EYES_CHANGES Ripples, Tomoe, Awakening, Eternal, Kindle, Snap, Bloom, Rings
#define EYES_CHARACTER uchiha
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
