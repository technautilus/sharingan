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

// One for each of them: the two soft beats are Hinata's, the far sight is Neji's, the pulse with light is Toneri's, and
// the glow Boruto's. The engine cannot give an effect to a single eye yet, so today every eye shows all four in turn.
#define EYES_EFFECTS SoftBeats, Farsight, Tide, Glow

// The Jogan is pushed out from the pupil. When the Byakugan wakes up, its pupil and the wreath around it grow out of
// the pale eye in one calm turn. The flower of the Tenseigan comes out of rings.
#define EYES_CHANGES Ripples, Tomoe, Rings

// Tomoe is for the least of these kinds, and Ripples for two eyes of which one is of the greatest.
#define EYES_KINDS tomoe, mangekyo, eternal, rinnegan

#define EYES_ORDER byakugan, byakugan_active, tenseigan, jogan
