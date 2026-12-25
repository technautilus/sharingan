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
 * @brief Decides when the microphone is open: push-to-talk during a hold, or hands-free from one tap to the next.
 *
 * It learns of a press only when TalkInput has decided what it is. Until then, everything stays as it was.
 *
 * Both begin with the start cue. It promises that everything said after it is heard: it waits until the computer is
 * reading the microphone, and the microphone opens as soon as the cue has died away. If the microphone is open
 * already, it closes for that time. The end cue comes when nothing is sent any more.
 */
class TalkSession {
public:
    static constexpr uint32_t OpenMs    = 165;            // From the start cue until the microphone cannot hear it.
    static constexpr uint32_t TailMs    = 200;            // Push-to-talk: keeps the end of the last word.
    static constexpr uint32_t LimitMs   = 3 * 60 * 1000;  // A stuck button must not leave the microphone open.
    static constexpr uint32_t BlockedMs = 2000;           // Long enough to read why nothing started.

    enum class Phase : uint8_t {
        Off,
        Talking,    // Push-to-talk, held.
        HandsFree,  // Open until the next tap.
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
        bool start = false;  // Give the start cue now. The microphone opens OpenMs later.
        bool align = false;  // Realign the audio queue now. It holds nothing but silence.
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
    bool _held             = false;
    bool _blocked          = false;
    bool _end_due          = false;  // The end cue comes with the next call, when the output is silent.
    bool _end_pulse        = false;
    bool _start_due        = false;  // The same for the start cue, if the microphone was open.
    uint32_t _press_time   = 0;      // When the hold began.
    uint32_t _start_time   = 0;
    uint32_t _end_time     = 0;
    uint32_t _blocked_time = 0;

    void advance(const Input& input);
    void handle(TalkEvent event, uint32_t now);
    bool isOn() const
    {
        return _phase == Phase::Talking || _phase == Phase::HandsFree || _phase == Phase::Tail;
    }
};

}  // namespace model
