/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../kinds/answers.h"
#include "../model/eye_design.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

/**
 * @brief What may stand in the place of the pattern for a while (Sign in engine/kinds/answers.h): outlines like those
 * of every eye, and colours made of those of the eye itself. A build in which no eye shows a sign has nothing of this.
 *
 * The compiler works the outlines out, so they lie in the flash like the contours of the eyes.
 */
namespace eyes::signs {

using Outline = std::array<int16_t, 2 * PointsEach>;

inline constexpr double Pi = 3.14159265358979323846;

// The library's own are not for the compiler in every C++20.
constexpr double sine(double angle)
{
    while (angle > Pi) angle -= 2 * Pi;
    while (angle < -Pi) angle += 2 * Pi;
    double sum = 0.0, part = angle;
    for (int i = 1; i < 26; i += 2) sum += part, part *= -angle * angle / ((i + 1) * (i + 2));
    return sum;
}
constexpr double cosine(double angle)
{
    return sine(angle + Pi / 2);
}
constexpr double root(double square)
{
    double at = square > 1.0 ? square : 1.0;
    for (int i = 0; i < 40; ++i) at = 0.5 * (at + square / at);
    return square > 0.0 ? at : 0.0;
}
constexpr void put(Outline& outline, int k, double x, double y)
{
    const auto rounded = [](double at) { return int16_t(at * 64.0 + (at < 0.0 ? -0.5 : 0.5)); };
    outline[2 * k] = rounded(x), outline[2 * k + 1] = rounded(y);
}

// A line that winds out from the middle, thin at first. It is cut into pieces, as one outline has too few points for
// all of it: each piece has half of them on its outer side and half on its inner one, and reaches a little into the
// next. The two ends of the line are round.
inline constexpr int SpiralPieces = 3;
constexpr std::array<Outline, SpiralPieces> spiral()
{
    constexpr double Turns = 2.25, First = 6.0, Last = 172.0, Thin = 13.0, Thick = 21.0, All = Turns * 2 * Pi;
    // The outer pieces are shorter: a point stands for the same length nearly everywhere.
    constexpr std::array<double, SpiralPieces + 1> Cuts = {0.0, 0.46, 0.76, 1.0};
    constexpr double Over                               = 0.04;  // Radians that a piece reaches into the next.
    constexpr int Side                                  = PointsEach / 2;
    std::array<Outline, SpiralPieces> pieces{};
    for (int p = 0; p < SpiralPieces; ++p) {
        const bool first = p == 0, last = p == SpiralPieces - 1;
        const double from = All * Cuts[p], to = All * Cuts[p + 1] + (last ? 0.0 : Over);
        for (int k = 0; k < Side; ++k) {
            double at = double(k) / (Side - 1);
            // Points gather at a round end, where the outline turns most.
            if (last) at = 1.0 - (1.0 - at) * (0.35 + 0.65 * (1.0 - at));
            if (first) at = at * (0.35 + 0.65 * at);
            const double angle = from + (to - from) * at, part = angle / All;
            const double radius = First + (Last - First) * part;
            double half         = Thin + (Thick - Thin) * part;
            const auto rounded  = [&](double left) { return left < 1.0 ? half * root(left * (2.0 - left)) : half; };
            if (last) half = rounded((All - angle) * radius / Thick);
            if (first) half = rounded(angle * (radius > 12.0 ? radius : 12.0) / Thin);
            const double c = cosine(angle), s = sine(angle);
            put(pieces[p], Side - 1 - k, (radius + half) * c, (radius + half) * s);
            put(pieces[p], Side + k, (radius - half) * c, (radius - half) * s);
        }
    }
    return pieces;
}

// The X: two bars, one over the other, with their points along the edges and one on each corner.
constexpr std::array<Outline, 2> cross()
{
    constexpr double Long = 165.0, Half = 25.0, H = 0.70710678118654752;
    constexpr int Edge = PointsEach / 4;
    std::array<Outline, 2> bars{};
    for (int bar = 0; bar < 2; ++bar) {
        const double wide = bar == 0 ? Long : Half, high = bar == 0 ? Half : Long;
        const std::array<std::array<double, 2>, 5> corners = {
            {{-wide, high}, {wide, high}, {wide, -high}, {-wide, -high}, {-wide, high}}};
        for (int k = 0; k < PointsEach; ++k) {
            const auto &a = corners[k / Edge], &b = corners[k / Edge + 1];
            const double at = double(k % Edge) / Edge;
            const double x = a[0] + (b[0] - a[0]) * at, y = a[1] + (b[1] - a[1]) * at;
            put(bars[bar], k, (x - y) * H, (x + y) * H);
        }
    }
    return bars;
}

constexpr std::array<Outline, 1> dot()
{
    constexpr double Wide = 30.0;
    std::array<Outline, 1> one{};
    for (int k = 0; k < PointsEach; ++k)
        put(one[0], k, Wide * cosine(-2 * Pi * k / PointsEach), Wide * sine(-2 * Pi * k / PointsEach));
    return one;
}

template <std::size_t count>
constexpr std::array<Contour, count> contours(const std::array<Outline, count>& outlines)
{
    std::array<Contour, count> all{};
    for (std::size_t i = 0; i < count; ++i) all[i] = {outlines[i].data(), 0.0f, 0.0f, 1, false};
    return all;
}

inline constexpr auto SpiralLines   = spiral();
inline constexpr auto CrossLines    = cross();
inline constexpr auto PinpointLines = dot();
inline constexpr auto Spiral        = contours(SpiralLines);
inline constexpr auto Cross         = contours(CrossLines);
inline constexpr auto Pinpoint      = contours(PinpointLines);

// The eye as it stands behind a sign: a disc of its own colour, that of the middle of its iris, with its own rim. The
// pinpoint has none: there the iris is as white as the eye around it (Iris::bare()).
struct Signed {
    std::array<Stop, 4> stops{};
    EyeDesign design{};

    void make(const EyeDesign& eye, Sign sign, Rgb white)
    {
        const bool bare = sign == Sign::Pinpoint;
        const Rgb light = bare ? white : eye.middle, rim = bare ? white : eye.outer;
        stops        = {{{0.0f, light}, {0.895f, light}, {0.915f, rim}, {1.0f, rim}}};
        design       = eye;
        design.rings = {};
        design.pupil = design.core_in = design.core_out = 0.0f;
        design.stops                                    = stops;
        design.contours                                 = sign == Sign::Spiral  ? std::span<const Contour>(Spiral)
                                                          : sign == Sign::Cross ? std::span<const Contour>(Cross)
                                                                                : std::span<const Contour>(Pinpoint);
        design.inks                                     = {};
        design.lights                                   = {};
    }
};

}  // namespace eyes::signs
