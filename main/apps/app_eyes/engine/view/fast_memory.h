/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstring>
#include <memory>
#include <new>
#include <string>
#include <type_traits>
#include <utility>
#ifdef ESP_PLATFORM
#include <esp_heap_caps.h>
#include <esp_memory_utils.h>
#else
#include <cstdlib>
#endif

// For the few loops that do most of the work: they need not wait for the flash memory. There is not much room for it.
#ifdef ESP_PLATFORM
#include <esp_attr.h>
#define FAST_CODE IRAM_ATTR
#else
#define FAST_CODE
#endif
// And for a part of such a loop: without this the compiler may make a function of its own out of it, which then lies in
// the flash memory.
#define FAST_INLINE inline __attribute__((always_inline))

namespace eyes {

struct FastDelete {
    template <typename T>
    void operator()(T* object) const
    {
        object->~T();
#ifdef ESP_PLATFORM
        heap_caps_free(object);
#else
        std::free(object);
#endif
    }
};
template <typename T>
using Fast = std::unique_ptr<T, FastDelete>;

// The chip has three memories. The fast one is small, and has no large gaps. The other one, PSRAM, is large, and too
// slow for the tables of a smooth picture. And 8 KB belong to the clock of the chip (RTC): the SDK counts them as
// internal, and hands them out to whoever asks for internal memory when the fast one has no piece that is large
// enough. They are several times slower than it: a task whose stack lay there took one and a half times as long for
// all that it did. So only the first counts as fast here.
inline bool in_fast_memory(const void* memory)
{
#ifdef ESP_PLATFORM
    return esp_ptr_in_dram(memory);
#else
    return memory != nullptr;
#endif
}

#ifndef ESP_PLATFORM
// On the computer all memory is the same. A test may give a function here, and is told of every part that asks for the
// fast one: tests/eye_cost_test.cpp. The firmware has nothing of this.
inline void (*fast_asked)(void* memory, std::size_t bytes) = nullptr;
#endif

// Room in the fast memory; if it has none, in the other one rather than in that of the clock.
inline void* fast_room(std::size_t bytes)
{
#ifdef ESP_PLATFORM
    void* memory = heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (memory && !in_fast_memory(memory)) {
        heap_caps_free(memory);
        memory = nullptr;
    }
    return memory ? memory : heap_caps_malloc_prefer(bytes, 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_8BIT);
#else
    void* memory = std::malloc(bytes);
    if (fast_asked) fast_asked(memory, bytes);
    return memory;
#endif
}

// What a table of this size takes of the fast memory. The chip hands out pieces of certain sizes only, sixteen between
// a power of two and the next one, and puts four bytes before each. So a table of 47,328 bytes takes 49,156. The
// addresses in the logs of the watch say it, and tools/fast_memory.py counts with the same rule.
constexpr std::size_t fast_taken(std::size_t bytes)
{
    const std::size_t whole = (bytes + 3) / 4 * 4;
    const std::size_t step  = std::max<std::size_t>(std::bit_floor(whole) / 16, 4);
    return (whole + step - 1) / step * step + 4;
}

// How much of the fast memory is free, and its largest free piece. The memory of the clock does not count: of all
// that is internal, only the fast memory can be used for DMA.
inline std::size_t fast_memory_left()
{
#ifdef ESP_PLATFORM
    return heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
#else
    return 0;
#endif
}
inline std::size_t fast_memory_piece()
{
#ifdef ESP_PLATFORM
    return heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
#else
    return 0;
#endif
}

// The parts are separate, because the fast memory has no large gaps. A part that finds no room in it goes to the
// other memory: note_outside() is there to say so.
template <typename T, typename... Arguments>
Fast<T> make_fast(Arguments&&... arguments)
{
    return Fast<T>(new (fast_room(sizeof(T))) T(std::forward<Arguments>(arguments)...));
}

// A part whose last table is as long as the size of the iris asks for (EYES_STYLES_LIVE, model/sized.h): of T only so
// many bytes are there, from its beginning, and all of them are 0. Nobody may read or write behind them.
template <typename T>
Fast<T> make_fast_beginning(std::size_t bytes)
{
    static_assert(std::is_trivially_destructible_v<T>);
    return Fast<T>(static_cast<T*>(std::memset(fast_room(bytes), 0, bytes)));
}

// For what is seldom read, or was measured to be as quick there: the other memory, so that the fast one is left to
// the parts that need it. Such a part is where it should be, and is not on the list of note_outside().
template <typename T, typename... Arguments>
Fast<T> make_slow(Arguments&&... arguments)
{
#ifdef ESP_PLATFORM
    void* memory = heap_caps_malloc_prefer(sizeof(T), 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_8BIT);
#else
    void* memory = std::malloc(sizeof(T));
#endif
    return Fast<T>(new (memory) T(std::forward<Arguments>(arguments)...));
}

// Puts the name of a part on a list if it did not get into the fast memory.
inline void note_outside(std::string& list, const char* name, const void* part)
{
    if (in_fast_memory(part)) return;
    if (!list.empty()) list += ", ";
    list += name;
}

}  // namespace eyes
