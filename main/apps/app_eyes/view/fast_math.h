/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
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

// One over a number above zero, with twice that error.
inline float quick_inverse(float x)
{
    const float y = inverse_root(x);
    return y * y;
}

// The sine of so many whole turns, to a twentieth of its height: for light that swells and fades.
inline float rough_sine(float turns)
{
    const float x = turns - float(int(turns + (turns < 0.0f ? -0.5f : 0.5f)));  // -0.5..0.5
    return 16.0f * x * (0.5f - (x < 0.0f ? -x : x));
}

}  // namespace eyes
