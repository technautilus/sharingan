/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_gate.h"
#include <algorithm>
#include <cstdlib>

namespace model {

void TalkGate::process(const int16_t* input, int16_t* output, std::size_t count, bool open)
{
    _peak = 0;
    for (std::size_t i = 0; i < count; ++i) {
        _gain     = open ? std::min(_gain + 1, FadeSamples) : std::max(_gain - 1, 0);
        output[i] = static_cast<int16_t>(input[i] * _gain / FadeSamples);
        _peak     = std::max(_peak, std::abs(static_cast<int>(output[i])));
    }
}

}  // namespace model
