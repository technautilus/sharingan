/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include <algorithm>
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
 * @brief Where the points of an outline go that is on its way from one to another, while the pupil moves.
 *
 * Below 0 it gets narrower and keeps its length. Above 0 it goes over into a circle around its middle, as large as it
 * is long. If nothing `moves`, the points stay as they are drawn, and at() must not be asked.
 *
 * It keeps no points: whoever draws asks for one after the other, and each is worked out from the drawn one. The fast
 * turn draws at the lower end of the small stack of the other core, where 64 points of 8 bytes were a tenth of it.
 */
struct NoOpening {
    static constexpr bool moves = false;
    template <typename Drawn>
    PupilPoint at(int k, const Drawn& drawn) const
    {
        return drawn(k);
    }
};
struct Opening {
    bool moves  = false;
    float opens = 0.0f;
    float c = 1.0f, s = 0.0f;                         // The direction across the pupil,
    float middle = 0.0f, height = 0.0f, half = 0.0f;  // its middle across and along it, and half its length.
    int upper = 0, first = 0;                         // Its upper end, and so many points on the lower one.
    float each = 0.0f, back = 0.0f;                   // One part of so many, on the way down and up again.

    // A drawn point across the pupil and along it, from its middle.
    template <typename Drawn>
    PupilPoint across(int k, const Drawn& drawn) const
    {
        const PupilPoint at = drawn(k);
        return {at.x * c + at.y * s - middle, at.y * c - at.x * s - height};
    }
    template <typename Drawn>
    PupilPoint at(int point, const Drawn& drawn) const
    {
        PupilPoint at = across(point, drawn);
        if (opens < 0.0f) {
            at.x *= 1.0f + opens;
        } else {
            // On the circle its two ends stay where they are, and the points between them lie evenly on both sides:
            // there are few of them where the pupil is straight.
            const int k        = (point - upper + PointsEach) % PointsEach;
            const bool left_of = k < first;
            const float sine =
                std::clamp(half_sine(left_of ? k * each - 0.5f : 0.5f - (k - first) * back), -1.0f, 1.0f);
            const float side = half * std::sqrt(1.0f - sine * sine);
            at.x += ((left_of ? -side : side) - at.x) * opens;
            at.y += (half * sine - at.y) * opens;
        }
        const float x = at.x + middle, y = at.y + height;
        return {x * c - y * s, x * s + y * c};
    }
};
template <typename Drawn>
NoOpening opening(const NoneNow&, const NoPupil&, const NoPupil&, float, const Drawn&)
{
    return {};
}
template <typename Drawn>
Opening opening(const PupilNow& now, const PupilOf& from, const PupilOf& to, float part, const Drawn& drawn)
{
    Opening it;
    it.opens = now.opens * (from.share + (to.share - from.share) * part);
    if (it.opens == 0.0f) return it;
    const float across = from.across + (to.across - from.across) * part;
    it.c = std::cos(across), it.s = std::sin(across);
    constexpr float Far = std::numeric_limits<float>::max();
    float left = Far, right = -Far, top = Far, bottom = -Far;
    for (int k = 0; k < PointsEach; ++k) {
        const PupilPoint at = it.across(k, drawn);  // Its middle is still 0.
        left = std::min(left, at.x), right = std::max(right, at.x);
        top = std::min(top, at.y), bottom = std::max(bottom, at.y);
    }
    it.middle = 0.5f * (left + right), it.height = 0.5f * (top + bottom), it.half = 0.5f * (bottom - top);
    if (it.half <= 0.0f) return it;  // It has shrunk to a point.
    if (it.opens > 0.0f) {
        // The end of a blunt one is in the middle of its edge.
        const auto end = [&](float side) {
            int best    = 0;
            float score = -Far;
            for (int k = 0; k < PointsEach; ++k) {
                const PupilPoint at = it.across(k, drawn);
                const float now     = side * at.y - 0.05f * std::fabs(at.x);
                if (now > score) score = now, best = k;
            }
            return best;
        };
        // All outlines run the same way round: from the upper end down on the left.
        it.upper = end(-1.0f), it.first = (end(1.0f) - it.upper + PointsEach) % PointsEach;
        if (it.first == 0) return it;
        it.each = 1.0f / it.first, it.back = 1.0f / (PointsEach - it.first);
    }
    it.moves = true;
    return it;
}

}  // namespace eyes
