/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A pack for the tests: the watch as it comes, in which four eyes blink each in another way
// (tests/eye_blinks_test.cpp), and a fifth gets bored when nobody comes (tests/eye_bored_test.cpp).
// clang-format off
#define EYES_ORDER three_tomoe, itachi, shisui, sasuke_eternal, nagato, sarada
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/blinks/clock, itachi),                                                                    \
    (../../../../tests/packs/blinks/never, shisui),                                                                    \
    (../../../../tests/packs/blinks/seldom, sasuke_eternal),                                                           \
    (../../../../tests/packs/blinks/no_ends, nagato),                                                                    \
    (../../../../tests/packs/blinks/bored, sarada)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
