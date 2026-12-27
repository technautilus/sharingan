/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The watch as it comes: the eyes of the Uchiha and the Rinnegan, calm and sure of themselves. README.md beside this
// file says what you see.
//
// A pack is a list of names, and nothing else: which shape the eye has, how it behaves, what its power shows, how one
// eye turns into another, and which eyes there are. ../README.md says how to make one of your own.
//
// Every line here stands in #ifndef, which no other pack needs: the packs of the tests take from this file what they do
// not say themselves.

// The shape of the eye: a file of styles/.
#ifndef EYES_STYLE
#define EYES_STYLE uchiha
#endif

// Its character, what it does and how often: a file of characters/.
#ifndef EYES_CHARACTER
#define EYES_CHARACTER uchiha
// 22 of its eyes are somebody with a character of their own, which says what differs from that one: (a file of
// characters/, the eye). A pack of the tests that names a character or its eyes does not get them, and a build that
// names one character has it in all eyes.
#if !defined(EYES_CHARACTERS) && !defined(EYES_ORDER) && !defined(EYES_BUILD_CHARACTER)
#define EYES_CHARACTERS                                                                                           \
    (itachi, itachi), (sasuke_boy, one_tomoe), (sasuke_team, two_tomoe), (sasuke_leaving, three_tomoe),           \
        (sasuke, sasuke), (sasuke_eternal, sasuke_eternal), (sasuke_rinnegan, sasuke_rinnegan), (sarada, sarada), \
        (fugaku, fugaku), (shisui, shisui), (kakashi, obito_kakashi), (shin, shin), (nanashi, nanashi),           \
        (indra, indra), (izuna, izuna), (madara, madara_eternal), (nagato, nagato), (momoshiki, momoshiki),       \
        (momoshiki_gold, momoshiki_gold), (urashiki, urashiki), (urashiki_blue, urashiki_blue), (kaguya, kaguya)
#endif
#endif

// What its power shows: classes of effects/, in the order in which the dice pick them.
#ifndef EYES_EFFECTS
#define EYES_EFFECTS Turn, Afterimage, RingPush, Glow, Negative, Blood
#endif

// How one eye turns into another: classes of changes/, in the order in which they are asked. The first that takes two
// eyes is theirs, and the last one takes every pair that is left.
#ifndef EYES_CHANGES
#define EYES_CHANGES Ripples, Waves, Tomoe, Awakening, Eternal, Rings
#endif

// The kinds of its eyes, from the least to the greatest: `kind` in tools/eyes/patterns/ is one of these words. A greater
// eye pays more for its power, and the change between two eyes begins at the lesser one.
#ifndef EYES_KINDS
#define EYES_KINDS tomoe, mangekyo, eternal, rinnegan
#endif

// What an eye may carry besides: `tags` in tools/eyes/patterns/. An effect or a change can be for eyes with a tag.
#ifndef EYES_TAGS
#define EYES_TAGS bleeds, kamui
#endif

// The eyes, in the order in which the right key goes through them: files of tools/eyes/patterns/. The watch begins
// with the first of them, unless a line EYES_FIRST names another one.
#ifndef EYES_ORDER
#define EYES_ORDER                                                                                                     \
    one_tomoe, two_tomoe, three_tomoe, itachi, sasuke, sasuke_eternal, sarada, fugaku, shisui, obito_kakashi, shin,    \
    naori, naka, rai, baru, nanashi, indra, izuna, madara, madara_eternal, nagato, sasuke_rinnegan, momoshiki,         \
    momoshiki_gold, urashiki, urashiki_blue, kaguya
// Three of them in which the measuring firmware plays the scenes of the power, as all of them would take too long: the
// heaviest to draw, one without a white, and one that fights as soon as the watch is shaken.
#ifndef EYES_MEASURED
#define EYES_MEASURED sasuke_eternal, nagato, indra
#endif
#endif
