/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The flash of the chip for a test on the computer: one partition, which may be missing, and a count of what is mapped.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

using esp_err_t                   = int;
using esp_partition_subtype_t     = int;
using esp_partition_mmap_handle_t = uint32_t;
inline constexpr esp_err_t ESP_OK = 0, ESP_FAIL = -1;
inline constexpr int ESP_PARTITION_TYPE_DATA = 1, ESP_PARTITION_MMAP_DATA = 0;
struct esp_partition_t {
    uint32_t size;
};

inline std::vector<uint32_t> chip_flash;  // The bytes of the partition. Empty: the watch has no such partition.
inline bool chip_no_pages = false;        // The chip has no room left to map a part of the flash.
inline int chip_mapped    = 0;

inline const esp_partition_t* esp_partition_find_first(int type, esp_partition_subtype_t subtype, const char* name)
{
    static esp_partition_t partition;
    partition        = {uint32_t(chip_flash.size() * 4)};
    const bool there = type == ESP_PARTITION_TYPE_DATA && subtype == 0x40 && std::strcmp(name, "packs") == 0;
    return there && partition.size > 0 ? &partition : nullptr;
}
inline esp_err_t esp_partition_mmap(const esp_partition_t* partition, std::size_t offset, std::size_t size, int,
                                    const void** found, esp_partition_mmap_handle_t* handle)
{
    if (chip_no_pages || offset + size > partition->size) return ESP_FAIL;
    ++chip_mapped;
    *found  = reinterpret_cast<const uint8_t*>(chip_flash.data()) + offset;
    *handle = 1;
    return ESP_OK;
}
inline void esp_partition_munmap(esp_partition_mmap_handle_t)
{
    --chip_mapped;
}
