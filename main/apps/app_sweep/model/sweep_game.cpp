/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "sweep_game.h"
#include <apps/common/random.h>
#include <algorithm>
#include <cmath>

namespace model {
namespace {

constexpr float IdleSpeed     = 40.0f;  // Degrees per second.
constexpr float StartSpeed    = 110.0f;
constexpr float SpeedStep     = 6.0f;
constexpr float MaximumSpeed  = 300.0f;
constexpr float StartHalf     = 22.0f;
constexpr float HalfStep      = 0.7f;
constexpr float MinimumHalf   = 8.0f;
constexpr float NearestArc    = 70.0f;
constexpr float FarthestArc   = 300.0f;
constexpr float EarlySlack    = 1.5f;   // About half the needle width.
constexpr float LateSlackTime = 0.03f;  // Seconds, covers debounce, touch polling and frame delay.

float wrap(float degrees)
{
    degrees = std::fmod(degrees, 360.0f);
    return degrees < 0.0f ? degrees + 360.0f : degrees;
}

}  // namespace

void SweepGame::start()
{
    _state          = State::Playing;
    _score          = 0;
    _direction      = 1;
    _needle         = 270.0f;
    _speed          = StartSpeed;
    _arc_half_width = StartHalf;
    placeArc();
}

SweepGame::Event SweepGame::update(float seconds)
{
    if (_state == State::Ready) _needle = wrap(_needle + IdleSpeed * seconds);
    if (_state != State::Playing) return Event::None;

    const float step = _speed * seconds;
    _needle          = wrap(_needle + _direction * step);
    _distance -= step;
    if (_distance >= -lateLimit()) return Event::None;
    _state = State::GameOver;
    return Event::Miss;
}

SweepGame::Event SweepGame::press()
{
    if (_state != State::Playing) return Event::None;
    if (_distance > _arc_half_width + EarlySlack || _distance < -lateLimit()) {
        _state = State::GameOver;
        return Event::Miss;
    }
    ++_score;
    _direction      = -_direction;
    _speed          = std::min(MaximumSpeed, _speed + SpeedStep);
    _arc_half_width = std::max(MinimumHalf, _arc_half_width - HalfStep);
    placeArc();
    return Event::Hit;
}

void SweepGame::placeArc()
{
    _distance   = app::Random::instance().real(NearestArc, FarthestArc);
    _arc_center = wrap(_needle + _direction * _distance);
}

float SweepGame::lateLimit() const
{
    return _arc_half_width + _speed * LateSlackTime;
}

}  // namespace model
