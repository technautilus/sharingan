/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: eyes with a pupil that an effect narrows and opens (Channel::Pupil in engine/play/track.h). They
// are drawn in patterns/ beside this file, and tools/eyes/bake_eyes.py writes their table, eye_designs.cpp. The slit
// stands, the bar lies, the wedge has its middle above that of the eye, the pupil of the cap is a hole in it, and the last
// one has no shape that is its pupil. Narrow and Open are in tests/eye_pupils.h, which a build has to include.
#define EYES_ORDER   slit, bar, wedge, cap, round
#define EYES_EFFECTS Glow, Afterimage, Narrow, Open

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
