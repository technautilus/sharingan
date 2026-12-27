/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, with three eyes that stand upright (EyeDesign::upright). They are drawn
// in patterns/ beside this file, and tools/eyes/bake_eyes.py writes their table, eye_designs.cpp.
// The third has a character of its own, which swings it back faster: quick.h.
#define EYES_ORDER slit, bar, wedge
#define EYES_CHARACTERS (../../../../tests/packs/standing/quick, wedge)

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
