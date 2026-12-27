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

// The cut is Mihawk's, and Loom is Imu's. A pack has one list for all of its eyes, so today each of them shows both.
#define EYES_EFFECTS HawkStrike, Loom

// The next eye takes the place of the last one from the middle outwards. Nothing turns.
#define EYES_CHANGES NewPupil

#define EYES_ORDER mihawk, imu_shadow, imu
