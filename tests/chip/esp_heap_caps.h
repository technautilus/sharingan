/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The heap of the chip for a test on the computer: it counts what is taken and not given back, and can be full.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdlib>

#define MALLOC_CAP_8BIT (1 << 2)
#define MALLOC_CAP_SPIRAM (1 << 10)

inline int chip_rooms      = 0;
inline bool chip_heap_full = false;

inline void* heap_caps_malloc(std::size_t size, uint32_t)
{
    if (chip_heap_full) return nullptr;
    ++chip_rooms;
    return std::malloc(size);
}
inline void heap_caps_free(void* room)
{
    if (room) --chip_rooms;
    std::free(room);
}
