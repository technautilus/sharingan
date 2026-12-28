/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A pack for the tests: the watch as it comes, in which three eyes have another light and other tears, and two of these
// glow by themselves, each at its own pace (tests/eye_light_test.cpp).
// clang-format off
#define EYES_EFFECTS Blood
#define EYES_ORDER three_tomoe, itachi, sasuke, shisui
#define EYES_STYLES                                                                                                    \
    (../../../../tests/packs/light/tears, itachi),                                                                     \
    (../../../../tests/packs/light/one_tear, sasuke),                                                                  \
    (../../../../tests/packs/light/three_tears, shisui)
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/light/embers, three_tomoe),                                                               \
    (../../../../tests/packs/light/slow_embers, itachi)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
