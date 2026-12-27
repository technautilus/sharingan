/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "watch_pack.h"
#include "pack_file.h"
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <mooncake_log.h>

namespace eyes {

namespace {

pack::Table table;

}  // namespace

std::span<const EyeDesign> designs()
{
    return table.eyes();
}

int first_eye()
{
    return table.first();
}

bool open_pack()
{
    if (!table.eyes().empty()) return true;
    const int64_t begin = esp_timer_get_time();
    // The table is small and is read once for a picture. The fast memory has no room to give away: it lies in the other one.
    void* room       = nullptr;
    const auto place = [&](std::size_t size) {
        room = heap_caps_malloc(size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        return static_cast<std::byte*>(room);
    };
    char why[200];
    if (!pack::take(pack_bytes(), place, table, why, sizeof why)) {
        heap_caps_free(room);
        mclog::tagError("Irisling", "the eyes of this pack cannot be shown: {}", why);
        return false;
    }
    mclog::tagInfo("Irisling", "{} eyes from a pack of {} bytes: a table of {} bytes at {}, in {} us", table.eyes().size(),
                   pack_bytes().size(), table.size(), room, esp_timer_get_time() - begin);
    return true;
}

}  // namespace eyes
