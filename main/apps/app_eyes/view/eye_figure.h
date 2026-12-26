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
 * @brief How one eye turns into another. All of a change follows the way the spin has gone, so that it is one movement.
 */
struct Change {
    float turn;     // Radians that the whole eye spins.
    float pace;     // Of the spin, per second: nine tenths of the way take about 4 / pace seconds.
    float morph;    // Part of the way at which the shapes have their new outlines.
    float stagger;  // 0 if all shapes change together, up to 1 if they change one after the other.
    float shutter;  // Part of a frame in which the movement is blurred.
    float spread;   // Part of the way at which the new colours have reached the rim.
};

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

    struct Polar {
        int16_t angle;     // Clockwise from the right, FullTurn for once around.
        int16_t distance;  // From the middle of the screen, in PointUnit.
    };
    static constexpr int FullTurn    = 16384;
    static constexpr int PolarPieces = 8;  // Of one edge, at most.
    static constexpr int MaxPolar    = PointsEach * PolarPieces;

    // Turn into this eye. A direction of 1 spins clockwise, -1 the other way.
    void show(const EyeDesign& design, int direction, const Change& change);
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
    // The same outline by angle and distance, where it is now. Straight lines between the points are near enough to
    // it: there are more points where it comes near the middle of the screen. Returns their number, up to MaxPolar.
    int polar(int shape, float scale, Polar* points) const;

    float speed() const  // Radians per second.
    {
        return _speed;
    }
    // The angle that the last update has turned the eye, in radians.
    float moved() const
    {
        return _moved;
    }
    // The part of the way that the spin has gone, 0..1.
    float way() const
    {
        return _way;
    }
    const Change& change() const
    {
        return _change;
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
    float _moved  = 0.0f;
    float _way    = 1.0f;
    bool _resting = true;
    Change _change{};

    // How far a shape has changed, 0..1.
    float part(int shape) const;
    void freeze();
    static void align(Pose& from, const Pose& to);
};

}  // namespace eyes
