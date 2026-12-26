/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "inversion.h"
#include "fast_math.h"
#include "fast_memory.h"
#include <algorithm>

namespace eyes {

namespace {

// Two pixels at once, as they lie in the memory, the high byte of each first: in such a pixel the bits of red are
// 3 to 7, those of blue 8 to 12, and those of green 13 to 15 and, above them, 0 to 2.
using Pair = uint32_t __attribute__((may_alias));

// The negative of two pixels, at half the light: every bit is turned over, and then each colour goes one bit down.
// Only the green has to go around the corner for it, from bit 0 to bit 15.
inline uint32_t turned(uint32_t pair)
{
    pair = ~pair;
    return (pair >> 1 & 0x6F7B6F7Bu) | (pair << 15 & 0x80008000u);
}

inline uint16_t turned(uint16_t pixel)
{
    return uint16_t(turned(uint32_t(pixel)));
}

// A part of draw(), and in the fast memory only as that: the compiler must not make a function of its own of it.
[[gnu::always_inline]] inline void turn(uint16_t* pixel, uint16_t* end)
{
    if (pixel >= end) return;
    // By pairs, from where a pair may lie in the memory.
    if (uintptr_t(pixel) & 2) *pixel = turned(*pixel), ++pixel;
    for (; pixel + 2 <= end; pixel += 2) {
        Pair* const pair = reinterpret_cast<Pair*>(pixel);
        *pair            = turned(*pair);
    }
    if (pixel < end) *pixel = turned(*pixel);
}

}  // namespace

void Inversion::set(Zone zone)
{
    const float from = std::clamp(zone.from, 0.0f, 1.0f) * Middle, to = std::clamp(zone.to, 0.0f, 1.0f) * Middle;
    _from = from * from;
    _to   = to > from ? to * to : 0.0f;
}

FAST_CODE void Inversion::draw(int top, int rows, int left, int width, uint16_t* pixels) const
{
    if (_to == 0.0f) return;
    for (int row = 0; row < rows; ++row, pixels += width) {
        // The row cuts a piece out of the outer circle, and the inner circle a piece out of that. At its widest the
        // outer circle is the round screen: nothing is lit beyond that.
        const float down = top + row + 0.5f - Middle, square = down * down;
        if (square >= _to) continue;
        const float outer = quick_root(_to - square);
        const int first   = std::max(int(Middle - outer + 0.5f), left);
        const int last    = std::min(int(Middle + outer + 0.5f), left + width);
        if (_from > square) {
            const float inner = quick_root(_from - square);
            const int from = std::clamp(int(Middle - inner + 0.5f), first, last);
            const int to   = std::clamp(int(Middle + inner + 0.5f), from, last);
            turn(pixels + (first - left), pixels + (from - left));
            turn(pixels + (to - left), pixels + (last - left));
        } else {
            turn(pixels + (first - left), pixels + (last - left));
        }
    }
}

}  // namespace eyes
