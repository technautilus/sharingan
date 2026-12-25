/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "talk_input.h"
#include <cstdint>

namespace model {

/**
 * @brief Decides when the microphone is open: push-to-talk while held, or hands-free from one tap to the next.
 *
 * It opens on the press, before it is known which of the two it will be, so that nothing said is lost. The cue
 * vibration promises that everything said after it is heard: it waits until the computer is reading the
 * microphone, and the microphone opens as soon as the motor is quiet.
 */
class TalkSession {
public:
    static constexpr uint32_t CueMs       = 30;
    static constexpr uint32_t CueSettleMs = 55;             // Measured: by then the motor is no longer audible.
    static constexpr uint32_t TailMs      = 200;            // Keeps the end of the last word.
    static constexpr uint32_t LimitMs     = 3 * 60 * 1000;  // A stuck button must not leave the microphone open.
    static constexpr uint32_t BlockedMs   = 2000;           // Long enough to read why nothing started.

    enum class Phase : uint8_t {
        Off,
        Talking,    // Held, or just pressed.
        HandsFree,  // Open until the next press.
        Tail,       // Ending, but the microphone is still open.
        LetGo,      // Held for too long: off until released.
    };

    struct Input {
        uint32_t now    = 0;  // Milliseconds.
        TalkEvent event = TalkEvent::None;
        bool allowed    = false;  // False ends everything at once.
        bool listening  = false;  // The computer is reading the microphone.
    };
    struct Output {
        bool open  = false;  // Send the microphone; otherwise silence.
        bool start = false;  // Vibrate and realign the audio queue now. The microphone opens a little later.
    };

    // Call it every few milliseconds.
    Output update(const Input& input);

    Phase phase() const
    {
        return _phase;
    }
    // A press just started nothing, because the computer is not reading the microphone.
    bool blocked() const
    {
        return _blocked;
    }

private:
    Phase _phase           = Phase::Off;
    bool _wanted           = false;  // A press that should talk is held.
    bool _blocked          = false;
    uint32_t _press_time   = 0;
    uint32_t _start_time   = 0;
    uint32_t _end_time     = 0;
    uint32_t _blocked_time = 0;

    void handle(TalkEvent event, uint32_t now);
    void beginTail(uint32_t now);
};

}  // namespace model
