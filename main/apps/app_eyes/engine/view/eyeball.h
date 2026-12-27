/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/feel.h"
#include "fast_math.h"
#include "../model/sized.h"
#include <algorithm>
#include <cmath>

namespace eyes {

/**
 * @brief The ball behind the iris, in one position: where a point of the iris is seen, and what of the iris is seen at
 * a place on the screen.
 *
 * The iris is a round disc on the front of a ball that turns about its middle, and not quite flat: a low dome, or a
 * shallow bowl if BallBowl of its style is above zero. Its rim is a circle of radius 1 at some distance from that middle,
 * and its own middle lies a little before the rim or behind it. It is seen from far away. One rotation gives all
 * that is seen of it: where the iris is, how narrow it is, and how far the pupil leads the rim or stays behind it.
 *
 * At rest the ball is exactly the flat round pattern: every point is seen where it is drawn.
 *
 * How deep the ball is, and how far it turns, is a matter of the style that it wears. How large it is beside the
 * pattern of the pack is told with the pose: a ball knows no size of its own.
 *
 * Lengths are in radii of the iris. On the screen they count from its middle, with down and right positive. Nothing
 * here divides or takes a root for a point, except the quick ones of fast_math.h.
 */
class Eyeball {
    EYES_WEARS_A_STYLE

public:
    struct Pose {
        float x = 0.0f, y = 0.0f;  // Where the middle of the rim is seen: the look.
        float near  = 0.0f;        // The ball comes this part nearer: all of it is larger.
        float tight = 0.0f;        // The pattern draws together around the pupil by this part. Below zero it widens.
        // A lid presses the ball: it is this part flatter from above, and that much lower. In a build with tall
        // irises the same member also says by which part the iris of the whole eye is higher than wide (sized.h).
        PressedInBall press = 0.0f;
        // The whole eye is this part larger than the pattern of the pack, around the middle of the screen: smaller, as
        // it is below zero. Only an eye with a size of its own, and only while its white is there (sized.h).
        EYES_MAY_BE_LARGER

        bool operator==(const Pose&) const = default;
        // The flat round pattern in the middle, as it is drawn.
        bool plain() const
        {
            return *this == Pose{};
        }
    };
    struct Place {
        float x, y;
    };

    void set(const Pose& pose)
    {
        _pose           = pose;
        const float far = quick_root(pose.x * pose.x + pose.y * pose.y + 1e-12f);
        const bool away = far > 1e-5f;
        _nx     = away ? pose.x / far : 1.0f;
        _ny     = away ? pose.y / far : 0.0f;
        _sine   = away ? std::min(far * (1.0f / _style->ball_deep), _style->ball_most) : 0.0f;
        // A pack file may give an eye any ball, and any effect. Far away and turned far aside the iris would be
        // narrower than the whole numbers of the drawing can say (EyeRaster::Seen): there it turns only as far as they
        // can.
        if constexpr (styles::Live) {
            const float narrow = Narrowest / ((1.0f + pose.near) * (1.0f + pose.larger));
            _sine              = std::min(_sine, quick_root(std::max(1.0f - narrow * narrow, 0.0f)));
        }
        _cosine = quick_root(1.0f - _sine * _sine);
        if (!away) _cosine = 1.0f;
        _uncosine = 1.0f / _cosine;
        _size     = 1.0f + pose.near;
        _flat     = 1.0f - pose.press;
        if constexpr (styles::Sized) _size *= 1.0f + pose.larger;
        // A tall iris is the same ball, stretched from above: all that draws through it takes the oval from here.
        if constexpr (styles::Tall) _flat *= 1.0f + taller_of(pose);
        _unsize = 1.0f / _size, _unflat = 1.0f / _flat;
        _drop   = pose.press * _style->press_drop;
        // All that is seen of it is that much larger: also the way that a pressing lid pushes it down.
        if constexpr (styles::Sized) _drop *= 1.0f + pose.larger;
        _middle = _style->ball_deep * _sine;
        _lag    = _style->ball_bowl * _sine;
        _bowl   = _lag * _uncosine;
    }

    const Pose& pose() const
    {
        return _pose;
    }

    // Where a point of the iris is seen. The point is given as it is drawn, from the middle of the iris.
    Place project(float u, float v) const
    {
        float square = u * u + v * v;
        if (_pose.tight != 0.0f && square < 1.0f) {
            const float less = 1.0f - _pose.tight * (1.0f - square);
            u *= less, v *= less;
            square *= less * less;
        }
        // Along the look the disc is seen narrower, and what lies deeper stays behind: in a dome that is less than nothing.
        const float a = u * _nx + v * _ny, b = v * _nx - u * _ny;
        const float behind = square < 1.0f ? _lag * (1.0f - square) : 0.0f;
        const float x = (a * _cosine - behind + _middle) * _size, y = b * _size;
        return {x * _nx - y * _ny, (x * _ny + y * _nx) * _flat + _drop};
    }

    // What is seen at a place on the screen: the squared distance from the middle of the iris, as it is drawn. Beyond
    // the rim it goes on as on a flat disc.
    float seen(float x, float y) const
    {
        y = (y - _drop) * _unflat;
        const float a0 = ((x * _nx + y * _ny) * _unsize - _middle) * _uncosine;
        const float b  = (y * _nx - x * _ny) * _unsize;
        float square   = a0 * a0 + b * b;
        if (square >= 1.0f) return square;
        // In the bowl: a = a0 + bowl (1 - a a - b b), and that backward.
        const float known = a0 + _bowl * (1.0f - b * b);
        const float a     = 2.0f * known * quick_inverse(1.0f + quick_root(1.0f + 4.0f * _bowl * known));
        square            = a * a + b * b;
        if (_pose.tight != 0.0f) {
            const float more = 1.0f + _pose.tight * (1.0f - square) * (1.0f + _pose.tight * (1.0f - 3.0f * square));
            square *= more * more;
        }
        return square;
    }

    // The same without the bowl: only the turned flat disc. It is a square form of the distances from middleX() and
    // middleY(), and the pixels of a row can follow it by adding. Beyond the rim it is all there is.
    struct Form {
        float xx, xy, yy;  // The squared distance is xx dx dx + 2 xy dx dy + yy dy dy.
    };
    Form form() const
    {
        const float beside = _unsize * _unsize, along = beside * _uncosine * _uncosine;
        const float ny = _ny * _unflat, nx = _nx * _unflat;  // Of a step down the screen.
        return {along * _nx * _nx + beside * _ny * _ny, (along - beside) * _nx * ny, along * ny * ny + beside * nx * nx};
    }
    // The rim is an ellipse around middleX() and middleY(): so far it reaches to both sides.
    float wide() const
    {
        const Form f = form();
        return std::sqrt(f.yy / (f.xx * f.yy - f.xy * f.xy));
    }
    float middleX() const
    {
        return _middle * _size * _nx;
    }
    float middleY() const
    {
        return _middle * _size * _ny * _flat + _drop;
    }

private:
    // The least part of its drawn width that the iris is seen with, on a ball that is turned and far away.
    static constexpr float Narrowest = 0.28f;

    Pose _pose;
    float _nx = 1.0f, _ny = 0.0f;        // The direction of the look on the screen.
    float _sine = 0.0f, _cosine = 1.0f;  // Of the angle that the ball has turned.
    float _uncosine = 1.0f;
    float _size = 1.0f, _flat = 1.0f, _drop = 0.0f;
    float _unsize = 1.0f, _unflat = 1.0f;
    float _middle = 0.0f;  // How far from the middle of the ball the middle of the rim is seen.
    float _lag    = 0.0f;  // How far the middle of the iris is seen behind that: before it, if less than nothing,
    float _bowl   = 0.0f;  // and the same in the lengths of the disc.
};

}  // namespace eyes
