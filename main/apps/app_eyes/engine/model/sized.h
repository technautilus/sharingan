/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "feel.h"
#include <algorithm>
#include <type_traits>

// An eye with a size of its own: a style for single eyes that says IrisSize.
//
// The round pattern of a pack has one size, that of the pack's style: its tables, its rows and its fast spin are made
// for that. What gives an eye its own size is the ball of the whole eye. When the white of such an eye comes, all of
// it draws to its size around the middle of the screen: the ball with its iris, and the lids, which count their
// lengths in radii of the iris. When the white goes, it is the pattern again. So the pattern alone, a change and a
// fast spin are those of the pack, and a single eye is never larger than they are: styles.h says so to a pack.
//
// How much of its own size an eye has in a picture is a number of its pose, and the life says it (model/pose.h). Those
// who draw make of it the part by which the ball and the lids are larger than the pattern (EyeScreen::place()).
namespace eyes {

// The size of the round pattern: the part of the screen that the iris of the pack takes. Whoever draws asks here and
// not for feel::Size. In a build it is that constant. In one that is given packs of any size while it runs
// (EYES_ANY_SIZE, styles.h) it is a value: that of the style of the pack that is given, and all that is made for a size
// has room for every size that a pack may have. A number inside a function that follows from the size begins with
// EYES_FROM_SIZE. In a build it is a constant for the compiler of the watch, which makes the same code of it as before.
#ifdef EYES_ANY_SIZE
#define EYES_FROM_SIZE const
inline float pattern_size()
{
    return feel::Alive ? styles::of_pack().iris_size : 1.0f;
}
#else
#define EYES_FROM_SIZE static constexpr
constexpr float pattern_size()
{
    return feel::Size;
}
#endif
// The smallest and the largest size that this build can come to draw the pattern in.
#ifdef EYES_ANY_SIZE
inline constexpr bool AnySize = feel::Alive;
#else
inline constexpr bool AnySize = false;
#endif
inline constexpr float SmallestSize = AnySize ? styles::PackSizeLeast : feel::Size;
inline constexpr float LargestSize  = AnySize ? styles::PackSizeMost : feel::Size;

namespace styles {

// Whether a style has a size of its own: another one than the pattern of the pack. Where the iris fills the screen
// (feel::Alive is off) there is no size at all.
constexpr bool has_size(const Style& style)
{
    return feel::Alive && style.iris_size != All[0].iris_size;
}
// Whether an eye of the build has one. A watch whose eyes are all of one size has nothing of what follows from it: no
// number in a pose, and no line of code. A switch of the build like Lined and Skinned (engine/view/lid_line.h, skin.h).
inline constexpr bool Sized = Live || std::any_of(All.begin(), All.end(), has_size);

// By which part the whole eye of a style is larger than the pattern, which has the size of the pack's style. It is
// smaller: the part is below zero.
constexpr float larger(const Style& style, const Style& pack)
{
    // The difference first: so it is nothing at all for an eye of the size of its pack, and not a rounding.
    if constexpr (Sized) return (style.iris_size - pack.iris_size) * (1.0f / pack.iris_size);
    return 0.0f;
}
inline float larger(const Style& style)
{
    return larger(style, of_pack());
}
// The radius of its iris in pixels: the lengths of a style count in it.
inline float iris_radius(const Style& style)
{
    if constexpr (Sized) return Radius * pattern_size() * (1.0f + larger(style));
    return Radius * pattern_size();
}

// Whether the iris of a style is a tall oval: higher than wide. Only the iris of a whole eye is: the pattern alone is
// round in every style, and so is an iris that fills the screen.
constexpr bool has_tall(const Style& style)
{
    return feel::Alive && style.whole_eye && style.iris_tall != 1.0f;
}
// Whether an eye of the build has one: a switch of the build like Sized. A watch without one has nothing of it, and
// its poses are the values that they were (PressedAndTall, below).
inline constexpr bool Tall = Live || std::any_of(All.begin(), All.end(), has_tall);
// By which part the iris of a whole eye of a style is higher than wide.
constexpr float taller(const Style& style)
{
    if constexpr (Tall) return has_tall(style) ? style.iris_tall - 1.0f : 0.0f;
    return 0.0f;
}

}  // namespace styles

/**
 * @brief A number of a pose in a build that has no use for it: nothing at all, which reads as zero. So a pose can name
 * what only some builds have, and the others hold and copy nothing for it.
 */
struct NoNumber {
    constexpr operator float() const
    {
        return 0.0f;
    }
    constexpr bool operator==(const NoNumber&) const = default;
};

// A number of a pose that only a build with such eyes holds.
using SizeNumber = std::conditional_t<styles::Sized, float, NoNumber>;

/**
 * @brief The press of a pose with the height of its iris beside it, in a build with tall irises.
 *
 * It stands where a pose has its number `press`, and whoever reads or writes that number reads and writes a float,
 * as in every other build. The second number says of the height what a pose of its kind has to say. In the pose of
 * the life (InLife): how much of its height the eye has, 0..1, as `sized` says of its size. In the pose of a ball
 * (InBall): by which part its iris is higher than wide, which the screen works out from that and from the style of
 * the eye. The two are different types, so that the press of one pose given to the other takes the press alone.
 *
 * It is not a member of its own in the pose because of the watch as it comes. Its compiler lays out a value with a
 * member that holds nothing in another way than a value without it, as the size of single eyes showed, so a number
 * that only some builds have cannot be a member that the others hold empty. A line of the preprocessor, as `sized`
 * has one, cannot decide it either: a build with one style can be tall, and the preprocessor does not see whether
 * it is. So a build without a tall iris has the plain float here, token for token, and keeps its objects; a build
 * with one is among the tests, and a line that this pair does not carry does not build there.
 */
template <typename In>
struct PressedAndTall {
    float press  = 0.0f;  // A lid presses the ball: it is this part flatter from above, and that much lower.
    float taller = 0.0f;  // Of the height: see above. The ball is stretched by it, and no lower for it.

    constexpr PressedAndTall() = default;
    constexpr PressedAndTall(float pressed) : press(pressed) {}
    // Of a pose of the other kind only the press is taken: its second number says something else.
    template <typename Other>
    constexpr PressedAndTall(const PressedAndTall<Other>& other) : press(other.press)
    {
    }
    constexpr operator float() const
    {
        return press;
    }
    // Who writes how far the ball is pressed leaves its height alone,
    constexpr PressedAndTall& operator=(float pressed)
    {
        press = pressed;
        return *this;
    }
    // and so does who takes a part of the press, as the end of all that an eye does.
    constexpr PressedAndTall& operator*=(float part)
    {
        press *= part;
        return *this;
    }
    bool operator==(const PressedAndTall&) const = default;
    // Beside a float it is its first number, as when it is read.
    constexpr bool operator==(float pressed) const
    {
        return press == pressed;
    }
};
struct InLife;
struct InBall;
// What the pose of the life has for its number `press`, and what the pose of a ball has.
using PressedInLife = std::conditional_t<styles::Tall, PressedAndTall<InLife>, float>;
using PressedInBall = std::conditional_t<styles::Tall, PressedAndTall<InBall>, float>;

// What a pose says of the height of its iris, and telling a pose that. In a build without tall irises there is
// nothing to tell.
template <typename Pose>
constexpr float taller_of(const Pose& pose)
{
    if constexpr (styles::Tall)
        return pose.press.taller;
    else
        return 0.0f;
}
template <typename Pose>
constexpr void heighten(Pose& pose, float by)
{
    if constexpr (styles::Tall) pose.press.taller = by;
}

// How much of its own size an eye has while its white comes: all of it with the first part of the white, feel::SizeIn,
// behind the lids of its first blink. The life says so in every pose that does not end, and whoever writes a pose by
// hand asks here. In a build without such eyes there is nothing to say. An eye with a tall iris has as much of its
// height: with all of the white the open eye would be seen to stretch.
template <typename Pose>
constexpr void size_with_white(Pose& pose)
{
    if constexpr (styles::Sized) pose.sized = std::min(pose.white * (1.0f / feel::SizeIn), 1.0f);
    if constexpr (styles::Tall) heighten(pose, std::min(pose.white * (1.0f / feel::SizeIn), 1.0f));
}
// And where all that the eye does ends, at a key: its size goes with the rest, by even steps, and the eye is the
// pattern again when the end is through. So much of the end is left, 1..0. Its height goes the same way.
template <typename Pose>
constexpr void end_size(Pose& pose, float left)
{
    if constexpr (styles::Sized) pose.sized *= left;
    if constexpr (styles::Tall) heighten(pose, taller_of(pose) * left);
}

// By which part a whole eye is larger than the pattern, in the pose of its ball and of its lids: tells a pose that.
template <typename Pose>
constexpr void enlarge(Pose& pose, float by)
{
    if constexpr (styles::Sized) pose.larger = by;
}

}  // namespace eyes

// A pose of a ball or of lids has the line EYES_MAY_BE_LARGER among its numbers, and from then on the member `larger`;
// the pose of the life has the line EYES_HAS_ITS_SIZE, and the member `sized`. Each is a line and not a member that is
// written out, because of the build with one style: the compiler of the watch lays out a value with a member that
// holds nothing in another way than a value without it, and the code of the watch as it comes would no longer be byte
// for byte what was measured. There the number belongs to no value at all. A pack with styles for single eyes has it
// as a member: one that holds nothing, until one of those styles has a size.
#if EYES_SLOTS == 0 && !defined(EYES_STYLES_LIVE)
#define EYES_MAY_BE_LARGER static constexpr ::eyes::NoNumber larger{};
#define EYES_HAS_ITS_SIZE  static constexpr ::eyes::NoNumber sized{};
#else
#define EYES_MAY_BE_LARGER [[no_unique_address]] ::eyes::SizeNumber larger{};
#define EYES_HAS_ITS_SIZE  [[no_unique_address]] ::eyes::SizeNumber sized{};
#endif
