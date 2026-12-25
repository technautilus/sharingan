/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstddef>
#include <cstdint>

namespace model {

/**
 * @brief Decides which microphone samples leave the watch, independent of audio and USB drivers.
 *
 * While open, samples pass unchanged and without delay. While closed, the output is exactly zero. A short fade
 * joins the two without a click.
 */
class TalkGate {
public:
    static constexpr int SampleRate  = 48000;
    static constexpr int FadeSamples = SampleRate * 5 / 1000;

    void process(const int16_t* input, int16_t* output, std::size_t count, bool open);

    // Peak of the last processed block after the gate, 0..32768.
    int peak() const
    {
        return _peak;
    }

private:
    int _gain = 0;  // 0..FadeSamples
    int _peak = 0;
};

}  // namespace model
