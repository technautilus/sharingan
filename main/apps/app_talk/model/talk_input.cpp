/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_input.h"
#include <algorithm>

namespace model {

void TalkInput::Contact::update(bool now_down, uint32_t now, uint32_t press_ms, uint32_t release_ms)
{
    if (now_down != raw) {
        raw     = now_down;
        changed = now;
    }
    if (now - changed >= (raw ? press_ms : release_ms)) down = raw;
}

bool TalkInput::isOnGlass(int x, int y)
{
    constexpr int Center = 233;
    constexpr int Radius = 225;  // Leaves out the rim.
    const int dx         = x - Center;
    const int dy         = y - Center;
    return dx * dx + dy * dy <= Radius * Radius;
}

TalkEvent TalkInput::update(const Raw& raw)
{
    _contacts[Yellow].update(raw.yellow, raw.now, ButtonDebounceMs, ButtonDebounceMs);
    _contacts[Blue].update(raw.blue, raw.now, ButtonDebounceMs, ButtonDebounceMs);
    _contacts[Touch].update(raw.touch, raw.now, ButtonDebounceMs, TouchReleaseMs);

    if (!_contacts[Yellow].down || !_contacts[Blue].down) {
        _both = false;
        return updatePress();
    }
    if (!_both) {
        _both              = true;
        _left              = false;
        _both_time         = raw.now;
        const bool pressed = _stage == Stage::Pressed;
        reset();
        return pressed ? TalkEvent::Cancel : TalkEvent::None;
    }
    if (_left || raw.now - _both_time < LeaveMs) return TalkEvent::None;
    _left = true;
    return TalkEvent::Leave;
}

TalkEvent TalkInput::updatePress()
{
    if (_stage == Stage::WaitForRelease) {
        if (!active()) _stage = Stage::Idle;
        return TalkEvent::None;
    }

    if (_stage == Stage::Idle) {
        const auto contact = std::ranges::find_if(_contacts, &Contact::down);
        if (contact == _contacts.end()) return TalkEvent::None;
        _source     = static_cast<Source>(contact - _contacts.begin());
        _press_time = contact->changed;
        if (_source == Touch && _touched && _press_time - _touch_end < TouchCooldownMs) {
            _stage = Stage::WaitForRelease;
            return TalkEvent::None;
        }
        _stage = Stage::Pressed;
        return TalkEvent::Press;
    }

    const auto& contact = _contacts[_source];
    if (contact.down) return TalkEvent::None;
    if (_source == Touch) {
        _touched   = true;
        _touch_end = contact.changed;
    }
    _stage = Stage::WaitForRelease;
    return contact.changed - _press_time < TapMs ? TalkEvent::Tap : TalkEvent::HoldEnd;
}

void TalkInput::reset()
{
    _stage = Stage::WaitForRelease;
}

bool TalkInput::active() const
{
    return std::ranges::any_of(_contacts, [](const Contact& contact) { return contact.down || contact.raw; });
}

}  // namespace model
