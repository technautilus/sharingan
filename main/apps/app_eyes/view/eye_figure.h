/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief The black shapes of the eye, and how they turn into those of another one.
 *
 * Every shape of the old eye becomes one of the new eye: its outline changes point by point while everything spins.
 * One shape can split into several, and several can melt into one. A change may begin in the middle of another one and
 * goes on from what is on the screen, at the speed it has.
 */
class EyeFigure {
public:
    static constexpr int MaxShapes = 36;

    struct Point {
        int16_t x, y;  // On the screen, in PointUnit.
    };

    // Turn into this eye. A direction of 1 spins clockwise, -1 the other way.
    void show(const EyeDesign& design, int direction);
    void update(float seconds);

    int count() const
    {
        return _count;
    }
    bool hole(int shape) const
    {
        return _shapes[shape].hole;
    }
    // Writes the outline of one shape, turned back by an angle: earlier in the spin.
    void outline(int shape, float back, float scale, Point* points) const;

    float speed() const  // Radians per second.
    {
        return _speed;
    }
    // From 0 to 1 while the old eye turns into the new one.
    float progress() const
    {
        return _part;
    }
    bool resting() const
    {
        return _resting;
    }

private:
    struct Pose {
        float radius, angle;
        std::array<int16_t, 2 * PointsEach> points;
    };
    struct Shape {
        Pose from, to;
        bool hole;
        bool ends;  // Another shape has taken its place when the change is over.
    };

    std::array<Shape, MaxShapes> _shapes;
    int _count    = 0;
    float _angle  = 0.0f;  // Of the whole eye. It comes to rest at 0.
    float _speed  = 0.0f;
    float _time   = 0.0f;
    float _part   = 1.0f;
    bool _resting = true;

    void freeze();
    static void align(Pose& from, const Pose& to);
};

}  // namespace eyes
