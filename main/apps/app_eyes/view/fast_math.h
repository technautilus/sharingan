/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <bit>
#include <cstdint>

namespace eyes {

// One over the square root, to a few millionths. The processor of the watch multiplies fractions fast, but it has to
// call a slow function to divide them or to take a root.
inline float inverse_root(float x)
{
    float y = std::bit_cast<float>(0x5F375A86u - (std::bit_cast<uint32_t>(x) >> 1));
    y       = y * (1.5f - 0.5f * x * y * y);
    return y * (1.5f - 0.5f * x * y * y);
}

// The square root of a number above zero, with the same error.
inline float quick_root(float x)
{
    return x * inverse_root(x);
}

}  // namespace eyes
