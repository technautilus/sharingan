/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, whose eyes have three sizes. Its own style has a line along the lids
// and a skin around the eye (tests/eye_skinned.h), so that all that counts in radii of the iris is there to be seen.
// Of every three eyes in the order of the keys, the first has the style of the pack and so the size of the pattern,
// the second is about three quarters of that (tests/eye_small.h), and the third six tenths
// (tests/eye_smallest.h). So a key always leads to an eye of another size (tests/eye_sizes_test.cpp).
#define EYES_STYLE ../../../../tests/eye_skinned
#define EYES_STYLES                                                                                                    \
    (../../../../tests/eye_small, two_tomoe, sasuke, fugaku, shin, rai, indra, madara_eternal, momoshiki,              \
     urashiki_blue),                                                                                                   \
        (../../../../tests/eye_smallest, three_tomoe, sasuke_eternal, shisui, naori, baru, izuna, nagato,              \
         momoshiki_gold, kaguya)

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
