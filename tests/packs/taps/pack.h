/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A pack for the tests: the watch as it comes, in which six eyes take a tap each in another way
// (tests/eye_tap_test.cpp).
// clang-format off
#define EYES_EFFECTS Glow, Turn
#define EYES_ORDER three_tomoe, itachi, shisui, sasuke_eternal, nagato, two_tomoe, izuna
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/taps/turns, nagato),                                                                      \
    (../../../../tests/packs/taps/blinks, shisui),                                                                     \
    (../../../../tests/packs/taps/asides, sasuke_eternal),                                                             \
    (../../../../tests/packs/taps/past_you, itachi),                                                                   \
    (../../../../tests/packs/taps/looks_there, two_tomoe),                                                             \
    (../../../../tests/packs/taps/waits_there, izuna)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
