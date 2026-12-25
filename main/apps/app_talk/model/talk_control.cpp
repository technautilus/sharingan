/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_control.h"

namespace model {

TalkControl::Output TalkControl::update(const Input& input)
{
    const uint32_t now = input.now;
    if (input.button != _raw) {
        _raw      = input.button;
        _raw_time = now;
    }
    const bool was_down = _down;
    if (now - _raw_time >= DebounceMs) _down = _raw;

    if (_down && !was_down) {
        _held       = true;
        _press_time = now;
    }
    if (!_down) {
        _held = false;
        if (_phase == Phase::LetGo) _phase = Phase::Off;
    }
    if (!input.allowed) _held = false;
    if (_held && now - _press_time >= LimitMs) {
        _held  = false;
        _phase = Phase::LetGo;
    }

    Output output;
    if (_phase != Phase::LetGo) {
        if (!input.allowed || !input.listening) {
            _phase = Phase::Off;
        } else if (_held) {
            // Pressing again during the tail just continues.
            if (_phase == Phase::Off) {
                output.cue = true;
                _cue_time  = now;
            }
            _phase = Phase::Talking;
        } else if (_phase == Phase::Talking) {
            _phase        = Phase::Tail;
            _release_time = now;
        } else if (_phase == Phase::Tail && now - _release_time >= TailMs) {
            _phase = Phase::Off;
        }
    }
    output.open = (_phase == Phase::Talking || _phase == Phase::Tail) && now - _cue_time >= CueMs + CueSettleMs;
    return output;
}

}  // namespace model
