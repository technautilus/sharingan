/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>

namespace eyes {

/**
 * @brief The dice of the eye. Every time, point and choice of its life comes from here, and all of them follow from
 * one seed: so a seed gives the same life again, which is what the tests and the films need.
 */
class Dice {
public:
    explicit Dice(uint32_t seed) : _state(seed != 0 ? seed : 1) {}

    uint32_t next()
    {
        _state ^= _state << 13, _state ^= _state >> 17, _state ^= _state << 5;
        return _state;
    }
    float between(float from, float to)
    {
        return from + (to - from) * float(next() >> 8) * (1.0f / 16777216.0f);
    }
    // Where the dice are: a seed that goes on from here.
    uint32_t state() const
    {
        return _state;
    }

private:
    uint32_t _state;
};

}  // namespace eyes
