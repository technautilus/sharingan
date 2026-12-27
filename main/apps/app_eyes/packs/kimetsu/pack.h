/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Kimetsu: four eyes of Demon Slayer: Kimetsu no Yaiba, drawn after stills of the anime. README.md beside this file
// says what you see.

// Four people, so four faces: the style of the pack is Tanjiro's. Each of the others says what is different around its
// own eye: the lids, the line along them, the white and the skin.
#define EYES_STYLE  kimetsu
#define EYES_STYLES (nezuko, nezuko), (rengoku, rengoku), (muzan, muzan)

// Four people, so four characters. That of the pack is Tanjiro's, as its style is; each of the others has a file of
// its own, which says every number that the eye uses. README.md has the profile of each.
#define EYES_CHARACTER  tanjiro
#define EYES_CHARACTERS (nezuko, nezuko), (rengoku, rengoku), (muzan, muzan)

// Without the turn: these eyes have an above and a below, and would stand on their heads. The heartbeat is for the
// eye that is colours alone, which can show neither a turn nor an afterimage.
#define EYES_EFFECTS Afterimage, Glow, Heartbeat, Negative, Beam

// None of them turns. Between the first three the pupil opens and closes on the next one. Kindle is Muzan's: only his
// character names it, and by itself it is for eyes without a white.
#define EYES_CHANGES Kindle, Dilate

// The skin lights the whole screen, and the light of a power lies on all of it: the heavy scenes have 30 pictures a
// second, one after two refreshes of the panel.
#define EYES_AT_30 Heavy

#define EYES_ORDER tanjiro, nezuko, rengoku, muzan
