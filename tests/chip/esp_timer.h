/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The clock of the chip for a test on the computer: the test says what time it is.
#pragma once
#include <cstdint>

inline int64_t chip_time = 0;  // Microseconds.

inline int64_t esp_timer_get_time()
{
    return chip_time;
}
