/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, with two eyes of 36 shapes, as many as a file may give an eye, and with
// two of 24. No eye of the repository has more than 15. They are drawn in patterns/ beside this file, and
// tools/eyes/bake_eyes.py writes their table, eye_designs.cpp.
//
// A watch has drawn them on 28 December 2026 (406c7a31), without a skin and with their heavy scenes set to 30, as a pack
// could say then: no picture late, none torn, and room for 4 ms or more in each scene. The keys ran at 59, with 11.1 ms
// of work at most. All outlines of an eye together are 7,800 to 11,900 pixels long here, and 10,000 at most in the
// repository: a file may give an eye longer ones, and nobody has measured that.
#define EYES_ORDER    blades_36, shards_36, blades_24, shards_24
#define EYES_MEASURED blades_36, shards_36, blades_24, shards_24

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
