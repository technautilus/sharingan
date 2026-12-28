/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include "../kinds/change.h"
#include "../model/eye_design.h"
#include "../model/feel.h"
#include "fast_memory.h"
#include "pupil.h"
#include EYES_FILE(../../effects, effects)
#include <algorithm>
#include <array>
#include <cstdint>
#include <numbers>
#include <optional>
#include <span>
#include <type_traits>

namespace eyes {

/**
 * @brief The shapes of the eye, and how the black ones turn into those of another one, while those with an ink come and
 * go.
 *
 * A shape of the old eye becomes one of the new eye: its outline changes point by point while everything spins. One
 * shape can split into several, and several can melt into one. With ripples the shapes go with the front, pressed flat
 * against the rim. And when a second pattern joins the first one, its shapes come in over the rim or leave over it,
 * while the others stay as they are and only turn. The kind of change says which.
 *
 * A change may begin in the middle of another one and goes on from what is on the screen, at the speed it has.
 */
class EyeFigure : std::conditional_t<Effects::Widens, PupilNow, NoneNow> {
public:
    static constexpr int MaxShapes = 36;
    static constexpr int MaxInks   = 2 * MostInks;  // Those of the old eye go while those of the new one come.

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
    // For guests to come or leave, holds() must be true for its own ones.
    void show(const EyeDesign& design, int direction, const Change& change, bool backward = false, int own = 1000);
    // Shows this eye from one picture to the next, turned by hand by this angle: only at rest, and while the lids are
    // shut. Inline, as only a build with signs calls it.
    void put(const EyeDesign& design, float hand, int own = 1000)
    {
        _count    = 0;
        _ink_count = 0;
        for (const Ink& ink : design.inks.first(std::min(design.inks.size(), std::size_t(MostInks)))) {
            (*_inks)[_ink_count] = {ink, reach_of(design, _ink_count + 1), 1.0f, 1.0f, _ink_count + 1};
            ++_ink_count;
        }
        const auto lay = [&](const Contour& contour, bool guest, bool still) {
            for (int k = 0; k < contour.repeat && _count < MaxShapes; ++k) {
                Shape& shape    = _shapes[_count++];
                shape           = {};
                shape.to.radius = contour.radius;
                shape.to.angle  = contour.angle + 2.0f * std::numbers::pi_v<float> * k / contour.repeat;
                std::copy_n(contour.points, 2 * PointsEach, shape.to.points.begin());
                mark(shape.to, contour);
                shape.from  = shape.to;
                shape.hole  = contour.hole;
                shape.guest = guest;
                shape.ink   = contour.ink <= _ink_count ? contour.ink : 0;
                shape.still = still;
                shape.order = order_of(k, contour.repeat);
            }
        };
        int index = 0;
        for (const Contour& contour : design.contours) lay(contour, index++ >= own, false);
        for (const Contour& contour : design.lights) lay(contour, false, true);
        _hand = hand;
        ++_version;
    }
    // This pattern is on the screen as it is, turned as a whole by any angle. There may be more shapes.
    bool holds(std::span<const Contour> pattern) const
    {
        return landing(pattern, 1, 0.0f).has_value();
    }
    // Ends the spin where it is: before show(), if the new eye does not turn.
    void halt()
    {
        _speed = _hand_speed = 0.0f;
    }
    void update(float seconds);
    // Turns the whole eye by hand, after update(). The blur follows the speed, as a finger does not move evenly from
    // one frame to the next. The next change starts from the angle and the speed.
    void turn(float angle, float speed, float seconds);
    // Narrows the pupil or opens it, as Pose::pupil says: once for each picture, after update(). Only a build with an effect
    // that does so may call it. An eye without a shape that is its pupil stays as it is.
    template <typename Its = PupilNow>
    void open(float opens)
    {
        Its& now = *this;
        now.moves = opens != now.opens && std::any_of(_shapes.begin(), _shapes.begin() + _count, [](const auto& shape) {
            return shape.from.share > 0.0f || shape.to.share > 0.0f;
        });
        now.opens = opens;
        if (now.moves) ++_version, ++_shown;
    }

    int count() const
    {
        return _count;
    }
    bool hole(int shape) const
    {
        return _shapes[shape].hole;
    }
    // It is a light of its eye: what turns the pattern does not turn it.
    bool still(int shape) const
    {
        return _shapes[shape].still;
    }
    // The inks that are on the screen now. A shape has the place of its own, counted from 1, or 0 if it is black.
    int inks() const
    {
        return _ink_count;
    }
    int ink(int shape) const
    {
        return _shapes[shape].ink;
    }
    Rgb colour(int ink) const
    {
        return said(ink).colour;
    }
    const Ink& said(int ink) const
    {
        return (*_inks)[ink - 1].ink;
    }
    // Its place in the inks of its own eye, counted from 1: an effect names it by that.
    int number(int ink) const
    {
        return (*_inks)[ink - 1].number;
    }
    // How much of it is there now, 0..1.
    float there(int ink) const
    {
        return shown(ink - 1);
    }
    // Which of its repeats a shape is, from 0, the first, to 255, the last: in this order they light up.
    int order(int shape) const
    {
        return _shapes[shape].order;
    }
    // How much it covers now, 0..1: it comes and goes with the change of the eye.
    float strength(int ink) const
    {
        return said(ink).strength * there(ink);
    }
    // How far from the middle its shapes lie on the average, in radii of the iris.
    float reach(int ink) const
    {
        return (*_inks)[ink - 1].reach;
    }
    // Writes the outline of one shape, turned back by an angle: earlier in the spin. A shape that is still has only
    // one.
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
    // Of it, what the hand has turned it by since the last change began. Without a change all eyes stand as they are drawn.
    float turnedByHand() const
    {
        return _hand;
    }
    // Another number whenever the outlines are not the same any more, apart from the angle of the whole eye.
    uint32_t version() const
    {
        return _version;
    }
    // Two patterns join, or part again.
    bool joining() const
    {
        return _changing && _joins;
    }
    // Apart from the angle of the whole eye, this shape keeps its outline as long as pattern() is the same.
    bool stays(int shape) const
    {
        return joining() ? _shapes[shape].stays : waiting();
    }
    uint32_t pattern() const
    {
        return joining() ? _shown : _version;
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
        return !_changing && !_turning && !in_motion(*this);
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
    struct Pose : std::conditional_t<Effects::Widens, PupilOf, NoPupil> {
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
        bool ends : 1;  // It is gone when the change is over.
        bool bare : 1;  // It comes from nothing or becomes nothing.
        uint8_t order;  // See order().
        // Its place in _inks, counted from 1. Such a shape keeps its outline, and its ink comes or goes.
        uint8_t ink : 7;
        uint8_t still : 1;  // It does not turn with the pattern.
        float travel;  // Pixels that it slides out along its own direction until all of it is beyond the rim.
        bool guest;  // It belongs to the second pattern of its eye.
        bool sinks;  // It goes, or comes, in the piece `sink` of the change.
        bool stays;  // It is the same from the beginning of the change to its end.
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

    struct Shown {
        Ink ink;
        float reach;
        float from, to;  // How much of it is there at the beginning of the change, and at its end.
        int number;      // Its place in its own eye, counted from 1.
    };

    std::array<Shape, MaxShapes> _shapes;
    // Not in the fast memory, where the figure lies: each is read once for a picture.
    using Inks             = std::array<Shown, MaxInks>;
    const Fast<Inks> _inks = make_slow<Inks>();
    int _count             = 0;
    int _ink_count         = 0;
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
    uint32_t _shown   = 0;  // The version at the beginning of the change.
    bool _joins       = false;
    Change _change{};

    Now now(int shape) const;
    // The turn, as near as possible to the one that is given, after which the pattern lies in its place.
    std::optional<float> landing(std::span<const Contour> pattern, int direction, float turn) const;
    void follow();
    void freeze();
    float shown(int ink) const;
    void freezeInks();
    bool same_lights(const EyeDesign& design, int ink, const Ink& other, int shown, int olds) const;
    static float reach_of(const EyeDesign& design, int ink);
    static constexpr uint8_t order_of(int k, int repeat)
    {
        return uint8_t(repeat > 1 ? k * 255 / (repeat - 1) : 0);
    }
    static void align(Pose& from, const Pose& to);
};

}  // namespace eyes
