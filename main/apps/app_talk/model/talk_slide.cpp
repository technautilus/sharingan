/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "talk_slide.h"
#include <algorithm>
#include <cmath>

namespace model {

namespace {

constexpr float SettleMs        = 400.0f;  // The start follows a resting finger with this time constant.
constexpr float SlackMs         = 90.0f;   // The same for the picture, after a slide that took too long.
constexpr int JumpPx            = 80;      // Between two reports. No finger is that fast, so it is another one.
constexpr int SamePlacePx       = 25;
constexpr uint32_t SameFingerMs = 400;  // A resting finger that comes back this soon is not a new one.
constexpr uint32_t SpeedMs      = 60;   // The speed of a flick is measured over this time,
constexpr uint32_t SpeedMinMs   = 10;   // or over less, but not less than this.

}  // namespace

bool TalkSlide::isOnGlass(int x, int y)
{
    constexpr int Center = 233;
    constexpr int Radius = 225;  // Leaves out the rim.
    const int dx         = x - Center;
    const int dy         = y - Center;
    return dx * dx + dy * dy <= Radius * Radius;
}

TalkEvent TalkSlide::update(const Raw& raw, bool enabled)
{
    if (!_started) _now = _seen = raw.now;
    _started          = true;
    const uint32_t dt = raw.now - _now;
    _now              = raw.now;
    if (_hints && _now - _hints_at >= HintMs) _hints = false;

    // A finger that has come over the glass may slide off it.
    if (raw.touch && (_down || isOnGlass(raw.x, raw.y))) return follow(raw.x, raw.y, dt, enabled);
    return lose();
}

TalkEvent TalkSlide::follow(int x, int y, uint32_t dtMs, bool enabled)
{
    const bool near = std::abs(x - _x) <= SamePlacePx && std::abs(y - _y) <= SamePlacePx;
    const bool jump = std::abs(x - _x) > JumpPx || std::abs(y - _y) > JumpPx;
    if (!_down) {
        const bool same = near && _now - _seen < SameFingerMs && _seen - _came >= HintMs;
        _down           = true;
        _spent          = false;
        if (!same) {
            _came = _now;
            showHints();
        }
        anchor(y);
    } else if (jump || !enabled) {
        anchor(y);
    }
    _raw  = true;
    _seen = _now;
    _x    = x;
    _y    = y;
    if (_holding || _spent || !enabled) {
        _follows = false;
        _lift    = 0.0f;
        return TalkEvent::None;
    }

    _track_head         = (_track_head + _track.size() - 1) % _track.size();
    _track[_track_head] = {_now, y};
    _track_count        = std::min(_track_count + 1, _track.size());

    if (std::fabs(_origin - y) <= StillPx) {
        _origin += (y - _origin) * std::min(1.0f, dtMs / SettleMs);
        _still = _now;
    } else if (_now - _still > SlideMs) {
        _slack += _origin - y;
        _origin = y;
        _still  = _now;
    }
    _slack *= std::exp(-float(dtMs) / SlackMs);

    const float way = _origin - y;
    _follows        = true;
    _lift           = std::clamp((way + _slack) / TravelPx, -1.0f, 1.0f);
    if (std::fabs(way) >= HintPart * TravelPx) showHints();
    if (std::fabs(way) < TravelPx - SnapPx) return TalkEvent::None;

    _spent   = true;
    _holding = way > 0.0f;
    _follows = false;
    _hints   = false;
    _lift    = 0.0f;
    return _holding ? TalkEvent::Hold : TalkEvent::Tap;
}

// The panel does not report the finger.
TalkEvent TalkSlide::lose()
{
    const bool flicked = _raw && _follows && _y - _origin >= FlickPart * TravelPx && speed() >= FlickSpeed;
    _raw               = false;
    _follows           = false;
    _lift              = 0.0f;
    _slack             = 0.0f;
    if (flicked) {
        _spent = true;
        _hints = false;
        return TalkEvent::Tap;
    }
    if (!_down || _now - _seen < ReleaseMs) return TalkEvent::None;
    _down          = false;
    const bool end = _holding;
    _holding       = false;
    return end ? TalkEvent::HoldEnd : TalkEvent::None;
}

void TalkSlide::reset()
{
    _down    = true;
    _spent   = true;
    _seen    = _now;
    _holding = false;
    _follows = false;
    _hints   = false;
    _lift    = 0.0f;
}

void TalkSlide::anchor(int y)
{
    _origin      = y;
    _still       = _now;
    _slack       = 0.0f;
    _track_count = 0;
}

void TalkSlide::showHints()
{
    _hints    = true;
    _hints_at = _now;
}

// Downwards, in pixels per millisecond.
float TalkSlide::speed() const
{
    if (_track_count == 0) return 0.0f;
    const Sample& last = _track[_track_head];
    Sample first       = last;
    for (std::size_t i = 1; i < _track_count; ++i) {
        const Sample& sample = _track[(_track_head + i) % _track.size()];
        if (last.time - sample.time > SpeedMs) break;
        first = sample;
    }
    const uint32_t ms = last.time - first.time;
    return ms < SpeedMinMs ? 0.0f : float(last.y - first.y) / ms;
}

}  // namespace model
