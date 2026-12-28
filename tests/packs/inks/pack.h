/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: eyes with shapes in a colour (tests/eye_inks_test.cpp). They are drawn in patterns/ beside this
// file, and tools/eyes/bake_eyes.py writes their table, eye_designs.cpp. Kindle, Third and Both are in tests/eye_inks.h,
// which a build has to include.
#define EYES_ORDER   lamp, facets, no_ink, four_inks, gleam, gleam_too
#define EYES_EFFECTS Glow, Kindle, Third, Both

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
