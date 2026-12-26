/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <algorithm>
#include <cstdint>

namespace eyes {

// A colour as the panel gets it: 5 bits of red, 6 of green and 5 of blue, the high byte first. The values are 0..65535.
//
// The steps of so few colours are hidden with four thresholds, in a pattern of 2 by 2: a pixel in an even row has the
// first or the second of these, by its column, and one in an odd row the third or the fourth.
inline constexpr uint32_t Thresholds[4] = {0, 2, 3, 1};

inline uint16_t pack(uint32_t r, uint32_t g, uint32_t b, uint32_t threshold)
{
    r = std::min<uint32_t>((r + threshold * 512 + 256) >> 11, 31);
    g = std::min<uint32_t>((g + threshold * 256 + 128) >> 10, 63);
    b = std::min<uint32_t>((b + threshold * 512 + 256) >> 11, 31);
    return __builtin_bswap16(uint16_t(r << 11 | g << 5 | b));
}

// The nearest colour of the panel, the same for every pixel: an even tone has no pattern of thresholds in it.
inline uint16_t pack(uint32_t r, uint32_t g, uint32_t b)
{
    r = std::min<uint32_t>((r + 1024) >> 11, 31);
    g = std::min<uint32_t>((g + 512) >> 10, 63);
    b = std::min<uint32_t>((b + 1024) >> 11, 31);
    return __builtin_bswap16(uint16_t(r << 11 | g << 5 | b));
}

}  // namespace eyes
