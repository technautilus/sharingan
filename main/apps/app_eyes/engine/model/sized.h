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

namespace styles {

// Whether a style has a size of its own: another one than the pattern of the pack. Where the iris fills the screen
// (feel::Alive is off) there is no size at all.
constexpr bool has_size(const Style& style)
{
    return feel::Alive && style.iris_size != All[0].iris_size;
}
// Whether an eye of the build has one. A watch whose eyes are all of one size has nothing of what follows from it: no
// number in a pose, and no line of code. A switch of the build like Lined and Skinned (engine/view/lid_line.h, skin.h).
inline constexpr bool Sized = std::any_of(All.begin(), All.end(), has_size);

// By which part the whole eye of a style is larger than the pattern. It is smaller: the part is below zero.
constexpr float larger(const Style& style)
{
    if constexpr (Sized) return style.iris_size * (1.0f / All[0].iris_size) - 1.0f;
    return 0.0f;
}
// The radius of its iris in pixels: the lengths of a style count in it.
constexpr float iris_radius(const Style& style)
{
    if constexpr (Sized) return Radius * feel::Size * (1.0f + larger(style));
    return Radius * feel::Size;
}


// Whether the iris of a style is a tall oval: higher than wide. Only the iris of a whole eye is: the pattern alone is
// round in every style, and so is an iris that fills the screen.
constexpr bool has_tall(const Style& style)
{
    return feel::Alive && style.whole_eye && style.iris_tall != 1.0f;
}
// Whether an eye of the build has one: a switch of the build like Sized. A watch without one has nothing of it, and
// the pose of its ball is the value that it was (engine/view/eyeball.h).
inline constexpr bool Tall = std::any_of(All.begin(), All.end(), has_tall);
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

// How much of its own size an eye has while its white comes: all of it with the first part of the white, feel::SizeIn,
// behind the lids of its first blink. The life says so in every pose that does not end, and whoever writes a pose by
// hand asks here. In a build without such eyes there is nothing to say.
template <typename Pose>
constexpr void size_with_white(Pose& pose)
{
    if constexpr (styles::Sized) pose.sized = std::min(pose.white * (1.0f / feel::SizeIn), 1.0f);
}
// And where all that the eye does ends, at a key: its size goes with the rest, by even steps, and the eye is the
// pattern again when the end is through. So much of the end is left, 1..0.
template <typename Pose>
constexpr void end_size(Pose& pose, float left)
{
    if constexpr (styles::Sized) pose.sized *= left;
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
#if EYES_SLOTS == 0
#define EYES_MAY_BE_LARGER static constexpr ::eyes::NoNumber larger{};
#define EYES_HAS_ITS_SIZE  static constexpr ::eyes::NoNumber sized{};
#else
#define EYES_MAY_BE_LARGER [[no_unique_address]] ::eyes::SizeNumber larger{};
#define EYES_HAS_ITS_SIZE  [[no_unique_address]] ::eyes::SizeNumber sized{};
#endif
