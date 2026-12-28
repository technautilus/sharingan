/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A pack for the tests: four eyes whose opening has no corners, one of them smaller than the pattern of the pack, and
// one that has both corners (tests/eye_round_ends_test.cpp).
// clang-format off
#define EYES_EFFECTS Blood
#define EYES_ORDER three_tomoe, itachi, sasuke, shisui, madara
// They fight and glare as in the watch as it comes: so keys come in every state of the lids.
#define EYES_CHARACTER uchiha
#define EYES_STYLES                                                                                                    \
    (../../../../tests/packs/round_ends/circle, itachi),                                                               \
    (../../../../tests/packs/round_ends/lined, sasuke),                                                                \
    (../../../../tests/packs/round_ends/half_round, shisui),                                                           \
    (../../../../tests/packs/round_ends/one_tone, madara)
// clang-format on

// All that is not said here is nobody's.
#include "../../../main/apps/app_eyes/packs/left_out.h"
