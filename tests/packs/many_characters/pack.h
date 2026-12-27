/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: 32 eyes, and each has a character of its own. So many a pack can name beside its own one
// (tests/eye_many_characters_test.cpp). Who has which means nothing here.
// clang-format off
#define EYES_ORDER                                                                                                     \
    one_tomoe, two_tomoe, three_tomoe, itachi, sasuke, sasuke_eternal, sarada, fugaku, shisui, obito_kakashi, shin,    \
    naori, naka, rai, baru, nanashi, indra, izuna, madara, madara_eternal, nagato, sasuke_rinnegan, momoshiki,         \
    momoshiki_gold, urashiki, urashiki_blue, kaguya, byakugan, byakugan_active, tenseigan, jogan, example
#define EYES_CHARACTERS                                                                                                \
    (curious, one_tomoe), (gaara, two_tomoe), (hawk, three_tomoe), (hollow_ichigo, itachi), (hyuga, sasuke),           \
    (itachi, sasuke_eternal), (kaguya, sarada), (kakashi, fugaku), (madara, shisui), (makima, obito_kakashi),          \
    (muzan, shin), (nagato, naori), (naruto, naka), (nezuko, rai), (orochimaru, baru),                                 \
    (../../../../tests/packs/fingers/pushed, nanashi), (rengoku, indra), (restless, izuna), (sakura, madara),          \
    (sasuke_boy, madara_eternal), (sasuke_eternal, nagato), (sasuke_leaving, sasuke_rinnegan),                         \
    (sasuke_team, momoshiki), (shisui, momoshiki_gold), (sleepy, urashiki), (still, urashiki_blue),                    \
    (tanjiro, kaguya), (ulquiorra, byakugan), (veteran, byakugan_active),                                              \
    (../../../../tests/eye_never_stares, tenseigan), (../../../../tests/eye_short_temper, jogan),                      \
    (../../../../tests/packs/fingers/looks, example)
// clang-format on

// All that is not said here is as in the watch as it comes.
#include "../../../main/apps/app_eyes/packs/uchiha/pack.h"
