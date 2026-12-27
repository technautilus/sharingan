/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The Byakugan and its family: the pale eye of the Hyuga at rest and at work, the Tenseigan that grows out of it, and
// the Jogan. README.md beside this file says what you see.

#define EYES_STYLE     byakugan
#define EYES_CHARACTER hyuga

// The eye sees far away, or beats with the chakra that runs into it, or shines. Now and then the picture is its
// negative at the end: so the world looks through these eyes. Turn is not among them, as the first eye has no pattern.
#define EYES_EFFECTS Farsight, Heartbeat, Glow, Negative

// The Jogan is pushed out from the pupil. When the Byakugan wakes up, its pupil and the wreath around it grow out of
// the pale eye in one calm turn. The flower of the Tenseigan comes out of rings.
#define EYES_CHANGES Ripples, Tomoe, Rings

// Tomoe is for the least of these kinds, and Ripples for two eyes of which one is of the greatest.
#define EYES_KINDS tomoe, mangekyo, eternal, rinnegan

#define EYES_ORDER byakugan, byakugan_active, tenseigan, jogan
