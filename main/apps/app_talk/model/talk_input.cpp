/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_input.h"
#include <algorithm>

namespace model {

bool TalkInput::Contact::update(bool now_down, uint32_t now, uint32_t press_ms, uint32_t release_ms)
{
    const bool was_down = down;
    if (now_down != raw) {
        raw     = now_down;
        changed = now;
    }
    if (now - changed >= (raw ? press_ms : release_ms)) down = raw;
    if (!raw && !down) spent = false;
    if (!down || was_down) return false;
    since = changed;
    return true;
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
    const std::array<bool, SourceCount> down = {raw.yellow, raw.blue, raw.touch};
    for (int source = 0; source < SourceCount; ++source) {
        auto& contact = _contacts[source];
        if (!contact.update(down[source], raw.now, ButtonDebounceMs,
                            source == Touch ? TouchReleaseMs : ButtonDebounceMs))
            continue;
        const bool too_soon = source == Touch && _touched && contact.since - _touch_end < TouchCooldownMs;
        contact.quiet       = too_soon || (_press != NoSource && _contacts[_press].covers(contact.since));
    }

    if (!_contacts[Yellow].down || !_contacts[Blue].down) {
        _both = false;
        return updatePress(raw.now);
    }
    if (!_both) {
        _both      = true;
        _left      = false;
        _both_time = raw.now;
        reset();
        return TalkEvent::Cancel;
    }
    if (_left || raw.now - _both_time < LeaveMs) return TalkEvent::None;
    _left = true;
    return TalkEvent::Leave;
}

TalkEvent TalkInput::updatePress(uint32_t now)
{
    if (_press != NoSource) {
        auto& contact = _contacts[_press];
        if (hasEnded()) {
            if (_press == Touch) {
                _touched   = true;
                _touch_end = contact.changed;
            }
            contact.spent = contact.down;
            _press        = NoSource;
            if (_held) dropOverlapping(contact);
            return _held ? TalkEvent::HoldEnd : TalkEvent::Tap;
        }
        if (_held || !canHold(contact, now)) return TalkEvent::None;
        _held = true;
        return TalkEvent::Hold;
    }

    for (int source = 0; source < SourceCount; ++source) {
        const auto& contact = _contacts[source];
        if (!contact.down || contact.spent || (contact.quiet && !canHold(contact, now))) continue;
        _press = static_cast<Source>(source);
        _held  = contact.quiet;
        return _held ? TalkEvent::Hold : TalkEvent::None;
    }
    return TalkEvent::None;
}

bool TalkInput::canHold(const Contact& contact, uint32_t now) const
{
    // The second button may have gone down just now, and cancels in a moment.
    const bool both = _contacts[Yellow].raw && _contacts[Blue].raw;
    return contact.isHold(now) && !both;
}

bool TalkInput::hasEnded() const
{
    const auto& press = _contacts[_press];
    if (!press.down) return true;
    // A shaking finger may come back, unless something else has gone down since.
    return !press.raw && std::ranges::any_of(_contacts, [&press](const Contact& contact) {
        return &contact != &press && contact.down && !contact.spent && !contact.quiet;
    });
}

void TalkInput::dropOverlapping(const Contact& press)
{
    for (auto& contact : _contacts) {
        if (&contact == &press) continue;
        const bool just_down = contact.raw && !contact.down && press.covers(contact.changed);
        if (just_down || (contact.down && contact.quiet)) contact.spent = true;
    }
}

void TalkInput::reset()
{
    _press = NoSource;
    for (auto& contact : _contacts) contact.spent = true;
}

bool TalkInput::pressing() const
{
    if (_press != NoSource && _held) return false;
    return std::ranges::any_of(_contacts, [](const Contact& contact) { return contact.down && !contact.spent; });
}

bool TalkInput::active() const
{
    return std::ranges::any_of(_contacts, [](const Contact& contact) { return contact.down || contact.raw; });
}

}  // namespace model
