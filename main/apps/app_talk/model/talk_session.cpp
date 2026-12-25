/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_session.h"

namespace model {

TalkSession::Output TalkSession::update(const Input& input)
{
    const uint32_t now = input.now;
    if (!input.allowed) {
        _phase   = Phase::Off;
        _wanted  = false;
        _blocked = false;
        return {};
    }

    handle(input.event, now);
    if (_wanted && now - _press_time >= LimitMs) {
        _wanted = false;
        if (_phase == Phase::Talking) _phase = Phase::LetGo;
    }

    Output output;
    if (!input.listening) {
        if (_phase != Phase::LetGo) _phase = Phase::Off;
        if (_wanted) {
            _blocked      = true;
            _blocked_time = now;
        } else if (now - _blocked_time >= BlockedMs) {
            _blocked = false;
        }
        return output;
    }

    _blocked = false;
    if (_wanted) {
        // Pressing again during the tail just continues.
        if (_phase == Phase::Off) {
            output.start = true;
            _start_time  = now;
        }
        _phase = Phase::Talking;
    } else if (_phase == Phase::Tail && now - _end_time >= TailMs) {
        _phase = Phase::Off;
    }
    const bool on = _phase == Phase::Talking || _phase == Phase::HandsFree || _phase == Phase::Tail;
    output.open   = on && now - _start_time >= CueMs + CueSettleMs;
    return output;
}

void TalkSession::handle(TalkEvent event, uint32_t now)
{
    switch (event) {
        case TalkEvent::None:
            break;
        case TalkEvent::Press:
            if (_phase == Phase::HandsFree) {
                // This press only closes. Holding it must not start talking again.
                beginTail(now);
            } else {
                _wanted     = true;
                _press_time = now;
            }
            break;
        case TalkEvent::Tap:
            _wanted = false;
            if (_phase == Phase::Talking) _phase = Phase::HandsFree;
            break;
        case TalkEvent::HoldEnd:
            _wanted = false;
            if (_phase == Phase::Talking) beginTail(now);
            if (_phase == Phase::LetGo) _phase = Phase::Off;
            break;
        case TalkEvent::Cancel:
        case TalkEvent::Leave:
            _wanted = false;
            _phase  = Phase::Off;
            break;
    }
}

void TalkSession::beginTail(uint32_t now)
{
    _phase    = Phase::Tail;
    _end_time = now;
}

}  // namespace model
