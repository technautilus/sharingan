/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_figure.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace eyes {

namespace {

constexpr float Pi          = std::numbers::pi_v<float>;
constexpr float Turn        = 240.0f * Pi / 180.0f;  // Of one change. Most eyes look the same after a third of a turn.
constexpr float Stiffness   = 92.0f;
constexpr float Damping     = 13.4f;  // 0.7 of the critical one: it swings over by about 5 percent once.
constexpr float MaxSpeed    = 30.0f;
constexpr float MorphTime   = 0.44f;
constexpr float StepTime    = 0.004f;
constexpr float AngleWeight = 40.0f;  // Pixels for one radian, when looking for the nearest shape.
constexpr float Bias        = 0.2f;   // Makes the same choice all around where two are equally near.
constexpr float Inside      = 0.92f;  // A second copy hides inside the first, so that edges stay thin.

float wrap(float angle)
{
    return angle - 2.0f * Pi * std::round((angle - Bias) / (2.0f * Pi));
}

float smooth(float part)
{
    return part * part * (3.0f - 2.0f * part);
}

float mix(float a, float b, float part)
{
    return a + (b - a) * part;
}

}  // namespace

// Makes what is on the screen the start of the next change.
void EyeFigure::freeze()
{
    int kept = 0;
    for (int i = 0; i < _count; ++i) {
        Shape& shape = _shapes[i];
        if (shape.ends && _part >= 1.0f) continue;
        if (_part >= 1.0f) {
            shape.from = shape.to;
        } else {
            shape.from.radius = mix(shape.from.radius, shape.to.radius, _part);
            shape.from.angle  = mix(shape.from.angle, shape.to.angle, _part);
            for (int k = 0; k < 2 * PointsEach; ++k)
                shape.from.points[k] = int16_t(std::lround(mix(shape.from.points[k], shape.to.points[k], _part)));
        }
        shape.ends = false;
        if (kept != i) _shapes[kept] = shape;
        ++kept;
    }
    _count = kept;
}

// Chooses the point where the old outline begins, so that every point has a short way.
void EyeFigure::align(Pose& from, const Pose& to)
{
    const auto cost = [&](int offset, int step) {
        float sum = 0.0f;
        for (int k = 0; k < PointsEach; k += step) {
            const int j    = (k + offset) % PointsEach;
            const float dx = from.points[2 * j] - to.points[2 * k];
            const float dy = from.points[2 * j + 1] - to.points[2 * k + 1];
            sum += dx * dx + dy * dy;
        }
        return sum;
    };
    int best        = 0;
    float best_cost = std::numeric_limits<float>::max();
    const auto look = [&](int offset) {
        const float c = cost(offset, 4);
        if (c < best_cost) best_cost = c, best = offset;
    };
    for (int offset = 0; offset < PointsEach; offset += 4) look(offset);
    const int middle = best;
    for (int offset = middle + PointsEach - 3; offset <= middle + PointsEach + 3; ++offset) look(offset % PointsEach);
    std::rotate(from.points.begin(), from.points.begin() + 2 * best, from.points.end());
}

void EyeFigure::show(const EyeDesign& design, int direction)
{
    freeze();

    // Where the new shapes are, without their outlines.
    struct Place {
        const Contour* contour;
        float radius, angle;
        int8_t old;
    };
    std::array<Place, MaxShapes> news;
    int count = 0;
    for (const Contour& contour : design.contours) {
        for (int k = 0; k < contour.repeat && count < MaxShapes; ++k) {
            news[count++] = {&contour, contour.radius, contour.angle + 2.0f * Pi * k / contour.repeat, -1};
        }
    }
    // There must be room for every new shape. Only very quick presses leave so many old ones.
    _count         = std::min(_count, MaxShapes - count);
    const int olds = _count;
    for (int i = 0; i < olds; ++i) _shapes[i].from.angle += _angle + direction * Turn;
    _angle = -direction * Turn;

    const auto distance = [&](int old, const Place& place) {
        const Shape& shape = _shapes[old];
        if (shape.hole != place.contour->hole) return std::numeric_limits<float>::max();
        const float turn = wrap(place.angle - shape.from.angle) * AngleWeight;
        const float way  = place.radius - shape.from.radius;
        return turn * turn + way * way;
    };

    // First one to one, always the nearest two that are left.
    std::array<int8_t, MaxShapes> taken;
    taken.fill(-1);
    for (;;) {
        float best = std::numeric_limits<float>::max();
        int o = -1, n = -1;
        for (int i = 0; i < count; ++i) {
            if (news[i].old >= 0) continue;
            for (int j = 0; j < olds; ++j) {
                if (taken[j] >= 0) continue;
                const float d = distance(j, news[i]);
                if (d < best) best = d, o = j, n = i;
            }
        }
        if (n < 0) break;
        news[n].old = int8_t(o);
        taken[o]    = int8_t(n);
    }

    const auto fill = [](Pose& pose, const Contour& contour, float scale) {
        for (int k = 0; k < 2 * PointsEach; ++k) pose.points[k] = int16_t(contour.points[k] * scale);
    };

    // Old shapes that are left melt into the nearest new one, or shrink away.
    for (int j = 0; j < olds; ++j) {
        Shape& shape = _shapes[j];
        shape.ends   = taken[j] < 0;
        int n        = taken[j];
        if (n < 0) {
            float best = std::numeric_limits<float>::max();
            for (int i = 0; i < count; ++i)
                if (const float d = distance(j, news[i]); d < best) best = d, n = i;
        }
        if (n >= 0 && !(shape.hole && shape.ends)) {
            const Place& place = news[n];
            shape.to.radius    = place.radius;
            shape.to.angle     = shape.from.angle + wrap(place.angle - shape.from.angle);
            fill(shape.to, *place.contour, shape.ends ? Inside : 1.0f);
            align(shape.from, shape.to);
        } else {
            shape.to.radius = shape.hole ? shape.from.radius : 0.0f;
            shape.to.angle  = shape.from.angle;
            shape.to.points.fill(0);
        }
    }
    // New shapes that are left split off from the nearest old one, or grow out of the middle.
    for (int i = 0; i < count && _count < MaxShapes; ++i) {
        if (news[i].old >= 0) continue;
        const Place& place = news[i];
        Shape& shape       = _shapes[_count++];
        shape.hole         = place.contour->hole;
        shape.ends         = false;
        shape.to.radius    = place.radius;
        shape.to.angle     = place.angle;
        fill(shape.to, *place.contour, 1.0f);
        int o      = -1;
        float best = std::numeric_limits<float>::max();
        for (int j = 0; j < olds && !shape.hole; ++j)
            if (const float d = distance(j, place); d < best) best = d, o = j;
        if (o >= 0) {
            shape.from       = _shapes[o].from;
            shape.from.angle = place.angle - wrap(place.angle - shape.from.angle);
            for (auto& value : shape.from.points) value = int16_t(value * Inside);
            align(shape.from, shape.to);
        } else {
            shape.from.radius = shape.hole ? place.radius : 0.0f;
            shape.from.angle  = place.angle;
            shape.from.points.fill(0);
        }
    }
    _time    = 0.0f;
    _part    = 0.0f;
    _resting = false;
}

void EyeFigure::update(float seconds)
{
    if (_resting) return;
    for (float left = seconds; left > 0.0f; left -= StepTime) {
        const float step = std::min(left, StepTime);
        _speed += (-Stiffness * _angle - Damping * _speed) * step;
        _speed = std::clamp(_speed, -MaxSpeed, MaxSpeed);
        _angle += _speed * step;
    }
    _time += seconds;
    _part = smooth(std::min(_time / MorphTime, 1.0f));
    if (_part >= 1.0f && std::fabs(_angle) < 0.0005f && std::fabs(_speed) < 0.005f) {
        freeze();
        _angle   = 0.0f;
        _speed   = 0.0f;
        _resting = true;
    }
}

void EyeFigure::outline(int index, float back, float scale, Point* points) const
{
    const Shape& shape = _shapes[index];
    const float turned = mix(shape.from.angle, shape.to.angle, _part) + _angle - back;
    const float c      = std::cos(turned) * scale;
    const float s      = std::sin(turned) * scale;
    const float radius = mix(shape.from.radius, shape.to.radius, _part) / PointUnit;
    const float middle = Radius / PointUnit;
    const float part   = _part;
    const int16_t* a   = shape.from.points.data();
    const int16_t* b   = shape.to.points.data();
    for (int k = 0; k < PointsEach; ++k, a += 2, b += 2) {
        const float x = radius + mix(a[0], b[0], part);
        const float y = mix(a[1], b[1], part);
        points[k].x   = int16_t(middle + x * c - y * s + 0.5f);
        points[k].y   = int16_t(middle + x * s + y * c + 0.5f);
    }
}

}  // namespace eyes
