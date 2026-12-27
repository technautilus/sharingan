/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace eyes {

// The eyes of the watch: from here on designs() has them. They are read from the file of the pack when the app is first
// opened, and stay while the watch is on. False if the file cannot be shown: the log says why, there is no eye, and
// whoever asked must not draw one. It may be asked again at any time.
// A build whose eyes wear all that their file says (STOPWATCH_EYES_FROM_FILE) looks into the partition `packs` first,
// and takes the file of any pack there.
bool open_pack();

// The eye that the pack shows first.
int first_eye();

}  // namespace eyes
