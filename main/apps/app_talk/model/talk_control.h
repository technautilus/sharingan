/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>

namespace model {

/**
 * @brief Decides from the button when the microphone is open and when the cue vibration is given.
 *
 * The cue promises that everything said after it is heard, so it waits until the computer is reading the
 * microphone, and the microphone opens as soon as the motor is quiet.
 */
class TalkControl {
public:
    static constexpr uint32_t DebounceMs  = 10;
    static constexpr uint32_t CueMs       = 30;
    static constexpr uint32_t CueSettleMs = 55;             // Measured: by then the motor is no longer audible.
    static constexpr uint32_t TailMs      = 200;            // Keeps the end of the last word.
    static constexpr uint32_t LimitMs     = 3 * 60 * 1000;  // A stuck button must not leave the microphone open.

    enum class Phase : uint8_t {
        Off,
        Talking,  // From the cue on, while the button is held.
        Tail,     // The button is up, but the microphone is still open.
        LetGo,    // Held for too long: off until the button is released.
    };

    struct Input {
        uint32_t now   = 0;      // Milliseconds.
        bool button    = false;  // The button is down.
        bool allowed   = false;  // False ends talking at once. A button that is held must then be pressed again.
        bool listening = false;  // The computer is reading the microphone.
    };
    struct Output {
        bool open = false;  // Send the microphone; otherwise silence.
        bool cue  = false;  // Start the vibration now.
    };

    // Call it every few milliseconds.
    Output update(const Input& input);

    Phase phase() const
    {
        return _phase;
    }

private:
    Phase _phase           = Phase::Off;
    bool _raw              = false;
    bool _down             = false;
    bool _held             = false;  // The button is held and the press counts.
    uint32_t _raw_time     = 0;
    uint32_t _press_time   = 0;
    uint32_t _cue_time     = 0;
    uint32_t _release_time = 0;
};

}  // namespace model
