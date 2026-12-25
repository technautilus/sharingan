/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace model {

/**
 * @brief Rules of the Sweep timing game, independent of display and input.
 *
 * Angles are in degrees, clockwise, with 0 at 3 o'clock.
 */
class SweepGame {
public:
    enum class State { Ready, Playing, GameOver };
    enum class Event { None, Hit, Miss };

    void start();
    Event update(float seconds);
    Event press();

    State state() const
    {
        return _state;
    }
    int score() const
    {
        return _score;
    }
    float needle() const
    {
        return _needle;
    }
    float arcCenter() const
    {
        return _arc_center;
    }
    float arcHalfWidth() const
    {
        return _arc_half_width;
    }
    float speed() const
    {
        return _speed;
    }
    // Degrees left until the needle reaches the arc center, negative once past it.
    float distance() const
    {
        return _distance;
    }

private:
    State _state          = State::Ready;
    int _score            = 0;
    int _direction        = 1;
    float _needle         = 270.0f;
    float _speed          = 0.0f;
    float _arc_center     = 0.0f;
    float _arc_half_width = 0.0f;
    float _distance       = 0.0f;

    void placeArc();
    float lateLimit() const;
};

}  // namespace model
