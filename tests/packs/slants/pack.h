/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// A pack for the tests: the watch as it comes, in which the lids of three eyes slant by themselves, one of them makes a
// gesture after a fight, and a fourth smiles at rest (tests/eye_slant_test.cpp). Its effects are Glow and that of tests/eye_faces.h.
// clang-format off
#define EYES_EFFECTS Glow, Moods
#define EYES_CHARACTERS                                                                                                \
    (../../../../tests/packs/slants/angry, itachi),                                                                    \
    (../../../../tests/packs/slants/worried, shisui),                                                                  \
    (../../../../tests/packs/slants/grins, izuna),                                                                     \
    (../../../../tests/packs/slants/smiles, sarada)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
