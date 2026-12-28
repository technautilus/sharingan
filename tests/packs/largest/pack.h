/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: as much as a file may bring of what the engine keeps at work. 32 effects, and of those that
// there are the ones with the largest players; 32 characters and 16 styles beside its own ones; and all changes. No eye
// is meant to be looked at. The firmware is built with it, as a value on the stack that grows with a pack has to be
// found before a watch finds it: issue 190, and the limit in main/CMakeLists.txt.
// clang-format off
#define EYES_EFFECTS                                                                                                   \
    SingleBlow, Sense, Outbreak, SoftBeats, Snicker, ShySmile, Omen, Notice, Laugh, Grin, Gather, Concern, Appraise,   \
    Strike, SandCoffin, RingWave, RingPush, Quarry, Pounce, Pang, KillingIntent, Discern, DeepBreath, Clench, Cheer,   \
    ChakraSurge, Cero, Beam, Turn, Glow, Negative, Blood
#define EYES_CHANGES                                                                                                   \
    Surface, Kindle, Bloom, Dilate, NewPupil, Snap, Kamui, Ripples, Waves, Tomoe, Awakening, Eternal, Rings
// The one of the pack has the largest iris: a single eye may only have a smaller one.
#define EYES_STYLE byakugan
#define EYES_STYLES                                                                                                    \
    (round, one_tomoe), (byakugan_active, two_tomoe), (cold, three_tomoe), (tenseigan, itachi), (dark, sasuke),    \
    (jogan, sasuke_eternal), (hawk, sarada), (sennin, fugaku), (kimetsu, shisui), (makima, obito_kakashi),      \
    (muzan, shin), (naruto, naori), (nezuko, naka), (orochimaru, rai), (rengoku, baru), (sakura, nanashi)

// Its eyes and their characters are those of the pack with the most characters.
#include "../many_characters/pack.h"
