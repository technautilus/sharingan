/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The sizes of single eyes (engine/model/sized.h, styles/styles.h). Built for the watch as it comes and for every pack,
// whose eyes are all of one size, and for the pack of the tests whose eyes have three (tests/packs/three_sizes,
// tools/eyes_preview/CMakeLists.txt). What must hold:
//
//   - What a pack may ask: a single eye is as large as the pattern of its pack or smaller, down to 0.6 of it, and
//     only a whole eye has a size of its own.
//   - A build whose eyes are all of one size holds nothing for a size: no pose has a number for it.
//   - All that is seen of a ball with a size is what is seen of the same ball without one, that many times as large
//     around the middle of the screen.
//   - The pattern alone is that of the pack: without its white, an eye with a size of its own is drawn pixel for pixel
//     as with the style of the pack.
//   - With its white the eye has its size, and so has all that counts in radii of the iris: the ball, the lids, the
//     line along them, the skin around them and the blood below them. The black line around the iris is as wide on
//     the screen as its style says, whatever the size.
//   - How much of its own size an eye has is a number of its pose, and the drawing reads that and not the white. The
//     life says it: all of the size with the first part of the white, feel::SizeIn, and at a key it goes with all else
//     that ends, by even steps. The eye is never larger than the pattern.
//   - What the panel shows is the picture, in every strip, while such an eye comes, fights, rests and goes.
//
//     eye_sizes_test pictures <file> <first> <each>
//     eye_sizes_test alike    <file> <first> <each>
//     eye_sizes_test sums <first> <each>
//
// The first writes posed pictures of the eye at a place, and of every <each>th from there, into a file. The second
// draws the same pictures and says how near they are to those of the file. An eye of the pack with three sizes is the
// eye of a pack whose only style is its own, as near as a pattern that is drawn smaller on its ball is to one that
// was made for that size: the tests eye_sizes_alike_* compare the two builds (tests/alike_pictures.cmake).
//
// The third says each of these pictures as a number: the build that is given the styles of that pack while it runs
// draws the same ones to the pixel, also the blood (tests/same_output.cmake).
//
// With EYES_SAY in the environment the test prints what it measured of each eye.
#include "eye_pictures.h"
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <type_traits>

using namespace eyes;

namespace {

constexpr float Middle = ScreenSize * 0.5f;
constexpr int Sub      = Lids::Sub;

const Style& style_of(int eye)
{
    return styles::of(designs()[eye]);
}

// The first eye of the build with this style that has a white around its iris: below zero if there is none. An eye
// whose rings go on to the corners has no white.
int eye_with(const Style& style)
{
    for (int eye = 0; eye < int(designs().size()); ++eye)
        if (&style_of(eye) == &style && style.whole_eye && designs()[eye].white) return eye;
    return -1;
}

// A pixel of the panel as the three numbers of a colour that the panel has.
Rgb colour(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {uint8_t((c >> 11) << 3), uint8_t((c >> 5 & 63) << 2), uint8_t((c & 31) << 3)};
}

// How light a pixel is, whatever its colour: a ball may be brown, and an iris blue.
int light(uint16_t swapped)
{
    const Rgb pixel = colour(swapped);
    return std::max({pixel.r, pixel.g, pixel.b});
}

void a_pack_may_ask()
{
    using styles::size_of;
    using styles::SizeOf;
    const Style pack{};
    const auto sized = [&](float times, bool whole = true) {
        Style one     = pack;
        one.iris_size = times * pack.iris_size;
        one.whole_eye = whole;
        return one;
    };
    need(size_of(pack, pack) == SizeOf::Fine && size_of(pack, sized(1.0f, false)) == SizeOf::Fine,
         "a style with the size of the pack's is drawn, with a white or without");
    need(size_of(pack, sized(0.99f)) == SizeOf::Fine && size_of(pack, sized(0.75f)) == SizeOf::Fine &&
             size_of(pack, sized(styles::OwnSizeLeast)) == SizeOf::Fine,
         "a single eye may be smaller than the pattern of its pack, down to the least part of it");
    need(size_of(pack, sized(1.01f)) == SizeOf::Larger, "a single eye that is larger than the pattern of its pack is refused");
    need(size_of(pack, sized(styles::OwnSizeLeast - 0.01f)) == SizeOf::Small && size_of(pack, sized(0.5f)) == SizeOf::Small,
         "a single eye of less than that part of the pattern is refused");
    // As a pack writes them, to the thousandth: 0.276 is 0.6 of 0.46, whatever the last bit of the product says.
    Style large = pack, small = pack;
    large.iris_size = 0.46f;
    small.iris_size = 0.276f;
    need(size_of(large, small) == SizeOf::Fine, "a size at the least as it is written is drawn");
    small.iris_size = 0.275f;
    need(size_of(large, small) == SizeOf::Small, "and one a thousandth below it is refused");
    need(size_of(pack, sized(0.75f, false)) == SizeOf::NoWhite && size_of(pack, sized(1.2f, false)) == SizeOf::NoWhite,
         "a style without the whole eye is refused a size of its own");
    for (const SizeOf what : {SizeOf::Larger, SizeOf::Small, SizeOf::NoWhite})
        need(!styles::sizes_are(what), "the build has no style whose size the engine cannot draw");
    // The style of a pack, whose size the round pattern has.
    const auto of_size = [&](float size) {
        Style one     = pack;
        one.iris_size = size;
        return one;
    };
    need(styles::pack_size_fits(pack) && styles::pack_size_fits(styles::All[0]), "the pattern of the engine and of this build can be drawn");
    need(styles::pack_size_fits(of_size(styles::PackSizeLeast)) && styles::pack_size_fits(of_size(styles::PackSizeMost)),
         "the style of a pack may be as small and as large as the engine says");
    need(!styles::pack_size_fits(of_size(styles::PackSizeLeast - 0.01f)) && !styles::pack_size_fits(of_size(styles::PackSizeMost + 0.01f)),
         "and no smaller or larger");
    // The field of the table holds every size that these rules let through, and no larger one.
    for (const StyleField& field : StyleFields) {
        if (std::string(field.name) != "iris_size") continue;
        need(field.greatest == styles::PackSizeMost && field.least <= styles::OwnSizeLeast * styles::PackSizeLeast,
             "the range of the size in the table of fields is that of the rules");
    }
}

void a_build_holds_what_it_needs()
{
    bool sized = false;
    for (const Style& style : styles::All) sized = sized || style.iris_size != styles::All[0].iris_size;
    need(styles::Sized == (sized && feel::Alive), "styles::Sized says whether an eye of the build has a size of its own");
    need(styles::larger(styles::All[0]) == 0.0f && styles::iris_radius(styles::All[0]) == Radius * feel::Size,
         "the style of the pack has the size of the pattern");
    constexpr std::size_t Number = sizeof(float);
    // The height of a tall iris is one number more in the pose of the ball and in that of the life, in a build that has
    // one (eye_tall_test).
    constexpr std::size_t Tall = styles::Tall ? Number : 0;
    if (!styles::Sized) {
        need(sizeof(Eyeball::Pose) == 5 * Number + Tall && sizeof(Lids::Pose) == 6 * Number && sizeof(LidSlopes) == 6 * Number,
             "with one size in the build no pose holds a number for a size");
        need(sizeof(Pose) == 22 * Number + Tall, "and neither does the pose of the life");
        need(std::is_empty_v<SizeNumber>, "with one size in the build a number for a size is nothing at all");
        for (const Style& style : styles::All)
            need(styles::larger(style) == 0.0f && styles::iris_radius(style) == Radius * feel::Size,
                 "with one size in the build every eye has the radius of the pattern, as a constant");
    } else {
        need(sizeof(Eyeball::Pose) == 6 * Number + Tall && sizeof(Lids::Pose) == 7 * Number && sizeof(LidSlopes) == 7 * Number,
             "the pose of the ball, that of the lids, and what the line along the lids is told, each have the size as "
             "one number");
        need(sizeof(Pose) == 23 * Number + Tall, "and so has the pose of the life: how much of its own size the eye has");
        for (const Style& style : styles::All) {
            need(std::fabs(styles::iris_radius(style) - Radius * style.iris_size) < 0.01f,
                 "the iris of a style has the radius that it has in a build whose only style it is");
            need(styles::larger(style) <= 0.0f && styles::larger(style) >= styles::OwnSizeLeast - 1.002f,
                 "no eye is larger than the pattern, or less than the least part of it");
        }
    }
    // With one style in the build the number belongs to no value: the code of the watch as it comes is what it was.
    if (styles::Beside == 0)
        need(!std::is_member_object_pointer_v<decltype(&Eyeball::Pose::larger)> &&
                 !std::is_member_object_pointer_v<decltype(&Lids::Pose::larger)> &&
                 !std::is_member_object_pointer_v<decltype(&LidSlopes::larger)> &&
                 !std::is_member_object_pointer_v<decltype(&Pose::sized)>,
             "with one style in the build the size is no member of a pose");
}

// The styles of the build with a size of their own, each with an eye that has it.
struct Sized {
    const Style* style;
    int eye;
};
std::vector<Sized> sized_styles()
{
    std::vector<Sized> all;
    for (const Style& style : styles::All)
        if (styles::larger(style) != 0.0f && eye_with(style) >= 0) all.push_back({&style, eye_with(style)});
    return all;
}

void the_ball_has_its_size()
{
    const Eyeball::Pose stands[] = {{}, {0.6f, 0.0f}, {-0.4f, 0.3f, 0.2f}, {0.2f, -0.45f, -0.3f, 0.15f},
                                    {0.0f, 0.3f, 0.0f, 0.0f, 0.12f}, {0.7f, 0.2f, 0.4f, -0.1f, 0.05f}};
    for (const Sized& one : sized_styles()) {
        const float times = 1.0f + styles::larger(*one.style);
        for (Eyeball::Pose pose : stands) {
            Eyeball plain, ball;
            plain.wear(designs()[one.eye]), ball.wear(designs()[one.eye]);
            plain.set(pose);
            enlarge(pose, styles::larger(*one.style));
            ball.set(pose);
            need(!pose.plain(), "a ball with a size is not the flat round pattern");
            const auto same = [](float a, float b) { return std::fabs(a - b) < 2e-4f * (1.0f + std::fabs(b)); };
            need(same(ball.middleX(), times * plain.middleX()) && same(ball.middleY(), times * plain.middleY()) &&
                     same(ball.wide(), times * plain.wide()),
                 "the rim of a ball with a size lies that many times as far from the middle of the screen, and is as "
                 "many times as wide: Eyeball::set() gives the size to all that is seen, also to the way a pressing lid "
                 "pushes the ball down");
            for (float u = -1.2f; u <= 1.2f; u += 0.3f) {
                for (float v = -1.2f; v <= 1.2f; v += 0.3f) {
                    const Eyeball::Place was = plain.project(u, v), is = ball.project(u, v);
                    need(same(is.x, times * was.x) && same(is.y, times * was.y),
                         "a point of the iris is seen that many times as far from the middle of the screen");
                    need(std::fabs(ball.seen(is.x, is.y) - plain.seen(was.x, was.y)) < 2e-3f,
                         "and what is seen at that place is what was seen at the place of the ball without a size");
                }
            }
        }
    }
}

void the_pattern_alone_is_the_packs()
{
    // Every eye of a pack may have a style of its own. Then nobody has that of the pack, to be compared with.
    const int packs = eye_with(styles::All[0]);
    if (packs < 0) return;
    Picture own, other;
    for (const Sized& one : sized_styles()) {
        // The same eye twice: in its style, and in that of the pack.
        PosedEye mine(one.eye), theirs(one.eye);
        theirs.iris->wear(designs()[packs]);
        const std::string name = design_file(one.eye);
        mine.draw({}, own, false), theirs.draw({}, other, false);
        need(own == other, "the pattern of " + name + " alone has the size of the pack: it has no size of its own without its white");
        // Without lids there is the pattern alone, whatever its pose says of a white: so it is drawn while it turns.
        mine.draw({.white = 1.0f}, own, false), theirs.draw({.white = 1.0f}, other, false);
        need(own == other, "the pattern of " + name + " without lids has the size of the pack, whatever white its pose has");
        // Under the lids of the first blink, which close over the pattern before any white is there. The two styles of
        // the test differ in nothing but the size.
        for (const Pose& blink : {Pose{.upper = 0.6f, .lower = 0.4f, .press = 0.01f},
                                  Pose{.look = {0.4f, 0.1f}, .upper = 0.3f, .lower = 0.4f, .follow = 0.1f}}) {
            mine.draw(blink, own), theirs.draw(blink, other);
            if (std::memcmp(&one.style->shape, &styles::All[0].shape, sizeof(Outline)) == 0)
                need(own == other, "the lids of the first blink of " + name + " close over a pattern of the size of the pack, and are lids of that size: " "EyeScreen::place() gives a size to a whole eye only");
        }
    }
}

// What can be measured of a whole eye that looks at you with its lids at rest.
struct Measured {
    float seen;             // How far from the middle of the iris a pixel lies that is 60 pixels beside the middle of the screen.
    float inner, outer;     // The corners of the lids: the first and the last column with light, from the middle.
    float upper, lower;     // The lids in the middle column, in pixels from the middle of the screen.
    int line     = 0;       // Pixels of the line along the lids,
    float line_from = 0.0f, line_to = 0.0f;  // and its first and its last column, from the middle: the ends of its tips.
    int shade    = 0;       // Pixels of the shadow of the upper lid on the white, in a column beside the iris.
    float skin   = 0.0f;    // Pixels from the middle of the screen to where the skin ends above it.
    int rim      = 0;       // Pixels of the black line around the iris, beside it,
    bool rimmed  = false;   // and whether one can be seen on the ball of this eye.
    float streak[2][2]{};   // The columns of the two streaks of blood, from the middle: from one, and to another.
};

bool of_the_line(const Style& style, const Rgb& pixel)
{
    const auto near = [](int a, int b) { return std::abs(a - b) <= 8; };
    return near(pixel.r, style.lid_line.r) && near(pixel.g, style.lid_line.g) && near(pixel.b, style.lid_line.b);
}

Measured measure(int eye)
{
    const Style& style = style_of(eye);
    Measured is;
    PosedEye posed(eye);
    Picture picture;
    Pose rest{.upper = style.upper_rest, .lower = style.lower_rest, .white = 1.0f};
    // The skin comes in steps, and not in the picture in which another style is put on.
    for (int i = 0; i < 2 * Skin::Steps; ++i) posed.pose(rest);
    posed.draw(rest, picture);
    is.seen = std::sqrt(posed.raster->seenAt(int(Middle) + 60, int(Middle)));
    int first = ScreenSize, last = 0;
    for (int x = 0; x < ScreenSize; ++x) {
        if (posed.lids->at(x).lower <= posed.lids->at(x).upper) continue;
        first = std::min(first, x), last = std::max(last, x);
    }
    is.inner = first - Middle, is.outer = last + 1 - Middle;
    is.upper = posed.lids->at(int(Middle)).upper / float(Sub) - Middle;
    is.lower = posed.lids->at(int(Middle)).lower / float(Sub) - Middle;
    const float radius = styles::iris_radius(style);
    if (styles::has_line(style)) {
        int from = ScreenSize, to = 0;
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                if (!of_the_line(style, colour(picture[y * ScreenSize + x]))) continue;
                ++is.line;
                from = std::min(from, x), to = std::max(to, x + 1);
            }
        }
        is.line_from = from - Middle, is.line_to = to - Middle;
    }
    // The shadow of the upper lid, where the white lies beside the iris: what is darker than the white there, and has
    // its colour.
    {
        const int column = int(Middle + 1.06f * radius);
        const int top = posed.lids->at(column).upper / Sub, bottom = posed.lids->at(column).lower / Sub;
        int white = 0;
        for (int y = top; y < bottom; ++y) white = std::max(white, light(picture[y * ScreenSize + column]));
        for (int y = top; y < bottom; ++y) {
            const int here = light(picture[y * ScreenSize + column]);
            is.shade += here * 10 > white * 4 && here * 10 < white * 9;
        }
    }
    if constexpr (styles::Skinned) {
        if (styles::has_skin(style)) {
            int y = 0;
            while (y < int(Middle) && brightness(picture[y * ScreenSize + int(Middle)]) == 0) ++y;
            is.skin = Middle - y;
        }
    }
    // The blood: its streaks alone, some way below the lid, where nothing else of it is.
    Pose bleeds  = rest;
    bleeds.blood = {0.3f, 0.75f};
    posed.draw(bleeds, picture);
    for (auto& side : is.streak) side[0] = float(ScreenSize), side[1] = -float(ScreenSize);
    for (int x = 0; x < ScreenSize; ++x) {
        const int below = posed.lids->outer(x).lower / Sub + int(0.4f * radius);
        for (int y = std::max(below, 0); y < ScreenSize; ++y) {
            const Rgb pixel = colour(picture[y * ScreenSize + x]);
            if (pixel.r < 100 || pixel.r > 140 || pixel.g > 24 || pixel.b > 24) continue;
            auto& side = is.streak[x >= int(Middle)];
            side[0] = std::min(side[0], x - Middle), side[1] = std::max(side[1], x + 1 - Middle);
            break;
        }
    }
    // The black line around the iris, in the row through the middle, without the lids: from the white inwards. The iris
    // is a light one without shapes here, so that the line is told from any iris. What is darker than half of the
    // white, which may be a dark ball, is the line. On a black ball nobody sees one.
    EyeDesign design = designs()[eye];
    design.inner = design.middle = design.outer = {240, 240, 240};
    design.contours = {}, design.rings = {}, design.stops = {};
    design.pupil = design.core_in = design.core_out = 0.0f;
    posed.figure.put(design, 0.0f);
    posed.iris->show(design);
    posed.bare = true;
    posed.draw(rest, picture);
    const uint16_t* const row = &picture[int(Middle) * ScreenSize];
    const int ball            = std::max({style.white.r, style.white.g, style.white.b});
    int x = int(Middle + radius + 12.0f);
    need(light(row[x]) * 5 >= ball * 3, std::string("beside the iris of ") + design_file(eye) + " lies its white");
    if (ball < 16) return is;
    while (x > int(Middle) && light(row[x]) * 2 > ball) --x;  // The white, and the pixel that its edge runs through.
    for (; x > int(Middle) && light(row[x]) * 2 <= ball; --x) ++is.rim;
    is.rimmed = true;
    return is;
}

void the_whole_eye_has_its_size()
{
    // Where no eye with a white has the style of the pack, there is nothing to compare the others with. What they are
    // by themselves is asked of them all the same.
    const int packs      = eye_with(styles::All[0]);
    const Style& pack   = styles::All[0];
    const Measured whole = packs < 0 ? Measured{} : measure(packs);
    const float pattern = Radius * feel::Size;
    // What the test measures holds for the eye of the pack's style, whose size is that of the pattern.
    need(packs < 0 || std::fabs(whole.seen - 60.5f) < 0.6f,
         "a whole eye of the size of the pattern is seen as the pattern is drawn");
    if (std::getenv("EYES_SAY") != nullptr)
        std::printf("pattern: line %d from %.1f to %.1f, shade %d, rim %d, skin %.1f\n", whole.line, whole.line_from, whole.line_to, whole.shade, whole.rim, whole.skin);
    need(std::fabs(whole.rim - pack.rim_line * Radius) <= 1.0f || pack.rim_line == 0.0f || !whole.rimmed,
         "the black line around the iris is as wide as the style of the pack says: " + std::to_string(whole.rim) +
             " pixels");
    for (const Sized& one : sized_styles()) {
        const Style& style   = *one.style;
        const std::string of = std::string(" of ") + design_file(one.eye);
        const float times    = 1.0f + styles::larger(style), radius = styles::iris_radius(style);
        const Measured is    = measure(one.eye);
        if (std::getenv("EYES_SAY") != nullptr)
            std::printf("%s, %.3f times: line %d from %.1f to %.1f, shade %d, rim %d, skin %.1f\n", design_file(one.eye), times, is.line, is.line_from, is.line_to, is.shade, is.rim, is.skin);
        need(std::fabs(is.seen * times - 60.5f) < 0.6f,
             "the ball" + of + " is drawn at the size of its style: EyeScreen::place() tells its pose by which part it is "
             "larger than the pattern, and Eyeball::set() draws it so");
        // The lids of the two styles are the same outline: then they are the same lids, that many times as large.
        if (packs >= 0 && std::memcmp(&style.shape, &pack.shape, sizeof(Outline)) == 0 &&
            style.upper_rest == pack.upper_rest && style.lower_rest == pack.lower_rest) {
            need(std::fabs(is.inner - times * whole.inner) < 1.6f && std::fabs(is.outer - times * whole.outer) < 1.6f &&
                     std::fabs(is.upper - times * whole.upper) < 0.6f && std::fabs(is.lower - times * whole.lower) < 0.6f,
                 "the lids" + of + " count in radii of its own iris: Lids::set() makes them as many times as large as the ball is");
            if (styles::has_line(style) && whole.line > 0) {
                need(std::fabs(is.line / (times * times) / whole.line - 1.0f) < 0.08f,
                     "the line along the lids" + of + " is as many times as wide and as long as its eye is large: " +
                         std::to_string(is.line) + " pixels of it, and " + std::to_string(whole.line) + " at the size of the pattern");
                need(std::fabs(is.line_from - times * whole.line_from) < 2.5f && std::fabs(is.line_to - times * whole.line_to) < 2.5f,
                     "the tips of the line" + of + " end as many times as far from the middle as its eye is large: at " +
                         std::to_string(is.line_from) + " and " + std::to_string(is.line_to) + " pixels, and at " +
                         std::to_string(whole.line_from) + " and " + std::to_string(whole.line_to) + " at the size of the pattern");
            }
            if (style.shadow_deep == pack.shadow_deep && style.shadow_out == pack.shadow_out && whole.shade >= 4)
                need(std::fabs(is.shade - times * whole.shade) < 2.0f,
                     "the shadow of the upper lid" + of + " is as many times as deep as its eye is large: " +
                         std::to_string(is.shade) + " pixels of it beside the iris, and " + std::to_string(whole.shade) +
                         " at the size of the pattern");
        }
        if (is.skin > 0.0f) {
            const float end = std::min(style.skin_end * radius, Radius);
            need(is.skin < end + 1.5f && is.skin > end - 14.0f,
                 "the skin" + of + " ends so many radii of its own iris from the middle as its style says: at " +
                     std::to_string(is.skin) + " pixels, and it should be " + std::to_string(end));
        }
        if (style.rim_line > 0.0f && is.rimmed)
            need(std::fabs(is.rim - style.rim_line * Radius) <= 1.0f,
                 "the black line around the iris" + of + " is as wide on the screen as its style says, " +
                     std::to_string(style.rim_line * Radius) + " pixels: it is " + std::to_string(is.rim));
        // The streaks of blood run where a build of this size has them.
        const std::pair<float, float> streaks[] = {{-1.12f - 0.13f, -1.12f + 0.13f}, {1.42f - 0.17f, 1.42f + 0.17f}};
        for (int side = 0; side < 2; ++side)
            need(std::fabs(is.streak[side][0] - streaks[side].first * radius) < 1.6f &&
                     std::fabs(is.streak[side][1] - streaks[side].second * radius) < 1.6f,
                 "the blood" + of + " runs down in columns that count in radii of its own iris: from " +
                     std::to_string(is.streak[side][0]) + " to " + std::to_string(is.streak[side][1]) + " pixels beside the middle");
        need(pattern * times < pattern, "an eye with a size of its own is smaller than the pattern");
    }
}

// The lids of a face, and where the line along them has its two tips.
struct Faced {
    std::array<float, 9> upper, lower;  // The lids at nine places between the corners, in pixels from the middle.
    float tips[2] = {0.0f, 0.0f};  // The row in which the line begins at the left and at the right, from the middle.
};
Faced measure_face(int eye, float smile, float slant, float times)
{
    const Style& style = style_of(eye);
    Faced is;
    PosedEye posed(eye);
    Picture picture;
    const Pose face{
        .upper = style.upper_rest, .lower = style.lower_rest, .white = 1.0f, .smile = smile, .slant = slant};
    for (int i = 0; i < 2 * Skin::Steps; ++i) posed.pose(face);
    posed.draw(face, picture);
    for (int place = 0; place < int(is.upper.size()); ++place) {
        const int column = int(Middle + times * 20.0f * float(place - 4));
        is.upper[place]  = posed.lids->at(column).upper / float(Sub) - Middle;
        is.lower[place]  = posed.lids->at(column).lower / float(Sub) - Middle;
    }
    if (!styles::has_line(style)) return is;
    for (int side = 0; side < 2; ++side) {
        int rows = 0, count = 0;
        for (int i = 0; i < ScreenSize && count == 0; ++i) {
            const int x = side == 0 ? i : ScreenSize - 1 - i;
            for (int y = 0; y < ScreenSize; ++y)
                if (of_the_line(style, colour(picture[y * ScreenSize + x]))) rows += y, ++count;
        }
        if (count > 0) is.tips[side] = float(rows) / float(count) + 0.5f - Middle;
    }
    return is;
}

void the_faces_have_its_size()
{
    const int packs = eye_with(styles::All[0]);
    if (packs < 0) return;
    const Style& pack                         = styles::All[0];
    constexpr std::pair<float, float> Faces[] = {
        {0.35f, 0.0f}, {0.7f, 0.0f}, {1.0f, 0.0f}, {0.0f, -1.0f}, {0.0f, 1.0f}};
    for (const Sized& one : sized_styles()) {
        const Style& style = *one.style;
        if (std::memcmp(&style.shape, &pack.shape, sizeof(Outline)) != 0 || style.upper_rest != pack.upper_rest ||
            style.lower_rest != pack.lower_rest)
            continue;
        const float times = 1.0f + styles::larger(style);
        for (const auto [smile, slant] : Faces) {
            const std::string of = std::string(" of ") + design_file(one.eye) + " with a smile of " +
                                   std::to_string(smile) + " and a slant of " + std::to_string(slant);
            const Faced whole    = measure_face(packs, smile, slant, 1.0f),
                        is       = measure_face(one.eye, smile, slant, times);
            float far            = 0.0f;
            for (int place = 0; place < int(is.upper.size()); ++place)
                far = std::max({far, std::fabs(is.upper[place] - times * whole.upper[place]),
                                std::fabs(is.lower[place] - times * whole.lower[place])});
            float tip = 0.0f;
            for (int side = 0; side < 2; ++side)
                tip = std::max(tip, std::fabs(is.tips[side] - times * whole.tips[side]));
            if (std::getenv("EYES_SAY") != nullptr)
                std::printf("the face%s: the lids are %.2f pixels off, and the tips %.2f\n", of.c_str(), far, tip);
            need(far < 1.0f, "the lids" + of + " are those of the pattern, as many times as large as the eye is");
            if (styles::has_line(style) && styles::has_line(pack))
                need(tip < 2.5f, "the line along the lids" + of + " begins at the corners of its own eye");
        }
    }
}

// Says in a pose how much of its own size the eye has: only a build with sizes has the number.
template <typename Posed>
void say_size(Posed& pose, float part)
{
    if constexpr (styles::Sized) pose.sized = part;
}
template <typename Posed>
float size_said(const Posed& pose)
{
    return pose.sized;
}

// From corner to corner, in pixels: how wide the lids of a posed eye stand open.
float wide(const PosedEye& posed)
{
    int first = ScreenSize, last = 0;
    for (int x = 0; x < ScreenSize; ++x) {
        if (posed.lids->at(x).lower <= posed.lids->at(x).upper) continue;
        first = std::min(first, x), last = std::max(last, x);
    }
    return float(last + 1 - first);
}

void the_drawing_reads_the_size_of_the_pose()
{
    for (const Sized& one : sized_styles()) {
        const Style& style = *one.style;
        PosedEye posed(one.eye);
        posed.sized_as_posed = true;
        // From corner to corner, as far as the corners are on the screen: at the size of the pattern those of an eye
        // whose iris is small on a ball like that of the others lie beyond it.
        const auto expected = [&](float part) {
            const float radius = Radius * feel::Size * (1.0f + styles::larger(style) * part);
            return std::min(style.shape.outer_x * radius, Radius) - std::max(style.shape.inner_x * radius, -Radius);
        };
        const std::string of = std::string("the eye of ") + design_file(one.eye);
        for (const float white : {0.02f, 0.5f, 1.0f}) {
            for (const float part : {0.0f, 0.25f, 0.5f, 0.75f, 1.0f}) {
                Pose pose{.upper = style.upper_rest, .lower = style.lower_rest, .white = white};
                say_size(pose, part);
                posed.pose(pose);
                need(std::fabs(wide(posed) - expected(part)) < 2.5f,
                     of + " has as much of its own size as its pose says, whatever its white: with " +
                         std::to_string(part) + " of the size and " + std::to_string(white) + " of the white it is " +
                         std::to_string(wide(posed)) + " pixels from corner to corner");
            }
        }
        // A pose that is written by hand has the size that the life gives an eye with its white.
        posed.sized_as_posed = false;
        for (const float white : {0.01f, 0.5f * feel::SizeIn, feel::SizeIn, 1.0f}) {
            posed.pose({.upper = style.upper_rest, .lower = style.lower_rest, .white = white});
            const float part = std::min(white / feel::SizeIn, 1.0f);
            need(std::fabs(wide(posed) - expected(part)) < 2.5f,
                 of + " has drawn to its size when feel::SizeIn of its white is there, and evenly until then");
        }
    }
}

// The life says the size. A screen lives until its eye has its white, and then gets a key.
void the_life_says_the_size()
{
    for (const Sized& one : sized_styles()) {
        const std::string of = std::string("the eye of ") + design_file(one.eye);
        EyeScreen screen(one.eye);
        uint32_t now = 0;
        float before = 0.0f;
        int coming   = 0;
        for (int i = 0; i < 900 && screen.life().pose().white < 1.0f; ++i) {
            screen.touch(false, 233, 233, now += 17);
            screen.update(Refresh);
            const Pose pose  = screen.life().pose();
            const float part = size_said(pose);
            need(std::fabs(part - std::min(pose.white / feel::SizeIn, 1.0f)) < 1e-4f,
                 of + " has all of its size with the first part of its white, feel::SizeIn, and evenly until then");
            need(part >= before && part <= 1.0f, "its size only comes while its white comes, and is never more than all of it");
            coming += part > 0.0f && part < 1.0f;
            before = part;
        }
        need(screen.life().pose().white == 1.0f && before == 1.0f, of + " got its white and its size in the test");
        need(coming >= 2, "the size came in more than one step: " + std::to_string(coming));
        // A key: all that the eye does ends inside feel::QuickEnd, and the size goes with it by even steps.
        screen.step(1);
        std::vector<float> going;
        for (int i = 0; i < 12; ++i) {
            screen.touch(false, 233, 233, now += 17);
            screen.update(Refresh);
            const Pose pose = screen.life().pose();
            if (!going.empty() && going.back() == 0.0f) {
                need(size_said(pose) == 0.0f && pose.white == 0.0f, "after the end the eye is the pattern of the pack");
                continue;
            }
            need(std::fabs(size_said(pose) - pose.white) < 1e-4f, of + " lets go of its size as of its white when a key ends it");
            going.push_back(size_said(pose));
        }
        need(going.size() >= 3 && going.back() == 0.0f, of + " is the pattern again within feel::QuickEnd, in more than one step");
        const float step = 1.0f - going[0];
        need(step > 0.0f && step < 0.5f, "the first picture after the key has most of the size left: " + std::to_string(going[0]));
        for (std::size_t i = 1; i + 1 < going.size(); ++i)
            need(std::fabs((going[i - 1] - going[i]) - step) < 0.02f,
                 of + " goes back to the size of the pattern by even steps: " + std::to_string(going[i - 1]) + " to " + std::to_string(going[i]));
        need(going[going.size() - 2] - going.back() <= step + 0.02f, "and the last step is no longer than the others");
    }
}

// A screen as the app runs it, on a panel that gets a strip only when the night says that it needs one.
void the_panel_shows_the_picture()
{
    for (const Sized& one : sized_styles()) {
        EyeScreen screen(one.eye);
        Panel panel;
        Picture whole;
        uint32_t now = 0;
        bool sized   = false;
        int key      = 420;
        for (int i = 0; i < key + 100; ++i) {
            // A fight lights the eye at once, a rest follows, and a key brings the next eye. An eye that shaking does
            // not move gets its white with its first blink, and the key waits for that.
            screen.shake(i >= 90 && i < 120 ? 1.0f : 0.0f);
            if (i == key && !sized && key < 1200) key += 60;
            if (i == key) screen.step(1);
            screen.touch(false, 233, 233, now += 17);
            panel.show(screen, whole);
            need(panel.wrong(whole).empty(), std::string("the panel shows the picture of ") + design_file(one.eye) +
                                                 " in every strip: picture " + std::to_string(i));
            sized = sized || (screen.life().pose().white >= 1.0f && i < key);
        }
        need(sized, "the eye was a whole eye in the test of the panel");
        need(panel.seams == 0, "no strip of the panel changes without being sent anew");
    }
}

// The poses of the pictures that two builds draw alike: all with the white, as only a whole eye has a size.
std::vector<Pose> poses_of(const Style& style)
{
    const float U = style.upper_rest, L = style.lower_rest;
    return {
        {.upper = U, .lower = L, .white = 1},
        {.look = {0.6f, -0.1f}, .upper = U, .lower = L, .follow = -0.1f, .white = 1},
        {.look = {-0.5f, 0.2f}, .upper = U, .lower = L, .follow = 0.2f, .white = 1, .near = 0.15f, .tight = 0.1f},
        {.upper = 0.0f, .lower = 0.0f, .white = 1},
        {.upper = U, .lower = L, .glare = 1, .white = 1},
        {.upper = 0.6f, .lower = L, .white = 1, .press = 0.02f},
        {.look = {0.3f, 0.0f}, .upper = U, .lower = L, .white = 1, .glow = 1},
        {.upper = U, .lower = L, .white = 1, .blood = {0.1f, 0.6f}},
        {.upper = U, .lower = L, .white = 1, .blood = {0.85f, 1.0f}},
        {.upper = U, .lower = L, .white = 1, .smile = 0.35f},
        {.upper = U, .lower = L, .white = 1, .smile = 1},
        {.upper = 0.95f, .lower = 0.95f, .white = 1, .smile = 1},
        {.upper = U, .lower = L, .white = 1, .slant = -1},
        {.upper = U, .lower = L, .white = 1, .slant = 1},
    };
}

// The pictures of the eye at a place and of every `each`th from there: at most three of them.
template <typename Use>
void pictures(int first, int each, Use use)
{
    Picture picture;
    int eyes = 0;
    for (int eye = first; eye < int(designs().size()) && eyes < 3; eye += each) {
        const Style& style = style_of(eye);
        if (!style.whole_eye || !designs()[eye].white) continue;
        ++eyes;
        PosedEye posed(eye);
        const std::vector<Pose> poses = poses_of(style);
        for (int i = 0; i < 2 * Skin::Steps; ++i) posed.pose(poses[0]);
        for (std::size_t pose = 0; pose < poses.size(); ++pose) {
            posed.draw(poses[pose], picture);
            use(eye, int(pose), picture);
        }
    }
    need(eyes > 0, "an eye at these places has a white");
}

// How far two colours of the panel are apart, in steps of its red and blue: green has two for one of them.
struct Steps {
    int r, g, b;
};
Steps levels(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {c >> 11, c >> 5 & 63, c & 31};
}
int apart(uint16_t one, uint16_t other)
{
    const Steps a = levels(one), b = levels(other);
    return std::max({std::abs(a.r - b.r), (std::abs(a.g - b.g) + 1) / 2, std::abs(a.b - b.b)});
}
// How far a pixel is from what lies within a pixel of its place in another picture: 0 if each of its red, green and
// blue is between the least and the most of them there. An edge that lies a part of a pixel elsewhere is that near.
int from_around(const Picture& picture, int x, int y, uint16_t pixel)
{
    Steps least{63, 63, 63}, most{0, 0, 0};
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            const int px = std::clamp(x + dx, 0, ScreenSize - 1), py = std::clamp(y + dy, 0, ScreenSize - 1);
            const Steps here = levels(picture[py * ScreenSize + px]);
            least = {std::min(least.r, here.r), std::min(least.g, here.g), std::min(least.b, here.b)};
            most  = {std::max(most.r, here.r), std::max(most.g, here.g), std::max(most.b, here.b)};
        }
    }
    const Steps is   = levels(pixel);
    const auto beyond = [](int value, int from, int to) { return std::max({from - value, value - to, 0}); };
    return std::max({beyond(is.r, least.r, most.r), (beyond(is.g, least.g, most.g) + 1) / 2, beyond(is.b, least.b, most.b)});
}

// So near are the pictures of an eye that is drawn smaller on its ball to those of an eye whose pattern was made for
// its size. No pixel is further than this from what lies within a pixel of its place, in steps of the 31 that the red
// of the panel has. The furthest are single pixels where the line of a lid crosses the edge of the white: the tables of
// the iris have steps of the square of the distance, which are half a pixel wide at the rim of the smallest eye that is
// made for its size and a fifth of one where a larger pattern is drawn that small, so the white of the first begins up
// to half a pixel further out. Measured: 13 for the smallest eye, 3 for one of three quarters of the pack's size.
// And no more than this part of the lit pixels of a picture is more than two steps from the pixel at its own place:
// the edges, which lie a part of a pixel elsewhere. Measured: 0.013 at most.
constexpr int Furthest   = 15;
constexpr float OffMost  = 0.02f;

int write(const char* path, int first, int each)
{
    std::FILE* const file = std::fopen(path, "wb");
    need(file != nullptr, std::string("the file can be written: ") + path);
    int count = 0;
    pictures(first, each, [&](int, int, const Picture& picture) {
        need(std::fwrite(picture.data(), sizeof(picture[0]), picture.size(), file) == picture.size(), "a picture is written");
        ++count;
    });
    std::fclose(file);
    std::printf("eye_sizes_test: %d pictures in %s\n", count, path);
    return 0;
}

int alike(const char* path, int first, int each)
{
    std::FILE* const file = std::fopen(path, "rb");
    need(file != nullptr, std::string("the file can be read: ") + path);
    Picture other(ScreenSize * ScreenSize);
    int count = 0, furthest = 0;
    float off_most = 0.0f;
    pictures(first, each, [&](int eye, int pose, const Picture& picture) {
        need(std::fread(other.data(), sizeof(other[0]), other.size(), file) == other.size(), "the file has a picture for each of these");
        int lit = 0, off = 0, far = 0;
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const uint16_t mine = picture[y * ScreenSize + x], theirs = other[y * ScreenSize + x];
                if (mine == theirs) {
                    lit += mine != 0;
                    continue;
                }
                ++lit;
                off += apart(mine, theirs) > 2;
                far = std::max({far, from_around(other, x, y, mine), from_around(picture, x, y, theirs)});
            }
        }
        const float part = lit > 0 ? float(off) / lit : 0.0f;
        need(far <= Furthest, std::string("picture ") + std::to_string(pose) + " of " + design_file(eye) + " is the picture of a build "
                                  "whose only style is its own: a pixel of it is " + std::to_string(far) +
                                  " steps of a colour from what lies within a pixel of its place there, and " +
                                  std::to_string(Furthest) + " are allowed");
        need(part <= OffMost, std::string("picture ") + std::to_string(pose) + " of " + design_file(eye) + " is the picture of a build "
                                  "whose only style is its own: " + std::to_string(part) + " of its lit pixels are more than two "
                                  "steps of a colour from the pixel at their place there, and " + std::to_string(OffMost) + " are allowed");
        furthest = std::max(furthest, far), off_most = std::max(off_most, part);
        ++count;
    });
    std::fclose(file);
    std::printf("eye_sizes_test: %d pictures alike: at most %d steps of a colour from what lies within a pixel, and %.4f of "
                "the lit pixels more than two steps from their own place\n", count, furthest, off_most);
    return 0;
}

int sums(int first, int each)
{
    pictures(first, each, [](int eye, int pose, const Picture& picture) {
        uint64_t sum = 14695981039346656037ull;
        for (const uint16_t pixel : picture) sum = (sum ^ pixel) * 1099511628211ull;
        std::printf("%s %d %016llx\n", design_file(eye), pose, static_cast<unsigned long long>(sum));
    });
    return 0;
}

}  // namespace

int main(int count, char** arguments)
{
    if (count == 5 && std::string_view(arguments[1]) == "pictures")
        return write(arguments[2], std::atoi(arguments[3]), std::max(std::atoi(arguments[4]), 1));
    if (count == 5 && std::string_view(arguments[1]) == "alike")
        return alike(arguments[2], std::atoi(arguments[3]), std::max(std::atoi(arguments[4]), 1));
    if (count == 4 && std::string_view(arguments[1]) == "sums")
        return sums(std::atoi(arguments[2]), std::max(std::atoi(arguments[3]), 1));
    a_pack_may_ask();
    a_build_holds_what_it_needs();
    if (styles::Sized) {
        the_ball_has_its_size();
        the_pattern_alone_is_the_packs();
        the_whole_eye_has_its_size();
        the_faces_have_its_size();
        the_drawing_reads_the_size_of_the_pose();
        the_life_says_the_size();
        the_panel_shows_the_picture();
    }
    std::printf("eye_sizes_test: %d of %d styles have a size of their own\n", int(sized_styles().size()), int(styles::All.size()));
    return 0;
}
