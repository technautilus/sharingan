/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>
#include <span>

namespace eyes {

inline constexpr int ScreenSize  = 466;
inline constexpr float Radius    = ScreenSize / 2.0f;
inline constexpr int PointsEach  = 64;  // Of every contour, so that any two can turn into each other.
inline constexpr float PointUnit = 1.0f / 64.0f;

/**
 * @brief One closed outline of a black shape, repeated around the middle of the eye.
 *
 * Its points are relative to its own middle, which lies at `radius` and `angle` from the middle of the eye, in a frame
 * that turns with that angle. All outlines run the same way round.
 */
struct Contour {
    const int16_t* points;  // PointsEach pairs of x and y, in PointUnit.
    float radius;           // Pixels.
    float angle;            // Radians, clockwise from the right.
    uint8_t repeat;
    bool hole;  // It takes away from the shape around it.
};

struct Rgb {
    uint8_t r, g, b;
};

struct Ring {
    float radius, width, strength;
};

// A colour of the iris at a distance from the middle, in radii of the iris.
struct Stop {
    float at;
    Rgb colour;
};

enum class Level : uint8_t { Tomoe, Mangekyo, Eternal, Rinnegan };

/**
 * @brief One eye: what is round belongs to the iris and is a function of the distance from the middle only.
 */
struct EyeDesign {
    const char* name;  // For the films and the tests: the watch shows no names.
    // What the eye is, in the words of its pack: engine/model/words.h makes these three out of them.
    uint8_t kind;   // Its place among the kinds of the pack, from the least to the greatest, or NoKind.
    bool white;     // Without one its rings go on to the corners, if it has two or more.
    uint16_t tags;  // A bit for each tag that it carries.
    std::span<const Contour> contours;
    Rgb inner, middle, outer;  // The iris.
    std::span<const Ring> rings;
    float pupil;              // Radius of the black middle, 0 without one.
    float core_in, core_out;  // This ring stays red above the black shapes.
    // The iris of an eye that has more than these three colours, or has them at other distances: from the middle to
    // the rim, and even from one to the next. The three colours above are then those that it has at their distances.
    std::span<const Stop> stops = {};
    // How the pattern stands: for one that must not lie aslant, as a slit.
    uint8_t upright = 0;  // In how many positions, evenly around, it stands as it should, 0..12. One of them is that
                          // of its drawing. 0: it is free, and stays where the finger leaves it.
    bool turns = true;    // Its power may turn it: see play::fits() in engine/play/track.h.
};

// The kinds of the watch as it comes, for as long as not everything asks for the words of the pack.
constexpr Level level_of(const EyeDesign& eye)
{
    return Level(eye.kind);
}

// The eyes of the watch, in their order.
std::span<const EyeDesign> designs();
// The file of tools/eyes/patterns/ in which one of them is drawn, without its ending: a second name, in plain
// letters, for the films and the tests. The watch never asks for it, and so its firmware does not hold these names.
const char* design_file(int index);

}  // namespace eyes
