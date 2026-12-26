/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief The black shapes of the eye, and how they turn into those of another one.
 *
 * A shape of the old eye becomes one of the new eye: its outline changes point by point while everything spins. One
 * shape can split into several, and several can melt into one. Other shapes come in from the rim or leave over it,
 * pressed flat against it, and with ripples the shapes go with the front. The kind of change says which.
 *
 * A change may begin in the middle of another one and goes on from what is on the screen, at the speed it has.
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

    // Turn into this eye. A direction of 1 spins clockwise, -1 the other way. A change can run backward: then it
    // undoes what it does forward. The first contours of the design are its own, the rest are guests in it.
    void show(const EyeDesign& design, int direction, const Change& change, bool backward = false, int own = 1000);
    void update(float seconds);
    // Turns the whole eye by hand, after update(). The blur follows the speed, as a finger does not move evenly from
    // one frame to the next. The next change starts from the angle and the speed.
    void turn(float angle, float speed, float seconds);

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
    // it: there are more points where it comes near the middle of the screen. Returns their number, up to MaxPolar, or 0
    // for a shape that is gone.
    int polar(int shape, float scale, Polar* points) const;

    float speed() const  // Radians per second.
    {
        return _speed + _hand_speed;
    }
    // Only of the change.
    float changeSpeed() const
    {
        return _speed;
    }
    // The angle by which this frame is blurred: about what the eye has turned since the last one, in radians.
    float moved() const
    {
        return _moved;
    }
    // The angle of the whole eye, in radians.
    float turned() const
    {
        return _angle + _hand;
    }
    // Another number whenever the outlines are not the same any more, apart from the angle of the whole eye.
    uint32_t version() const
    {
        return _version;
    }
    // The part of the way that the change has gone, 0..1.
    float way() const
    {
        return _way;
    }
    // The kind of change, as it runs now: turned round if it runs backward.
    const Change& change() const
    {
        return _change;
    }
    // More blur than the movement makes, in radians.
    float smear() const
    {
        return _smear;
    }
    // All shapes and colours are those of the new eye. Only the spin may still go on.
    bool formed() const
    {
        return !_changing || _way >= _change.formed();
    }
    // Nothing changes or turns.
    bool resting() const
    {
        return !_changing && !_turning;
    }
    bool changing() const
    {
        return _changing;
    }
    // At the beginning of a change everything turns, but the outlines are still the old ones.
    bool waiting() const
    {
        return _changing && _change.colours != Colours::Ripples && _way <= _change.begun();
    }

private:
    struct Pose {
        float radius, angle;
        std::array<int16_t, 2 * PointsEach> points;
    };
    enum class Motion : uint8_t {
        Morph,  // From one outline to the other.
        Rim,    // Between its place and the rim: with ripples the front presses it flat there, else it slides over it.
        Ride,   // On the front of the ripples, between the pupil and its place.
    };
    struct Shape {
        Pose from, to;
        bool hole;
        bool ends;   // It is gone when the change is over.
        bool bare;   // It comes from nothing or becomes nothing.
        float travel;  // Pixels that it slides out along its own direction until all of it is beyond the rim.
        bool guest;  // It belongs to the second pattern of its eye.
        Motion motion;
    };
    // Where a shape is in its motion.
    struct Now {
        float part;   // Of the way from one pose to the other.
        float push;   // Pixels that the front has pushed it out from the middle, 0 if it is in its place.
        float slide;  // Pixels that it has slid out as it is.
        float twist;  // Radians that it is turned on.
        bool gone;
    };

    std::array<Shape, MaxShapes> _shapes;
    int _count    = 0;
    float _angle  = 0.0f;  // Of the whole eye in a change. It comes to rest at 0.
    float _speed  = 0.0f;
    float _moved  = 0.0f;
    float _way    = 1.0f;
    float _steady  = 0.0f;  // The angle of a spin of one radian that began at rest: it sets the time of the change.
    float _steady_speed = 0.0f;
    float _front   = 0.0f;  // Of the ripples, in pixels from the middle.
    bool _inward   = false;  // It runs to the pupil.
    float _smear   = 0.0f;
    float _smeared = 0.0f;  // What was left of the last change when this one began.
    float _side    = 1.0f;  // Which way the change spins.
    float _damping = 1.0f;  // Of its spring: 1 would be too much to swing over.
    bool _changing = false;
    bool _turning  = false;
    float _hand       = 0.0f;  // What the finger has turned the eye since then.
    float _hand_speed = 0.0f;
    uint32_t _version = 0;
    Change _change{};

    Now now(int shape) const;
    void follow();
    void freeze();
    static void align(Pose& from, const Pose& to);
};

}  // namespace eyes
