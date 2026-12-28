/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack for the tests: three eyes that have little in common with an eye of a face, so that no test and not the sheet
// takes such an eye for granted. The lamp has no white, no lids that are seen and no first look at you: it is light
// that drifts, and it goes out. The goat has a dark ball, and the shutter lies in a metal ring, with a blue rim.
//
// The pack names no style and no character: each eye has its own, and nobody has those of the pack. The effects are
// Glow and those of tests/eye_dims.h.
// clang-format off
#define EYES_NAME       "Unlike"
#define EYES_STYLES     (../../../../tests/packs/unlike/lamp_style, lamp), (../../../../tests/packs/unlike/goat_style, goat), \
                        (../../../../tests/packs/unlike/shutter_style, shutter)
#define EYES_CHARACTERS (../../../../tests/packs/unlike/lamp, lamp), (../../../../tests/packs/unlike/goat, goat), \
                        (../../../../tests/packs/unlike/shutter, shutter)
#define EYES_EFFECTS    Glow, Dusk, Nightfall
#define EYES_CHANGES    Bloom
#define EYES_KINDS      ghost, grazer, machine
#define EYES_TAGS
#define EYES_ORDER      lamp, goat, shutter
// clang-format on
