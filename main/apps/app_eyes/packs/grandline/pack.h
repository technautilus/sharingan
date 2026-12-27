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

#define EYES_EFFECTS HawkStrike, RingWave, Clench, Glow, Negative

// The rings of one eye spin, and those of the next one come out of them.
#define EYES_CHANGES Rings

#define EYES_ORDER mihawk, imu_shadow, imu
