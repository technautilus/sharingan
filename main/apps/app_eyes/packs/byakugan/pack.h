/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The Byakugan and its family: the pale eye of the Hyuga at rest and at work, the Tenseigan that grows out of it, and
// the Jogan. README.md beside this file says what you see.

// Every eye has the shape of the first one. The others have their own line along the lids and their own skin.
#define EYES_STYLE      byakugan
#define EYES_STYLES     (byakugan_active, byakugan_active), (tenseigan, tenseigan), (jogan, jogan)

// Four people, and each has a character of its own.
#define EYES_CHARACTER  hinata
#define EYES_CHARACTERS (neji, byakugan_active), (toneri, tenseigan), (boruto, jogan)

// Each of the four has a list of its own, in its character: the two soft beats are Hinata's, the far sight is Neji's,
// the pulse with light is Toneri's, and the omen Boruto's. The last two glow as well. The four behind Glow are what
// each of them does by itself now and then, in the same order.
#define EYES_EFFECTS SoftBeats, Farsight, Tide, Omen, Glow, ShySmile, Verdict, Pang, Discern

// No eye of this family turns. The ring of the Jogan lights up in the dark, the pupil and the wreath of the Byakugan
// come out of the pale iris where they stand, and the flower of the Tenseigan grows out of the pupil.
#define EYES_CHANGES Kindle, Surface, Bloom

#define EYES_ORDER byakugan, byakugan_active, tenseigan, jogan

// The light of the Tenseigan costs up to 21.7 ms with the skin: heavy scenes run at 30 pictures a second, all else at 59.
#define EYES_AT_30 Heavy
