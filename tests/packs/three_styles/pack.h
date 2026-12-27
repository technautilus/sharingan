/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: the watch as it comes, with three styles. Its own is not that of the watch (styles/cold.h):
// so what a style of a single eye leaves out is seen to be the pack's number, and not the engine's. Of every three
// eyes in the order of the keys, the first has the style of the pack, the second one with other lids, which is the
// style of the watch written out (styles/uchiha.h), and the third the bright ball of the tests, which says four
// things and has all else of the pack. So a key always leads to an eye with another style
// (tests/eye_styles_test.cpp).
#define EYES_STYLE cold
#define EYES_STYLES                                                                                                    \
    (uchiha, two_tomoe, sasuke, fugaku, shin, rai, indra, madara_eternal, momoshiki, urashiki_blue),                    \
        (../../../../tests/eye_bright_ball, three_tomoe, sasuke_eternal, shisui, naori, baru, izuna, nagato,           \
         momoshiki_gold, kaguya)

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
