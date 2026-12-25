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
 * It opens on the press, before it is known which of the two it will be, so that nothing said is lost. The start cue
 * promises that everything said after it is heard: it waits until the computer is reading the microphone, and the
 * microphone opens as soon as the cue has died away. The end cue comes when nothing is sent any more.
 */
class TalkSession {
public:
    static constexpr uint32_t OpenMs    = 165;            // From the start cue until the microphone cannot hear it.
    static constexpr uint32_t TailMs    = 200;            // Push-to-talk: keeps the end of the last word.
    static constexpr uint32_t LimitMs   = 3 * 60 * 1000;  // A stuck button must not leave the microphone open.
    static constexpr uint32_t BlockedMs = 2000;           // Long enough to read why nothing started.

    enum class Phase : uint8_t {
        Off,
        Talking,    // Held, or just pressed.
        HandsFree,  // Open until the next press.
        Tail,       // Push-to-talk is ending, but the microphone is still open.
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
        bool start = false;  // Give the start cue and realign the audio queue now. The microphone opens OpenMs later.
        bool end   = false;  // Give the end cue now. The last call already closed the microphone.
        bool pulse = false;  // The cue comes with a vibration.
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
    bool _end_due          = false;  // The end cue comes with the next call, when the output is silent.
    bool _end_pulse        = false;
    uint32_t _press_time   = 0;
    uint32_t _start_time   = 0;
    uint32_t _end_time     = 0;
    uint32_t _blocked_time = 0;

    bool advance(const Input& input);
    void handle(TalkEvent event, uint32_t now);
    bool isOn() const
    {
        return _phase == Phase::Talking || _phase == Phase::HandsFree || _phase == Phase::Tail;
    }
};

}  // namespace model
