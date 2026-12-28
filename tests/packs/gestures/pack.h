/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A pack for the tests: the watch as it comes, in which six eyes have gestures (tests/eye_gesture_test.cpp). Their
// effects are those of tests/eye_leaning.h, beside Glow and Turn.
// clang-format off
#define EYES_EFFECTS Glow, NodOff, Sulk, Turn
#define EYES_ORDER three_tomoe, itachi, shisui, sasuke_eternal, nagato, sasuke, madara, sarada
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/gestures/nods, itachi),                                                                   \
    (../../../../tests/packs/gestures/both, shisui, sasuke_eternal),                                                           \
    (../../../../tests/packs/gestures/sulks, nagato), (../../../../tests/packs/gestures/laughs, sasuke),               \
    (../../../../tests/packs/gestures/stuck, madara), (../../../../tests/packs/gestures/chuckles, sarada)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
