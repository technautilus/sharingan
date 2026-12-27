/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, some of whose eyes have a tall iris. Its own style has a line along the
// lids and a skin around the eye (tests/eye_skinned.h), and a round iris. Of every three eyes in the order of the keys,
// the first has the style of the pack, the second an iris that is a quarter higher than wide (tests/eye_tall.h), and
// the third one as tall as an iris can be (tests/eye_tallest.h). So a key always leads to an eye of another height
// (tests/eye_tall_test.cpp).
#define EYES_STYLE ../../../../tests/eye_skinned
#define EYES_STYLES                                                                                                    \
    (../../../../tests/eye_tall, two_tomoe, sasuke, fugaku, shin, rai, indra, madara_eternal, momoshiki,               \
     urashiki_blue),                                                                                                   \
        (../../../../tests/eye_tallest, three_tomoe, sasuke_eternal, shisui, naori, baru, izuna, nagato,               \
         momoshiki_gold, kaguya)

// What this pack leaves out, as the order of its eyes, is as in the watch that comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
