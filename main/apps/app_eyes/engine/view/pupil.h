/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numbers>

namespace eyes {

/**
 * @brief The pupil that an effect narrows and opens (Pose::pupil): what an outline knows of it, and where its points go.
 *
 * EyeFigure has a PupilOf in every outline and a PupilNow for the eye, as bases. In a build without such an effect it has
 * NoPupil and NoneNow in their place, for which every function here is empty. They take no room, and are two for that: the
 * eye begins with its first outline, and two bases of one type may not lie at one place.
 */
struct NoPupil {};
struct NoneNow {};
struct PupilOf {
    float share  = 0.0f;  // So much of an outline is that of the pupil, 0..1: a shape may turn into one that is none.
    float across = 0.0f;  // The direction in which it gets narrow, in the frame of its outline, in radians.
};
struct PupilNow {
    float opens = 0.0f;   // As the pose says it.
    bool moves  = false;  // It is not as it was in the last picture.
};

// A point in the frame of an outline.
struct PupilPoint {
    float x, y;
};
using PupilPoints = std::array<PupilPoint, PointsEach>;

// An outline is this contour now.
inline void mark(NoPupil&, const Contour&) {}
inline void mark(PupilOf& pupil, const Contour& contour)
{
    pupil = {};
    if (!contour.pupil) return;
    // It gets narrow across its shorter side: a slit that stands from left to right, and a bar from above and below. Its
    // outline lies in a frame that is turned by the angle of the contour.
    const float c = std::cos(contour.angle), s = std::sin(contour.angle);
    float left = float(ScreenSize), right = -left, top = left, bottom = -left;
    for (int k = 0; k < PointsEach; ++k) {
        const float x = contour.radius + contour.points[2 * k] * PointUnit, y = contour.points[2 * k + 1] * PointUnit;
        left = std::min(left, x * c - y * s), right = std::max(right, x * c - y * s);
        top = std::min(top, x * s + y * c), bottom = std::max(bottom, x * s + y * c);
    }
    const float quarter = 0.5f * std::numbers::pi_v<float>;
    pupil               = {1.0f, (right - left > bottom - top ? quarter : 0.0f) - contour.angle};
}

// One outline is as much of the pupil as another one.
inline void take(NoPupil&, const NoPupil&) {}
inline void take(PupilOf& pupil, const PupilOf& other)
{
    pupil = other;
}

// One outline is to turn into another one. What is no pupil has no direction, and takes that of the other. Two go the
// short way.
inline void lead(NoPupil&, NoPupil&) {}
inline void lead(PupilOf& from, PupilOf& to)
{
    if (from.share == 0.0f) from.across = to.across;
    if (to.share == 0.0f) to.across = from.across;
    to.across = from.across + std::remainder(to.across - from.across, 2.0f * std::numbers::pi_v<float>);
}

// So far it has come on the way to the other one.
inline void go(NoPupil&, const NoPupil&, float) {}
inline void go(PupilOf& from, const PupilOf& to, float part)
{
    from.share += (to.share - from.share) * part;
    from.across += (to.across - from.across) * part;
}

inline constexpr bool in_motion(const NoneNow&)
{
    return false;
}
inline bool in_motion(const PupilNow& now)
{
    return now.moves;
}

// The sine of so many half turns, from a quarter of a turn back to a quarter on: to a few millionths.
inline float half_sine(float turns)
{
    const float x = std::numbers::pi_v<float> * turns, square = x * x;
    return x * (1.0f + square * (-1.0f / 6 + square * (1.0f / 120 + square * (-1.0f / 5040 + square * (1.0f / 362880)))));
}

/**
 * @brief Moves the points of an outline that is on its way from one to another to where the pupil has them.
 *
 * Below 0 it gets narrower and keeps its length. Above 0 it goes over into a circle around its middle, as large as it is
 * long. Says whether it has: false leaves the points as they were drawn, and then `points` hold nothing.
 */
template <typename Drawn>
bool opened(const NoneNow&, const NoPupil&, const NoPupil&, float, const Drawn&, PupilPoints&)
{
    return false;
}
template <typename Drawn>
bool opened(const PupilNow& now, const PupilOf& from, const PupilOf& to, float part, const Drawn& drawn, PupilPoints& points)
{
    const float opens = now.opens * (from.share + (to.share - from.share) * part);
    if (opens == 0.0f) return false;
    // The points across the pupil and along it, and how far they go.
    const float across = from.across + (to.across - from.across) * part;
    const float c = std::cos(across), s = std::sin(across);
    constexpr float Far = std::numeric_limits<float>::max();
    float left = Far, right = -Far, top = Far, bottom = -Far;
    for (int k = 0; k < PointsEach; ++k) {
        const PupilPoint at = drawn(k);
        points[k]           = {at.x * c + at.y * s, at.y * c - at.x * s};
        left = std::min(left, points[k].x), right = std::max(right, points[k].x);
        top = std::min(top, points[k].y), bottom = std::max(bottom, points[k].y);
    }
    const float middle = 0.5f * (left + right), height = 0.5f * (top + bottom), half = 0.5f * (bottom - top);
    if (half <= 0.0f) return false;  // It has shrunk to a point.
    for (PupilPoint& at : points) at.x -= middle, at.y -= height;
    if (opens < 0.0f) {
        for (PupilPoint& at : points) at.x *= 1.0f + opens;
    } else {
        // On the circle its two ends stay where they are, and the points between them lie evenly on both sides: there are few
        // of them where the pupil is straight. The end of a blunt one is in the middle of its edge.
        const auto end = [&](float side) {
            int best    = 0;
            float score = -Far;
            for (int k = 0; k < PointsEach; ++k) {
                const float now = side * points[k].y - 0.05f * std::fabs(points[k].x);
                if (now > score) score = now, best = k;
            }
            return best;
        };
        // All outlines run the same way round: from the upper end down on the left.
        const int upper = end(-1.0f), lower = end(1.0f), first = (lower - upper + PointsEach) % PointsEach;
        if (first == 0) return false;
        const float each = 1.0f / first, back = 1.0f / (PointsEach - first);
        for (int k = 0; k < PointsEach; ++k) {
            PupilPoint& at      = points[(upper + k) % PointsEach];
            const bool left_of = k < first;
            const float sine    = std::clamp(half_sine(left_of ? k * each - 0.5f : 0.5f - (k - first) * back), -1.0f, 1.0f);
            const float side    = half * std::sqrt(1.0f - sine * sine);
            at.x += ((left_of ? -side : side) - at.x) * opens;
            at.y += (half * sine - at.y) * opens;
        }
    }
    for (PupilPoint& at : points) {
        const float x = at.x + middle, y = at.y + height;
        at = {x * c - y * s, x * s + y * c};
    }
    return true;
}

}  // namespace eyes
