/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_session.h"

namespace model {

TalkSession::Output TalkSession::update(const Input& input)
{
    Output output{.end = _end_due, .pulse = _end_due && _end_pulse};
    _end_due = false;

    const Phase before = _phase;
    const bool was_on  = isOn();
    if (advance(input)) {
        output = {.start = true, .align = true, .pulse = true};
    } else if (_start_due && isOn()) {
        output = {.start = true, .pulse = true};
    }
    // A hold takes over: the microphone closes now, and the cue follows with the next call.
    _start_due = before == Phase::HandsFree && _phase == Phase::Talking;
    if (output.start || _start_due) _start_time = input.now;
    if (was_on && !isOn()) {
        _end_due   = true;
        _end_pulse = before == Phase::HandsFree;
    }
    output.open = isOn() && input.now - _start_time >= OpenMs;
    return output;
}

// Returns true when talking starts.
bool TalkSession::advance(const Input& input)
{
    const uint32_t now = input.now;
    if (!input.allowed) {
        _phase   = Phase::Off;
        _wanted  = false;
        _blocked = false;
        return false;
    }

    handle(input.event, now);
    if (_wanted && now - _press_time >= LimitMs) {
        _wanted = false;
        if (_phase == Phase::Talking) _phase = Phase::LetGo;
    }

    if (!input.listening) {
        if (_phase != Phase::LetGo) _phase = Phase::Off;
        if (_wanted) {
            _blocked      = true;
            _blocked_time = now;
        } else if (now - _blocked_time >= BlockedMs) {
            _blocked = false;
        }
        return false;
    }

    _blocked = false;
    if (_wanted) {
        // Pressing again during the tail just continues.
        const bool starts = _phase == Phase::Off;
        _phase            = Phase::Talking;
        return starts;
    }
    if (_phase == Phase::Tail && now - _end_time >= TailMs) _phase = Phase::Off;
    return false;
}

void TalkSession::handle(TalkEvent event, uint32_t now)
{
    if (event != TalkEvent::None) _pressed = event == TalkEvent::Press && _phase == Phase::HandsFree;

    switch (event) {
        case TalkEvent::None:
            break;
        case TalkEvent::Press:
            // In hands-free mode, only a tap or a hold changes something.
            if (_phase == Phase::HandsFree) break;
            _wanted     = true;
            _press_time = now;
            break;
        case TalkEvent::Tap:
            _wanted = false;
            if (_phase == Phase::Talking) {
                _phase = Phase::HandsFree;
            } else if (_phase == Phase::HandsFree) {
                _phase = Phase::Off;
            }
            break;
        case TalkEvent::Hold:
            if (_wanted) break;
            _wanted     = true;
            _press_time = now - TalkInput::TapMs;
            break;
        case TalkEvent::HoldEnd:
            _wanted = false;
            if (_phase == Phase::Talking) {
                _phase    = Phase::Tail;
                _end_time = now;
            } else if (_phase == Phase::LetGo) {
                _phase = Phase::Off;
            }
            break;
        case TalkEvent::Cancel:
        case TalkEvent::Leave:
            _wanted = false;
            _phase  = Phase::Off;
            break;
    }
}

}  // namespace model
