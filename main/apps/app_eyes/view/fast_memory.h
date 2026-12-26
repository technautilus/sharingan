/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <memory>
#include <new>
#include <string>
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

// PSRAM would be too slow for a smooth picture. The parts are separate, because the fast memory has no large gaps.
// A part that finds no room in it goes to the other memory: note_outside() says so.
template <typename T, typename... Arguments>
Fast<T> make_fast(Arguments&&... arguments)
{
#ifdef ESP_PLATFORM
    void* memory = heap_caps_malloc_prefer(sizeof(T), 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT, MALLOC_CAP_8BIT);
#else
    void* memory = std::malloc(sizeof(T));
#endif
    return Fast<T>(new (memory) T(std::forward<Arguments>(arguments)...));
}

// For what is seldom read: the other memory, so that the fast one is left to the parts that need it.
template <typename T>
Fast<T> make_slow()
{
#ifdef ESP_PLATFORM
    void* memory = heap_caps_malloc_prefer(sizeof(T), 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_8BIT);
#else
    void* memory = std::malloc(sizeof(T));
#endif
    return Fast<T>(new (memory) T());
}

inline bool in_fast_memory(const void* memory)
{
#ifdef ESP_PLATFORM
    return esp_ptr_internal(memory);
#else
    return memory != nullptr;
#endif
}

// Puts the name of a part on a list if it did not get into the fast memory.
inline void note_outside(std::string& list, const char* name, const void* part)
{
    if (in_fast_memory(part)) return;
    if (!list.empty()) list += ", ";
    list += name;
}

}  // namespace eyes
