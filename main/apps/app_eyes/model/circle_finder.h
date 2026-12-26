/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace eyes {

/**
 * @brief Finds out whether a finger goes round in a small circle somewhere, and around which point.
 *
 * It keeps the last way of the finger and looks for the circle that fits it best. The way counts as a circle the more,
 * the further it goes round that point and the better it fits. An arc that is only a part of a circle does not count.
 */
class CircleFinder {
public:
    struct Circle {
        float x = 0.0f, y = 0.0f, radius = 0.0f;
        float sure = 0.0f;  // 0 for no circle, 1 for a clear one.
    };

    void clear()
    {
        _count  = 0;
        _circle = {};
    }
    // Places are pixels from the middle of the screen. Very small steps say nothing about a direction.
    void add(float x, float y)
    {
        if (_count > 0 && std::hypot(x - _points[_count - 1].x, y - _points[_count - 1].y) < StepPx) return;
        if (_count == MaxPoints) {
            std::copy(_points.begin() + 1, _points.end(), _points.begin());
            --_count;
        }
        _points[_count++] = {x, y};
        // The last way that goes round: an older one, such as the way there, would spoil the circle.
        Circle best;
        for (const int count : {_count, _count * 3 / 4, _count / 2}) {
            const Circle circle = fit(_count - count, count);
            if (circle.sure > best.sure) best = circle;
        }
        _circle = best;
    }

    const Circle& circle() const
    {
        return _circle;
    }

private:
    static constexpr int MaxPoints   = 64;
    static constexpr float StepPx    = 7.0f;
    static constexpr float LeastPx   = 14.0f;   // Radius of a circle. A smaller one is only a shaking finger.
    static constexpr float MostPx    = 105.0f;  // A larger one has no room beside the middle.
    static constexpr float NearPx    = 60.0f;   // So near to the middle of the screen the wheel turns too little.
    static constexpr float Begins    = 3.2f;    // The angle around its middle from which on a way is taken for a circle,
    static constexpr float Certain   = 4.2f;    // and the one that leaves no doubt.
    static constexpr float Uneven    = 0.27f;   // Part of the radius: an oval has less, any other way more.

    struct Point {
        float x, y;
    };
    std::array<Point, MaxPoints> _points{};
    int _count = 0;
    Circle _circle;

    // From 0 to 1 between two values.
    static float rise(float value, float from, float to)
    {
        return std::clamp((value - from) / (to - from), 0.0f, 1.0f);
    }

    // atan2 for the small angles between two points, near enough and much faster.
    static float arc(float y, float x)
    {
        if (x <= std::fabs(y)) return std::atan2(y, x);
        const float part = y / x;
        return part / (1.0f + 0.28f * part * part);
    }

    Circle fit(int first, int count) const
    {
        Circle circle;
        if (count < 8) return circle;
        // The circle with the smallest sum of squares, by Kasa: three linear equations around the mean point.
        float mx = 0.0f, my = 0.0f;
        for (int i = first; i < first + count; ++i) mx += _points[i].x, my += _points[i].y;
        mx /= count, my /= count;
        float xx = 0.0f, yy = 0.0f, xy = 0.0f, xz = 0.0f, yz = 0.0f;
        for (int i = first; i < first + count; ++i) {
            const float x = _points[i].x - mx, y = _points[i].y - my, z = x * x + y * y;
            xx += x * x, yy += y * y, xy += x * y, xz += x * z, yz += y * z;
        }
        const float below = 2.0f * (xx * yy - xy * xy);
        if (below < 1e-3f * xx * yy + 1.0f) return circle;  // A straight line.
        const float cx = (xz * yy - yz * xy) / below, cy = (yz * xx - xz * xy) / below;
        const float radius = std::sqrt(cx * cx + cy * cy + (xx + yy) / count);
        circle.x      = mx + cx;
        circle.y      = my + cy;
        circle.radius = radius;
        if (radius < LeastPx || radius > MostPx) return circle;

        // How far round it goes, there and back counted once, and how well it fits.
        float angle = 0.0f, low = 0.0f, high = 0.0f, error = 0.0f;
        for (int i = first; i < first + count; ++i) {
            const float x = _points[i].x - circle.x, y = _points[i].y - circle.y;
            const float off = std::sqrt(x * x + y * y) - radius;
            error += off * off;
            if (i == first) continue;
            const float bx = _points[i - 1].x - circle.x, by = _points[i - 1].y - circle.y;
            angle += arc(bx * y - by * x, bx * x + by * y);
            low  = std::min(low, angle);
            high = std::max(high, angle);
        }
        // Far around the middle of the screen the wheel follows the finger anyway: that circle has to lie beside it.
        const float beside = std::sqrt(circle.x * circle.x + circle.y * circle.y) / radius;
        const float other  = std::max(rise(beside, 0.35f, 0.7f), 1.0f - rise(radius, NearPx, NearPx * 1.3f));
        circle.sure        = rise(high - low, Begins, Certain) * other *
                      (1.0f - rise(std::sqrt(error / count) / radius, Uneven * 0.7f, Uneven));
        return circle;
    }
};

}  // namespace eyes
