/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the watch: what a line along the lids and a skin cost there, as a maker draws them. Two eyes have both, a
// light one and the one with the most outlines, and the third has the skin alone. A pack with a skin must bear 0.75 ms
// more in every scene: see "On the watch" in the README of the app.
#define EYES_STYLE   ../../../../tests/eye_drawn_unlined
#define EYES_STYLES  (../../../../tests/eye_drawn, tanjiro, sasuke_eternal)
#define EYES_EFFECTS Afterimage, Glow, Negative
// Eyes of two packs, so their words for the kinds stand together.
#define EYES_KINDS   low, middle, eternal, highest
#define EYES_ORDER   tanjiro, nezuko, sasuke_eternal

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
