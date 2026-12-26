/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_figure.h"
#include "fast_math.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace eyes {

namespace {

constexpr float Pi          = std::numbers::pi_v<float>;
constexpr float MaxSpeed    = 30.0f;
constexpr float StepTime    = 0.004f;
constexpr float RestAngle   = 0.0002f;  // A twentieth of a pixel at the rim: the last step cannot be seen.
constexpr float RestSpeed   = 0.004f;
constexpr float AngleWeight = 40.0f;  // Pixels for one radian, when looking for the nearest shape.
constexpr float Inside      = 0.92f;  // A second copy hides inside the first, so that edges stay thin.
constexpr float Bias        = 0.2f;   // Makes the same choice all around where two are equally near.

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

float EyeFigure::part(int shape) const
{
    float part = _way / _change.morph;
    // Each shape has its own piece of the way, and the first one begins at once.
    if (_change.stagger > 0.0f && _count > 1) {
        part = part * (1.0f + _change.stagger) - _change.stagger * shape / (_count - 1);
    }
    return smooth(std::clamp(part, 0.0f, 1.0f));
}

// Makes what is on the screen the start of the next change.
void EyeFigure::freeze()
{
    int kept = 0;
    for (int i = 0; i < _count; ++i) {
        Shape& shape     = _shapes[i];
        const float part = this->part(i);
        if (shape.ends && part >= 1.0f) continue;
        if (part >= 1.0f) {
            shape.from = shape.to;
            // The same place: after many changes the angle would be too large to be exact.
            shape.from.angle = std::remainder(shape.from.angle, 2.0f * Pi);
        } else {
            shape.from.radius = mix(shape.from.radius, shape.to.radius, part);
            shape.from.angle  = mix(shape.from.angle, shape.to.angle, part);
            for (int k = 0; k < 2 * PointsEach; ++k)
                shape.from.points[k] = int16_t(std::lround(mix(shape.from.points[k], shape.to.points[k], part)));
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

void EyeFigure::show(const EyeDesign& design, int direction, const Change& change)
{
    // The change takes over what the hand has done.
    _angle += _hand;
    _speed = std::clamp(_speed + _hand_speed, -MaxSpeed, MaxSpeed);
    _hand = _hand_speed = 0.0f;
    freeze();
    _change = change;
    const float turn = change.turn;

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
    for (int i = 0; i < olds; ++i) _shapes[i].from.angle += _angle + direction * turn;
    _angle = -direction * turn;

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

    // Old shapes that are left melt into the nearest new one, or shrink away. Nothing may be left of them when the
    // change is over: anything that sticks out or covers a hole would suddenly be gone at the end.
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
            if (shape.ends) {
                shape.to.points.fill(0);
            } else {
                std::copy_n(place.contour->points, 2 * PointsEach, shape.to.points.begin());
                align(shape.from, shape.to);
            }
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
        std::copy_n(place.contour->points, 2 * PointsEach, shape.to.points.begin());
        shape.from.points.fill(0);
        int o      = -1;
        float best = std::numeric_limits<float>::max();
        for (int j = 0; j < olds && !shape.hole; ++j)
            if (const float d = distance(j, place); d < best) best = d, o = j;
        if (o >= 0) {
            const Pose& old   = _shapes[o].from;
            shape.from.radius = old.radius;
            shape.from.angle  = place.angle - wrap(place.angle - old.angle);
            // A tomoe splits in two of its size. Any other shape has to grow, as it would cover what is around the old
            // one from the first picture on.
            if (std::equal(old.points.begin(), old.points.end(), place.contour->points)) {
                for (int k = 0; k < 2 * PointsEach; ++k) shape.from.points[k] = int16_t(old.points[k] * Inside);
            }
        } else {
            shape.from.radius = shape.hole ? place.radius : 0.0f;
            shape.from.angle  = place.angle;
        }
    }
    _way      = 0.0f;
    _side     = float(direction);
    // The damping of a spring that swings over by this much.
    const float swing = std::log(std::max(change.bounce, 1e-4f));
    _damping          = -swing / std::sqrt(Pi * Pi + swing * swing);
    _changing = true;
    ++_version;
}

void EyeFigure::update(float seconds)
{
    _moved = 0.0f;
    if (!_changing) return;
    ++_version;
    // A spring: the speed builds up, has one peak and dies away. It swings over once that can be seen.
    const float stiffness = _change.pace * _change.pace;
    const float damping   = 2.0f * _change.pace * _damping;
    const float before    = _angle;
    for (float left = seconds; left > 0.0f; left -= StepTime) {
        const float step = std::min(left, StepTime);
        _speed += (-stiffness * _angle - damping * _speed) * step;
        _speed = std::clamp(_speed, -MaxSpeed, MaxSpeed);
        _angle += _speed * step;
    }
    _moved = _angle - before;
    // The shapes never go back, also when the spin does.
    const bool arrived = _angle * _side >= 0.0f;
    _way               = arrived ? 1.0f : std::max(_way, 1.0f - std::fabs(_angle) / _change.turn);
    if (_way >= _change.morph && std::fabs(_angle) < RestAngle && std::fabs(_speed) < RestSpeed) {
        _way = 1.0f;
        freeze();
        _angle    = 0.0f;
        _speed    = 0.0f;
        _changing = false;
    }
}

void EyeFigure::turn(float angle, float speed, float seconds)
{
    _hand       = std::remainder(_hand + angle, 2.0f * Pi);
    _hand_speed = speed;
    _turning    = angle != 0.0f || speed != 0.0f;
    _moved += speed * seconds;
}

void EyeFigure::outline(int index, float back, float scale, Point* points) const
{
    const Shape& shape = _shapes[index];
    const float part   = this->part(index);
    const float turned = mix(shape.from.angle, shape.to.angle, part) + this->turned() - back;
    const float c      = std::cos(turned) * scale;
    const float s      = std::sin(turned) * scale;
    const float radius = mix(shape.from.radius, shape.to.radius, part) / PointUnit;
    const float middle = Radius / PointUnit;
    const int16_t* a   = shape.from.points.data();
    const int16_t* b   = shape.to.points.data();
    for (int k = 0; k < PointsEach; ++k, a += 2, b += 2) {
        const float x = radius + mix(a[0], b[0], part);
        const float y = mix(a[1], b[1], part);
        points[k].x   = int16_t(middle + x * c - y * s + 0.5f);
        points[k].y   = int16_t(middle + x * s + y * c + 0.5f);
    }
}

int EyeFigure::polar(int index, float scale, Polar* points) const
{
    constexpr float Unit    = FullTurn / (2.0f * Pi);
    constexpr float Quarter = FullTurn / 4.0f;
    constexpr int Fine      = FullTurn / 64;  // An edge that turns further is not straight enough by angle.
    const Shape& shape      = _shapes[index];
    const float part        = this->part(index);
    // Far above zero, so that the rounding below is the same everywhere.
    const float turned = (mix(shape.from.angle, shape.to.angle, part) + this->turned()) * Unit + 64.0f * FullTurn + 0.5f;
    const float radius = mix(shape.from.radius, shape.to.radius, part) / PointUnit;

    struct Place {
        float x, y;
    };
    const auto place = [&](int k) {
        const int16_t* a = &shape.from.points[2 * k];
        const int16_t* b = &shape.to.points[2 * k];
        return Place{radius + mix(a[0], b[0], part), mix(a[1], b[1], part)};
    };
    const auto convert = [&](const Place& at) {
        const float square = at.x * at.x + at.y * at.y;
        if (square < 1.0f) return Polar{int16_t(int(turned) & (FullTurn - 1)), 0};
        const float inverse = inverse_root(square);
        // The angle from the nearer axis has a sine below 0.7072, where a short series is exact enough.
        const float ax = std::fabs(at.x), ay = std::fabs(at.y);
        const float sine = std::min(ax, ay) * inverse;
        const float s2   = sine * sine;
        float angle = (((0.11462660f * s2 + 0.04345841f) * s2 + 0.17133196f) * s2 + 0.99983009f) * sine * Unit;
        if (ay > ax) angle = Quarter - angle;
        if (at.x < 0.0f) angle = 2.0f * Quarter - angle;
        if (at.y < 0.0f) angle = -angle;
        return Polar{int16_t(int(turned + angle) & (FullTurn - 1)), int16_t(square * inverse * scale)};
    };

    int count         = 0;
    const Place first = place(0);
    Place here        = first;
    Polar polar       = convert(here);
    for (int k = 0; k < PointsEach; ++k) {
        const Place next       = k + 1 < PointsEach ? place(k + 1) : first;
        const Polar next_polar = convert(next);
        points[count++]        = polar;
        // Near the middle of the screen an edge is cut into pieces.
        const int way    = std::abs(((next_polar.angle - polar.angle + FullTurn / 2) & (FullTurn - 1)) - FullTurn / 2);
        const int pieces = std::min(way / Fine + 1, PolarPieces);
        for (int piece = 1; piece < pieces; ++piece) {
            const float t   = float(piece) / pieces;
            points[count++] = convert({mix(here.x, next.x, t), mix(here.y, next.y, t)});
        }
        here  = next;
        polar = next_polar;
    }
    return count;
}

}  // namespace eyes
