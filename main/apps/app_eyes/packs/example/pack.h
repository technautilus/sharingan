/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The example of a pack, with every line that a pack can have: a small watch of three eyes, in the example of a shape
// and of a character. ../README.md goes through it line by line.

// The shape of the eye: a file of styles/.
#define EYES_STYLE round

// Eyes with a shape of their own: for each a file of styles/ and the eyes that have it, in brackets. Such a file says
// only what it changes; all else is as in the style of the line above. An eye that is not named here has that one.
#define EYES_STYLES (dark, sasuke_eternal)

// Its character, what it does and how often: a file of characters/.
#define EYES_CHARACTER restless

// Eyes with a character of their own: for each a file of characters/ and the eyes that have it, in brackets. Such a
// file says only what it changes; all else is as in the character of the line above.
#define EYES_CHARACTERS (still, sasuke_eternal)

// What its power shows: classes of effects/, in the order in which the dice pick them.
#define EYES_EFFECTS Turn, Glow

// How one eye turns into another: classes of changes/, in the order in which they are asked. The first that takes two
// eyes is theirs, and the last one takes every pair that is left.
#define EYES_CHANGES Awakening, Rings

// The kinds of its eyes, from the least to the greatest, and what an eye may carry besides: the words that the drawings of
// its eyes say in `kind` and `tags`.
#define EYES_KINDS tomoe, mangekyo, eternal
#define EYES_TAGS bleeds

// The eyes, in the order in which the right key goes through them: files of tools/eyes/patterns/.
#define EYES_ORDER three_tomoe, example, sasuke_eternal

// The eye that the watch begins with. Without this line it is the first of the list.
#define EYES_FIRST example
