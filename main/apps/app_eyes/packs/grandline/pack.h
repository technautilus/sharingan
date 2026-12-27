/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Grand Line: Mihawk of One Piece. README.md beside this file says what you see.

#define EYES_STYLE     hawk
#define EYES_CHARACTER hawk

// Imu has other lids and other ways than Mihawk, and the shadow of Imu has lids of its own.
#define EYES_STYLES     (imu, imu), (imu_shadow, imu_shadow)
#define EYES_CHARACTERS (imu, imu, imu_shadow)

// The cut is Mihawk's, and Loom is Imu's: their characters say so. The last two are what they do when nobody touches
// them: he follows something with his eyes, and Imu looks down.
#define EYES_EFFECTS HawkStrike, Loom, Quarry, FromAbove

// Nothing turns. Between Mihawk and Imu, whose kinds differ, one is taken over from the pupil outwards. The last one is
// for the two eyes of Imu: the light of the shadow goes out, and in the dark the face lights up.
#define EYES_CHANGES Bloom, Kindle

// The kinds are those of the engine. Mihawk is of the middle one, and Imu, who rules, of a high one: so Bloom runs from
// him to Imu, and back the other way round.
#define EYES_ORDER mihawk, imu_shadow, imu
