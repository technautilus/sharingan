/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: more eyes than the measuring firmware measures one by one, in three styles, and without the
// two eyes in which the watch as it comes is measured. So it is measured in one eye of each style, and of the first
// style the heaviest to draw is neither the first eye nor the last one, and of the second style both eyes are as heavy
// (tests/eye_profile_test.cpp). That second style has a line along its lids and a skin (tests/eye_styles_test.cpp).
#define EYES_STYLE cold
#define EYES_STYLES (../../../../tests/eye_heavy_lids, itachi, shin), (../../../../tests/eye_bright_ball, izuna)
#define EYES_ORDER  one_tomoe, itachi, three_tomoe, izuna, shin, two_tomoe

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
