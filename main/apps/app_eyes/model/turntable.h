/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "feel.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace eyes {

/**
 * @brief The finger on the glass: a tap, or a hand on a heavy wheel around the middle of the screen.
 *
 * The wheel goes exactly as far as the finger, by its angle around the middle. Let go, it runs on with the speed that
 * the finger had, and slows down to a stop. A finger on a running wheel stops it at once.
 */
class Turntable {
public:
    static constexpr float TopSpeed  = feel::TopSpeed;
    static constexpr float CatchTime = 0.03f;  // Seconds to catch up with the finger after the first few pixels.

    static constexpr int ShakePx           = 3;    // A resting finger moves so far by itself.
    static constexpr int TapPx             = 12;   // A tap may move so far, and last so long.
    static constexpr uint32_t TapMs        = 450;
    static constexpr uint32_t SpeedMs      = 90;   // The speed of the finger is that of its last way in this time.
    static constexpr uint32_t FlickMs      = 400;  // A longer touch takes the speed out of the wheel for good.
    static constexpr uint32_t LostMs       = 60;   // The panel loses a finger for a moment: it is still the same one.
    static constexpr float MiddlePx        = 60;   // Nearer to the middle the wheel turns less than the angle.
    static constexpr int Middle            = 233;

    // Once for a frame, before advance(). True for a tap, at the moment the finger lifts.
    bool touch(bool down, int x, int y, uint32_t now)
    {
        if (!down) {
            _ready = true;
            if (!_down) return false;
            _down    = false;
            _up_time = now;
            return release(now);
        }
        if (!_ready) return false;
        if (_down) {
            follow(x, y, now);
        } else if (_known && now - _up_time < LostMs) {
            // The run in between stands for the way that was not seen.
            _down   = true;
            _x      = x;
            _y      = y;
            _speed  = 0.0f;
            _count  = 0;
            _tapped = true;
            sample(now);
        } else {
            begin(x, y, now);
        }
        return false;
    }

    // A finger that is on the glass now does nothing until it lifts.
    void ignore()
    {
        _ready = _down = _known = false;
        _behind = 0.0f;
    }

    // The angle that the wheel turns in this time, clockwise.
    float advance(float seconds)
    {
        // What the finger is ahead closes fast, but not in one step.
        float turned = _behind;
        if (_catching) {
            turned *= std::min(1.0f - std::exp(-seconds / CatchTime), 1.0f);
            if (std::fabs(_behind - turned) < 0.002f) turned = _behind, _catching = false;
        }
        if (_down && !_follows) turned = 0.0f;
        _behind -= turned;

        if (!_down && _speed != 0.0f) {
            // Both kinds of friction, exact for a step of any length, so that the way does not depend on the frames.
            const float before = std::fabs(_speed);
            const float limit  = feel::Drag * feel::RunTime;
            const float end    = feel::RunTime * std::log((before + limit) / limit);  // The time until it stops.
            const float time   = std::min(seconds, end);
            const float part   = 1.0f - std::exp(-time / feel::RunTime);
            const float way    = (before + limit) * feel::RunTime * part - limit * time;
            turned += std::copysign(way, _speed);
            _speed = time >= end ? 0.0f : std::copysign(before - (before + limit) * part, _speed);
        }
        return turned;
    }

    // Of the wheel, or of the finger that holds it. Clockwise is positive.
    float speed() const
    {
        return _down ? (_follows ? fingerSpeed() : 0.0f) : _speed;
    }
    bool still() const
    {
        return _speed == 0.0f && _behind == 0.0f && !(_down && _follows);
    }
    // Something else goes on with the speed of the wheel.
    float take()
    {
        const float speed = this->speed();
        _speed = _carried = 0.0f;
        return speed;
    }

private:
    struct Sample {
        uint32_t time;
        float angle;
    };
    static constexpr int MaxSamples = 16;

    bool _ready    = false;  // A finger that is there when the app opens must be lifted first.
    bool _down     = false;
    bool _known    = false;  // The last finger was a real one.
    bool _tapped   = false;  // This touch cannot be a tap any more.
    bool _follows  = false;  // The wheel goes with the finger.
    bool _catching = false;
    int _x = 0, _y = 0, _first_x = 0, _first_y = 0;
    uint32_t _down_time = 0, _up_time = 0;
    float _way     = 0.0f;  // The angle of the finger since it came.
    float _behind  = 0.0f;  // Of it, what the wheel has not done yet.
    float _speed   = 0.0f;  // Of the free wheel.
    float _carried = 0.0f;  // That it had when the finger came.
    std::array<Sample, MaxSamples> _samples{};
    int _count = 0;

    void begin(int x, int y, uint32_t now)
    {
        // The touch panel is square and also reports a hand at the corners outside the round glass.
        const int dx = x - Middle, dy = y - Middle;
        if (dx * dx + dy * dy > Middle * Middle) {
            ignore();
            return;
        }
        _down = _known = true;
        // A hand on a running wheel is no tap.
        _tapped   = _speed != 0.0f;
        _carried  = _speed;
        _speed    = 0.0f;
        _follows  = false;
        _catching = false;
        _x = _first_x = x;
        _y = _first_y = y;
        _down_time    = now;
        _way = _behind = 0.0f;
        _count         = 0;
        sample(now);
    }

    void follow(int x, int y, uint32_t now)
    {
        const float turned = angle(_x, _y, x, y);
        _x                 = x;
        _y                 = y;
        _way += turned;
        _behind += turned;
        sample(now);
        const int dx = x - _first_x, dy = y - _first_y;
        const int square = dx * dx + dy * dy;
        if (!_follows && square > ShakePx * ShakePx) _follows = _catching = true;
        if (square > TapPx * TapPx) _tapped = true;
    }

    bool release(uint32_t now)
    {
        if (!_tapped && now - _down_time <= TapMs) {
            // The little that the wheel went with it goes back.
            _behind   = _behind - _way;
            _catching = true;
            _tapped   = true;
            if (!_follows) _behind = 0.0f;
            return true;
        }
        if (!_follows) {
            _behind = 0.0f;
            return false;
        }
        float speed = fingerSpeed();
        if (std::fabs(speed) < feel::LeastRun) return false;
        if (speed * _carried > 0.0f && now - _down_time < FlickMs) speed += _carried * feel::Momentum;
        _speed = std::clamp(speed, -TopSpeed, TopSpeed);
        return false;
    }

    void sample(uint32_t now)
    {
        if (_count == MaxSamples) {
            std::copy(_samples.begin() + 1, _samples.end(), _samples.begin());
            --_count;
        }
        _samples[_count++] = {now, _way};
    }

    // The slope of the straight line that fits the last samples best: one bad sample does little harm.
    float fingerSpeed() const
    {
        int first = _count;
        while (first > 0 && _samples[_count - 1].time - _samples[first - 1].time <= SpeedMs) --first;
        const int count = _count - first;
        if (count < 2) return 0.0f;
        float time = 0.0f, way = 0.0f;
        for (int i = first; i < _count; ++i) {
            time += float(_samples[i].time - _samples[first].time);
            way += _samples[i].angle;
        }
        time /= count;
        way /= count;
        float above = 0.0f, below = 0.0f;
        for (int i = first; i < _count; ++i) {
            const float t = float(_samples[i].time - _samples[first].time) - time;
            above += t * (_samples[i].angle - way);
            below += t * t;
        }
        if (below < 1.0f) return 0.0f;
        return std::clamp(above / below * 1000.0f, -TopSpeed, TopSpeed);
    }

    // The angle of a way around the middle. Near the middle a small way is a large angle: there it counts as if it
    // were further out, and less the nearer it is, so that a slide through the middle does not throw the wheel round.
    static float angle(int x0, int y0, int x1, int y1)
    {
        const float dx = float(x1 - x0), dy = float(y1 - y0);
        const int steps = int(std::max(std::fabs(dx), std::fabs(dy))) / 6 + 1;
        float sum       = 0.0f;
        for (int i = 0; i < steps; ++i) {
            const float t = (i + 0.5f) / steps;
            const float x = x0 - Middle + dx * t, y = y0 - Middle + dy * t;
            sum += (x * dy - y * dx) / steps / std::max(x * x + y * y, MiddlePx * MiddlePx);
        }
        return sum;
    }
};

}  // namespace eyes
