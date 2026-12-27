/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Kimetsu: four eyes of Demon Slayer: Kimetsu no Yaiba, drawn after stills of the anime. README.md beside this file
// says what you see.

#define EYES_STYLE kimetsu

// Four people, so four characters. That of the pack is Tanjiro's, as its style is; each of the others has a file of
// its own, which says every number that the eye uses. README.md has the profile of each.
#define EYES_CHARACTER  tanjiro
#define EYES_CHARACTERS (nezuko, nezuko), (rengoku, rengoku), (muzan, muzan)

// Without the turn: these eyes have an above and a below, and would stand on their heads. The heartbeat is for the
// eye that is colours alone, which can show neither a turn nor an afterimage.
#define EYES_EFFECTS Afterimage, Glow, Heartbeat, Negative

// The four are of one rank, so the change that takes every pair is the only one that they get.
#define EYES_CHANGES Rings

#define EYES_ORDER tanjiro, nezuko, rengoku, muzan
