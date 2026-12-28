/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "outline.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

// What a file of styles/ says, as one value: the engine holds a style so, and draws from nothing else. A file is one
// way to write it; styles.h makes the values of a build from the files that its pack names.
//
// One line for each number of a style: its number in the table of fields, which is never used for anything else; its
// type; its name in the value; its name in a file of styles/, and the engine's own number, as a file says it; how the
// value has what a file says; its unit, the least and the greatest that it may be, and what it is. The value, its
// table, the engine's own numbers and the reading of a file are all made from these lines, so they cannot disagree.
// The outline comes before them, and is not in the list: it is two corners and seven arcs.
//
// A new number is a new line, at the end and with the next number of the table: its own number of the engine is the one
// that means "as before", and no file of styles/ has to change.
#define EYES_AS_WRITTEN(value) value
#define EYES_OF_SCREEN(pixels) ((pixels) / ::eyes::Radius)  // A file says pixels of the screen, the value parts of its radius.
#define EYES_STYLE_NUMBERS(number)                                                                                     \
    number(10, float, iris_size, IrisSize, 0.42f, EYES_AS_WRITTEN, Screen, 0.15f, 0.76f,                               \
           "The radius of the iris: the eye is so much longer than it")                                               \
    number(11, float, upper_rest, UpperRest, 0.19f, EYES_AS_WRITTEN, Part, 0.01f, 0.95f,                               \
           "Where the upper lid rests: 0 wide open, 1 shut. There it lies on its arc of rest")                         \
    number(12, float, lower_rest, LowerRest, 0.40f, EYES_AS_WRITTEN, Part, 0.01f, 0.95f,                               \
           "Where the lower lid rests")                                                                                \
    number(13, float, upper_wide, UpperWide, 0.00f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                 \
           "The upper lid in the stare")                                                                               \
    number(14, float, lower_wide, LowerWide, 0.00f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                 \
           "The lower lid in the stare")                                                                               \
    number(15, float, upper_alert, UpperAlert, 0.19f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                               \
           "The upper lid in a fight, and for a while after it")                                                       \
    number(16, float, lower_alert, LowerAlert, 0.40f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                               \
           "The lower lid in a fight, and for a while after it")                                                       \
    number(17, float, upper_bored, UpperBored, 0.19f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                               \
           "The upper lid of an eye that has lost interest")                                                           \
    number(18, float, lower_bored, LowerBored, 0.40f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                               \
           "The lower lid of an eye that has lost interest")                                                           \
    number(19, float, lid_follow, LidFollow, 0.60f, EYES_AS_WRITTEN, Part, 0.0f, 1.5f,                                 \
           "The upper lid goes this part of the way up and down with the look")                                        \
    number(20, float, lower_follow, LowerFollow, 0.30f, EYES_AS_WRITTEN, Part, 0.0f, 1.5f,                             \
           "The lower lid goes this part of the way up and down with the look")                                        \
    number(21, float, shadow_deep, ShadowDeep, 0.20f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                               \
           "The shadow of the upper lid reaches so far below it where it is deepest")                                  \
    number(22, float, shadow_out, ShadowOut, 0.00f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                 \
           "The edge of the shadow turns this part of the way further towards the outer corner than the lid")          \
    number(23, float, shadow_light, ShadowLight, 0.77f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                             \
           "The shadow leaves this much of the light")                                                                 \
    number(24, float, look_wide, LookWide, 0.85f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                   \
           "As far to a side as the look goes")                                                                        \
    number(25, float, look_up, LookUp, 0.26f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                       \
           "As far up as a calm eye looks")                                                                            \
    number(26, float, look_down, LookDown, 0.32f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                   \
           "As far down as a calm eye looks")                                                                          \
    number(27, float, fight_up, FightUp, 0.50f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                     \
           "As far up as the look goes in a fight")                                                                    \
    number(28, float, fight_down, FightDown, 0.48f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                 \
           "As far down as the look goes in a fight")                                                                  \
    number(29, Rgb, white, White, (::eyes::Rgb{200, 204, 200}), EYES_AS_WRITTEN, Colour, 0.0f, 255.0f,                 \
           "The white around the iris: one colour of the panel, red and blue in steps of 8, green in steps of 4")     \
    number(30, bool, whole_eye, WholeEye, true, EYES_AS_WRITTEN, None, 0.0f, 1.0f,                                     \
           "Off: no light beside the iris, which is still the round pattern between its lids")                        \
    number(31, float, rim_line, RimLine, 0.0f, EYES_OF_SCREEN, Screen, 0.0f, 0.05f,                                    \
           "The clean black line around the iris, where the white is")                                                \
    number(32, float, ball_deep, BallDeep, 1.55f, EYES_AS_WRITTEN, Iris, 1.0f, 4.0f,                                   \
           "From the middle of the ball to the rim of the iris: less turns it more")                                   \
    number(33, float, ball_bowl, BallBowl, -0.10f, EYES_AS_WRITTEN, Iris, -0.5f, 0.5f,                                 \
           "The middle of the iris lies so far behind its rim: before it, a dome, if below zero")                      \
    number(34, float, ball_most, BallMost, 0.82f, EYES_AS_WRITTEN, Part, 0.0f, 0.95f,                                  \
           "The sine of the angle that the ball turns at most")                                                        \
    number(35, float, press_most, PressMost, 0.030f, EYES_AS_WRITTEN, Part, 0.0f, 0.2f,                                \
           "A shut lid presses the ball flat by this part")                                                            \
    number(36, float, press_drop, PressDrop, 1.2f, EYES_AS_WRITTEN, Times, 0.0f, 4.0f,                                 \
           "A pressed ball is pushed down by so many times what it is pressed flat")                                   \
    number(40, Rgb, lid_line, LidLine, (::eyes::Rgb{0, 0, 0}), EYES_AS_WRITTEN, Colour, 0.0f, 255.0f,                  \
           "The line along the lids: one colour of the panel, red and blue in steps of 8, green in steps of 4")        \
    number(41, float, upper_line_in, UpperLineIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                             \
           "How wide the line of the upper lid is at the inner corner")                                                \
    number(42, float, upper_line, UpperLine, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                                  \
           "How wide the line of the upper lid is half way between the corners")                                       \
    number(43, float, upper_line_out, UpperLineOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                           \
           "How wide the line of the upper lid is at the outer corner")                                                \
    number(44, float, lower_line_in, LowerLineIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                             \
           "How wide the line of the lower lid is at the inner corner")                                                \
    number(45, float, lower_line, LowerLine, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                                  \
           "How wide the line of the lower lid is half way between the corners")                                       \
    number(46, float, lower_line_out, LowerLineOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 1.0f,                           \
           "How wide the line of the lower lid is at the outer corner")                                                \
    number(47, float, tip_in, TipIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                          \
           "The line runs out to a point so far beyond the inner corner")                                              \
    number(48, float, tip_out, TipOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                        \
           "The line runs out to a point so far beyond the outer corner")                                              \
    number(49, float, tip_out_drop, TipOutDrop, 0.0f, EYES_AS_WRITTEN, Iris, -1.0f, 1.0f,                              \
           "That point lies so much lower than half way between the two lids: higher, if below zero")                  \
    number(50, Rgb, skin, Skin, (::eyes::Rgb{0, 0, 0}), EYES_AS_WRITTEN, Colour, 0.0f, 255.0f,                         \
           "The skin around the eye, beyond the lids and their line: black is the night, as without it")               \
    number(51, float, skin_full, SkinFull, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 8.0f,                                    \
           "The skin has its full tone so far from the middle of the screen")                                          \
    number(52, float, skin_end, SkinEnd, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 8.0f,                                      \
           "And from there it fades into the night, which begins so far from the middle: 0 is no skin")                \
    number(53, float, lower_line_shut, LowerLineShut, 1.0f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                         \
           "So much of the width of the line of the lower lid is left when the upper one is shut")                     \
    number(54, float, iris_tall, IrisTall, 1.0f, EYES_AS_WRITTEN, Times, 1.0f, 1.4f,                                   \
           "The iris of a whole eye is so many times as high as wide: a tall oval, if above 1")                        \
    number(61, Rgb, lid_shade, LidShade, (::eyes::Rgb{0, 0, 0}), EYES_AS_WRITTEN, Colour, 0.0f, 255.0f,                \
           "The shade around the line of the lids, on the skin: one colour of the panel, no lighter than the skin")    \
    number(62, float, upper_shade_in, UpperShadeIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                           \
           "The shade reaches so far above the line of the upper lid at the inner corner")                             \
    number(63, float, upper_shade, UpperShade, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                \
           "The shade reaches so far above the line of the upper lid half way between the corners")                    \
    number(64, float, upper_shade_out, UpperShadeOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                         \
           "The shade reaches so far above the line of the upper lid at the outer corner")                             \
    number(65, float, lower_shade_in, LowerShadeIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                           \
           "The shade reaches so far below the line of the lower lid at the inner corner")                             \
    number(66, float, lower_shade, LowerShade, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                                \
           "The shade reaches so far below the line of the lower lid half way between the corners")                    \
    number(67, float, lower_shade_out, LowerShadeOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 2.0f,                         \
           "The shade reaches so far below the line of the lower lid at the outer corner")                             \
    number(68, float, shade_in, ShadeIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 4.0f,                                      \
           "The shade goes on so far beyond the inner corner, and is round there")                                     \
    number(69, float, shade_out, ShadeOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 4.0f,                                    \
           "The shade goes on so far beyond the outer corner, and is round there")                                     \
    number(70, float, fold, Fold, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 0.5f,                                             \
           "How wide the fold above the upper lid is, a line in the colour of LidLine on the skin: 0 is no fold")      \
    number(71, float, fold_away, FoldAway, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 3.0f,                                    \
           "The fold lies so far above the line of the upper lid, and goes with it")                                   \
    number(72, float, fold_in, FoldIn, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 4.0f,                                        \
           "The fold ends so far before the inner corner")                                                             \
    number(73, float, fold_out, FoldOut, 0.0f, EYES_AS_WRITTEN, Iris, 0.0f, 4.0f,                                      \
           "The fold ends so far before the outer corner")                                                             \
    number(74, bool, even_30, Even30, false, EYES_AS_WRITTEN, None, 0.0f, 1.0f,                                        \
           "On: 30 pictures a second in all that this eye does, for one whose calm pictures are late at 59")           \
    number(75, float, breath_time, BreathTime, 5.2f, EYES_AS_WRITTEN, Seconds, 0.5f, 60.0f,                            \
           "The light of the iris swells and fades once in this time")                                                 \
    number(76, float, breath_deep, BreathDeep, 0.16f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                               \
           "It loses this part of its light then: 0 is an even light")                                                 \
    number(77, float, breath_lag, BreathLag, 0.30f, EYES_AS_WRITTEN, Part, -1.0f, 1.0f,                                \
           "The rim is this part of a breath behind the middle: ahead of it, if below zero")                           \
    number(78, float, glow_light, GlowLight, 0.30f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                 \
           "An iris that glows is lighter by this part")                                                               \
    number(79, float, glow_heat, GlowHeat, 0.30f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                   \
           "And its colour goes this part of the way to white where it is brightest")                                  \
    number(80, float, halo_light, HaloLight, 0.85f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                 \
           "The white has this part of the light of the glow at the rim of the iris: 0 is no halo on it")              \
    number(81, float, halo_tint, HaloTint, 0.25f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                   \
           "And it goes this part of the way to the colour of the light besides")                                      \
    number(82, float, halo_reach, HaloReach, 0.85f, EYES_AS_WRITTEN, Iris, 0.05f, 2.0f,                                \
           "The halo ends so far from the rim of the iris")                                                            \
    number(83, float, halo_night, HaloNight, 0.42f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                 \
           "Beyond a lid the halo has this part of its light: 0 is no halo there")                                     \
    number(84, Rgb, blood_colour, BloodColour, (::eyes::Rgb{126, 10, 14}), EYES_AS_WRITTEN, Colour, 0.0f, 255.0f,      \
           "What runs down from the lower lid: blood, or tears")                                                       \
    number(85, uint8_t, blood_streaks, BloodStreaks, 2, EYES_AS_WRITTEN, None, 1.0f, 4.0f,                             \
           "It runs in so many streaks")                                                                               \
    number(86, float, blood_left, BloodLeft, -1.12f, EYES_AS_WRITTEN, Iris, -3.0f, 3.0f,                               \
           "The middle of the streak furthest to the left: others stand evenly between the two")                       \
    number(87, float, blood_left_wide, BloodLeftWide, 0.26f, EYES_AS_WRITTEN, Iris, 0.05f, 1.0f,                       \
           "How wide that streak is")                                                                                  \
    number(88, float, blood_right, BloodRight, 1.42f, EYES_AS_WRITTEN, Iris, -3.0f, 3.0f,                              \
           "The middle of the one furthest to the right, which runs first: a single one stands here")                  \
    number(89, float, blood_right_wide, BloodRightWide, 0.34f, EYES_AS_WRITTEN, Iris, 0.05f, 1.0f,                     \
           "How wide that streak is")                                                                                  \
    number(90, float, round, Round, 0.0f, EYES_AS_WRITTEN, Part, 0.0f, 1.0f,                                           \
           "How round the opening ends: 0 has two corners, 1 none. An opening as high as it is wide is a circle then")

namespace eyes {

// The engine's own numbers, as a file of styles/ says them: what a style leaves out is found here. They are those of
// nobody: a level, symmetric eye without a mood and without a line. styles/plain.h says the same, and why.
namespace styles {
inline constexpr Outline Shape = {-2.25f, 0.10f, 2.25f, 0.10f,
                                  {0.00f, -3.25f, 1.00f}, {0.00f, 2.90f, 1.00f},
                                  {0.00f, -1.60f, 1.00f}, {0.00f, 1.86f, 1.00f},
                                  {0.00f, -0.90f, 1.00f}, {0.00f, 1.50f, 1.00f},
                                  {0.00f, 1.60f, 1.00f}};
#define EYES_ONE(number, type, name, Name, own, read, unit, least, greatest, text) inline constexpr type Name = own;
    EYES_STYLE_NUMBERS(EYES_ONE)
#undef EYES_ONE
}  // namespace styles

/**
 * @brief What an eye looks like around its pattern: the outline of its lids and where they stand, the shadow under
 * the upper one, how far the look goes, the white, and the ball behind the iris. Plain numbers, and nothing else.
 *
 * Lengths are parts of the radius of the iris, or of the radius of the screen where the table of fields says so: no
 * number is a count of pixels. A value without anything written in it is the style of the engine.
 */
struct Style {
    Outline shape = faced(styles::Shape);
#define EYES_ONE(number, type, name, Name, own, read, unit, least, greatest, text) type name = read(own);
    EYES_STYLE_NUMBERS(EYES_ONE)
#undef EYES_ONE
};

// The style that the numbers of a file give: written in a namespace, it takes each of them from there, or from the
// nearest one around it that has it.
#define EYES_STYLE_READ(number, type, name, Name, own, read, unit, least, greatest, text) read(Name),
#define EYES_STYLE_HERE                                                                                                \
    ::eyes::Style                                                                                                      \
    {                                                                                                                  \
        ::eyes::faced(Shape), EYES_STYLE_NUMBERS(EYES_STYLE_READ)                                                      \
}

/**
 * @brief The table of the fields of a style: for each its number, name, type, unit, the least and the greatest that
 * it may be, where it lies in the value, and a line of text. What reads a style from bytes or writes it, checks its
 * ranges, or shows it to somebody who adjusts it, is a loop over this table. The default of a field is what a
 * Style{} has at its place.
 */
struct StyleField {
    enum class Type : uint8_t {
        Number,  // One float.
        Flag,    // One byte: 0 or 1.
        Colour,  // Three bytes: red, green, blue.
        Point,   // Two floats: to the right, and down. Or down, for each of the two corners.
        Arc,     // Three floats: the point that pulls a lid, and how hard. The range is that of the point.
        Count,   // One byte: a whole number.
    };
    enum class Unit : uint8_t {
        None,
        Iris,    // Parts of the radius of the iris.
        Screen,  // Parts of the radius of the screen.
        Part,    // Parts of one.
        Times,   // So many times something else.
        Colour,  // 0 to 255 for each of red, green and blue.
        Seconds,
    };
    uint16_t number;
    const char* name;
    Type type;
    Unit unit;
    float least, greatest;
    uint16_t place;  // In the value, in bytes.
    const char* text;

    // How many bytes of the value it is.
    constexpr int size() const
    {
        return type == Type::Number ? 4 : bytes() ? numbers() : type == Type::Point ? 8 : 12;
    }
    // Whether its numbers are bytes, and not floats.
    constexpr bool bytes() const
    {
        return type == Type::Flag || type == Type::Colour || type == Type::Count;
    }
    // How many numbers it has, each of them in its range.
    constexpr int numbers() const
    {
        return type == Type::Colour || type == Type::Arc ? 3 : type == Type::Point ? 2 : 1;
    }
};

inline constexpr float PullLeast = 0.05f, PullMost = 8.0f;  // Of how hard an arc is pulled, in every style.

// The size of the iris (field 10) has rules beyond the range of its field. Who builds a pack and who reads one from a
// file both ask them here, so that the two cannot disagree.
namespace styles {
// The style of a pack gives its size to the round pattern, which can be so small and so large. Below the least the
// pattern has no room for the edges of its shapes: MaxLinks in engine/view/eye_raster.h has to be 3200 at least. Above
// the greatest the light around the iris would not end before the corner of the screen: engine/view/iris.h.
inline constexpr float PackSizeLeast = 0.27f, PackSizeMost = 0.76f;
// A style for single eyes may say a smaller size than that of its pack: this part of it at the least. The pattern of
// such an eye stands alone at the size of the pack until its first blink. At this part the eye that opens is still as
// wide from corner to corner as the pattern that closed; a smaller one reads as another eye, not as one that blinked.
inline constexpr float OwnSizeLeast = 0.6f;

constexpr bool pack_size_fits(const Style& pack)
{
    return pack.iris_size >= PackSizeLeast && pack.iris_size <= PackSizeMost;
}
// What the engine can draw of the size of a style for single eyes, beside the style of its pack.
enum class SizeOf { Fine, Larger, Small, NoWhite };
constexpr SizeOf size_of(const Style& pack, const Style& one)
{
    if (one.iris_size == pack.iris_size) return SizeOf::Fine;
    // Only a whole eye has a ball that can be of another size than the pattern.
    if (!one.whole_eye) return SizeOf::NoWhite;
    // The room for the edges of an eye, and the tables of its rim and its halo, are those of the pattern.
    if (one.iris_size > pack.iris_size) return SizeOf::Larger;
    // A size is written to the thousandth: one that is at the least as it is written is not below it.
    if (one.iris_size < OwnSizeLeast * pack.iris_size - 0.0005f) return SizeOf::Small;
    return SizeOf::Fine;
}

// The light around an iris (field 82) has to end before the tables of its colours do: engine/view/iris.h. They are made
// for the size of the pack. So many radii of the screen from the middle it may go: an iris of the largest size has room
// for a halo of 0.85.
inline constexpr float HaloMost = PackSizeMost * 1.85f;
constexpr bool halo_fits(float pack_size, const Style& one)
{
    return pack_size * (1.0f + one.halo_reach) <= HaloMost + 0.0005f;
}

// Two streaks of blood (fields 85 to 89) leave the lid in a bow each, and these need this much room between them.
inline constexpr float BloodApart = 0.3f;
constexpr bool blood_fits(const Style& one)
{
    if (one.blood_streaks < 2) return true;
    const float step = (one.blood_right - one.blood_left) / float(one.blood_streaks - 1);
    return step - std::max(one.blood_left_wide, one.blood_right_wide) >= BloodApart - 0.0005f;
}
// An opening ends in two corners, with the points of the line beyond them, or it ends round, and the line goes round it.
constexpr bool ends_fit(const Style& style)
{
    return style.round == 0.0f || (style.tip_in == 0.0f && style.tip_out == 0.0f && style.tip_out_drop == 0.0f);
}
}  // namespace styles

namespace styles {
constexpr StyleField::Type type_of(float)
{
    return StyleField::Type::Number;
}
constexpr StyleField::Type type_of(bool)
{
    return StyleField::Type::Flag;
}
constexpr StyleField::Type type_of(uint8_t)
{
    return StyleField::Type::Count;
}
constexpr StyleField::Type type_of(Rgb)
{
    return StyleField::Type::Colour;
}
}  // namespace styles

// The rows of the table with their numbers going up, wherever they are written.
template <std::size_t count>
constexpr std::array<StyleField, count> in_order(std::array<StyleField, count> rows)
{
    std::sort(rows.begin(), rows.end(), [](const StyleField& one, const StyleField& other) { return one.number < other.number; });
    return rows;
}

inline constexpr auto StyleFields = in_order(std::to_array<StyleField>({
#define EYES_CORNER(number, name, text)                                                                               \
    {number, #name, StyleField::Type::Point, StyleField::Unit::Iris, -4.0f, 4.0f,                                      \
     uint16_t(offsetof(Style, shape) + offsetof(Outline, name##_x)), text},
#define EYES_ARC(number, name, text)                                                                                  \
    {number, #name, StyleField::Type::Arc, StyleField::Unit::Iris, -16.0f, 16.0f,                                      \
     uint16_t(offsetof(Style, shape) + offsetof(Outline, name)), text},
#define EYES_ROWS(number, name, text)                                                                                 \
    {number, #name, StyleField::Type::Point, StyleField::Unit::Iris, -1.0f, 1.0f,                                      \
     uint16_t(offsetof(Style, shape) + offsetof(Outline, name)), text},
    EYES_CORNER(1, inner, "The corner of the eye at the left of the screen, from where the iris rests")
    EYES_CORNER(2, outer, "The corner at the right")
    EYES_ARC(3, wide_upper, "The upper lid wide open")
    EYES_ARC(4, wide_lower, "The lower lid wide open")
    EYES_ARC(5, rest_upper, "The upper lid as it rests")
    EYES_ARC(6, rest_lower, "The lower lid as it rests")
    EYES_ARC(7, glare_upper, "The upper lid in the glare")
    EYES_ARC(8, glare_lower, "The lower lid in the glare")
    EYES_ARC(9, shut, "Both lids, shut")
#define EYES_ONE(number, type, name, Name, own, read, unit, least, greatest, text)                                    \
    {number, #name, styles::type_of(type{}), StyleField::Unit::unit, least, greatest, uint16_t(offsetof(Style, name)), text},
    EYES_STYLE_NUMBERS(EYES_ONE)
#undef EYES_ONE
    // The faces of the lids have their numbers in the middle of the others: in_order() puts the rows where they belong.
    EYES_ARC(55, smile_lower, "The lower lid when the eye smiles")
    EYES_ARC(56, smile_shut, "Both lids when it smiles, shut")
    EYES_ARC(57, worried_upper, "The upper lid when the eye is worried")
    EYES_ARC(58, angry_upper, "The upper lid when the eye is angry")
    EYES_ROWS(59, smile_corners, "So much further down the corners are in a smile, that at the left and that at the right")
    EYES_ROWS(60, worried_corners, "The same when the eye is worried")
#undef EYES_CORNER
#undef EYES_ARC
#undef EYES_ROWS
}));

}  // namespace eyes
