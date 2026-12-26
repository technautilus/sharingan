/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cmath>

namespace eyes {

// A value that goes to where it should be like a weight on a spring that just does not swing.
struct Soft {
    float value = 0.0f, speed = 0.0f;
    void go(float target, float pace, float seconds)
    {
        const float gone = std::exp(-pace * seconds);
        const float off  = value - target;
        const float push = (speed + pace * off) * seconds;
        value            = target + (off + push) * gone;
        speed            = (speed - pace * push) * gone;
    }
    void set(float target)
    {
        value = target;
        speed = 0.0f;
    }
};

}  // namespace eyes
