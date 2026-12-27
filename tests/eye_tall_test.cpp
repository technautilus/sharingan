/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The tall iris (engine/view/eyeball.h, engine/model/sized.h, EyeScreen::place()). Built for the watch as it comes, for
// the pack of the tests whose eyes have three heights (tests/packs/tall), and for a watch whose one style is tall
// (tests/eye_skinned_tall.h).
//
//   - What a build holds: without a tall iris the pose of a ball is the value that it was, with the plain number
//     `press`; with one, that number is a pair, and the pose is one number larger.
//   - Who reads or writes `press` in a build with a tall iris reads and writes the number that it was: the height never
//     gets into it, and a ball that is not tall is the ball of every other build.
//   - The screen tells the ball: the iris of a whole eye is higher than wide by as much as its style says and its
//     white is there. The pattern alone is round, and so is an eye without lids and an eye of a round style.
//   - What is drawn has that height to the pixel, as wide as it was and around the same middle.
//   - A ball that is tall is never the flat round pattern: no strip of it is taken for night without being asked.
//   - The room for the edges of the outlines holds for the tallest iris that is as near as an eye comes, with a third
//     to spare, and such an eye is still seen twice in an afterimage.
//   - What the panel shows is the picture, in every strip, while such an eye comes, fights, rests and goes.
#include "eye_pictures.h"
#include <cmath>
#include <cstdio>
#include <string>
#include <type_traits>
#include <vector>

using namespace eyes;

namespace {

constexpr float Middle = ScreenSize * 0.5f;

const Style& style_of(int eye)
{
    return styles::of(designs()[eye]);
}

// The eyes of the build whose style has a tall iris.
std::vector<int> tall_eyes()
{
    std::vector<int> eyes;
    for (int eye = 0; eye < int(designs().size()); ++eye)
        if (styles::has_tall(style_of(eye))) eyes.push_back(eye);
    return eyes;
}
// One of them for each such style, and one eye of a style with a round iris, if there is one: below zero if not.
std::vector<int> one_of_each()
{
    std::vector<int> eyes;
    for (const Style& style : styles::All) {
        if (!styles::has_tall(style)) continue;
        for (const int eye : tall_eyes()) {
            if (&style_of(eye) != &style) continue;
            eyes.push_back(eye);
            break;
        }
    }
    return eyes;
}
int round_eye()
{
    for (int eye = 0; eye < int(designs().size()); ++eye)
        if (style_of(eye).whole_eye && !styles::has_tall(style_of(eye))) return eye;
    return -1;
}

void a_build_holds_what_it_needs()
{
    bool tall = false;
    for (const Style& style : styles::All) tall = tall || (style.whole_eye && style.iris_tall != 1.0f);
    need(styles::Tall == (tall && feel::Alive), "styles::Tall says whether an eye of the build has a tall iris");
    constexpr std::size_t Number = sizeof(float);
    const std::size_t round      = (5 + (styles::Sized ? 1 : 0)) * Number;
    if (!styles::Tall) {
        need((std::is_same_v<decltype(Eyeball::Pose::press), float>),
             "without a tall iris in the build the pose of a ball has the plain number press");
        need(sizeof(Eyeball::Pose) == round, "and is the value that it was");
        for (const Style& style : styles::All) need(styles::taller(style) == 0.0f, "no style of such a build is taller than wide");
    } else {
        need((std::is_same_v<decltype(Eyeball::Pose::press), PressedAndTall>),
             "with a tall iris in the build the pose of a ball has a pair where its number press was");
        need(sizeof(Eyeball::Pose) == round + Number, "and is one number larger");
        for (const Style& style : styles::All)
            need(styles::taller(style) == (style.whole_eye ? style.iris_tall - 1.0f : 0.0f),
                 "the iris of a style is as much higher than wide as it says, if it has a whole eye");
    }
    need(Style{}.iris_tall == 1.0f, "the iris of the engine's own style is round");
    // Only a whole eye is tall: a style that shows the pattern alone has a round iris, whatever it says.
    Style alone{}, whole{};
    alone.whole_eye = false, whole.whole_eye = true;
    alone.iris_tall = whole.iris_tall = 1.3f;
    need(!styles::has_tall(alone) && styles::has_tall(whole) == feel::Alive,
         "a style has a tall iris if it shows the whole eye and says a height above 1");
    bool found = false;
    for (const StyleField& field : StyleFields) {
        if (std::string(field.name) != "iris_tall") continue;
        found = true;
        need(field.least == 1.0f && field.greatest == 1.4f && field.unit == StyleField::Unit::Times,
             "an iris is between as high as wide and 1.4 times as high");
    }
    need(found, "the table of fields has the height of the iris");
}

// The pose of a ball is a parameter here, so that a build without a tall iris, whose `press` is a plain float, does
// not have to compile what follows.
template <typename Posed>
void the_press_is_the_number_it_was()
{
    if constexpr (styles::Tall) {
        for (const float pressed : {0.0f, 0.004f, 0.03f, 0.2f}) {
            Posed pose{0.3f, -0.2f, 0.1f, 0.05f, pressed};
            need(pose.press == pressed && taller_of(pose) == 0.0f, "a pose that is given its press has that press, and is no taller");
            heighten(pose, 0.25f);
            const float read = pose.press;
            need(read == pressed && pose.press == pressed && 1.0f - pose.press == 1.0f - pressed &&
                     pose.press * 3.0f == pressed * 3.0f && !(pose.press > pressed) && !(pose.press < pressed),
                 "who reads the press of a taller pose reads the number that it was");
            need(taller_of(pose) == 0.25f, "and the pose is as much taller as it was told");
            pose.press = 0.07f;
            need(pose.press == 0.07f && taller_of(pose) == 0.25f, "who writes the press leaves the height alone");
            Posed other = pose;
            need(other == pose, "a copy of a pose is the same pose");
            heighten(other, 0.3f);
            need(!(other == pose), "two poses that differ in their height alone are not the same pose");
        }
        Posed plain{};
        need(plain.plain(), "a pose without a look, a press or a height is the flat round pattern");
        heighten(plain, 0.1f);
        need(!plain.plain(), "a ball that is taller is not the flat round pattern");

        for (const float pressed : {0.0f, 0.03f}) {
            for (const float taller : {0.25f, 0.4f}) {
                Posed low{0.0f, 0.0f, 0.1f, 0.0f, pressed};
                Posed high = low;
                heighten(high, taller);
                Eyeball round, tall;
                round.set(low), tall.set(high);
                need(tall.middleY() == round.middleY(), "a taller ball is pushed no lower than its press pushes it");
                need(tall.wide() == round.wide() && tall.form().xx == round.form().xx, "and is no wider");
                const float up = round.project(0.0f, -1.0f).y - round.middleY();
                const float tall_up = tall.project(0.0f, -1.0f).y - tall.middleY();
                need(std::fabs(tall_up - up * (1.0f + taller)) < 1e-5f, "its rim stands that part higher above its middle");
                // And the ball that is not tall is the ball of every build: flat by its press alone.
                const float flat = 1.1f * (1.0f - pressed);
                need(std::fabs(round.form().yy * flat * flat - 1.0f) < 1e-4f && std::fabs(up + flat) < 1e-5f,
                     "a ball that is not tall is as flat as its press makes it, and no more");
            }
        }
    }
}

// Whether the raster draws the flat round pattern of an eye without lids: only of that it says that the rows above the
// iris are night.
bool flat(const PosedEye& posed)
{
    return posed.raster->dark(0, EyeRaster::StripRows);
}

// Half of the width and of the height of the iris as the raster draws it, in pixels: from the middle of the screen to
// the first pixel to the right, and the first below, that lies beyond the rim.
struct Halves {
    float wide, high;
};
Halves iris_of(const PosedEye& posed)
{
    constexpr float Rim = Radius * feel::Size;
    int x = int(Middle), y = int(Middle);
    while (x < ScreenSize - 1 && posed.raster->seenAt(x, int(Middle)) < Rim * Rim) ++x;
    while (y < ScreenSize - 1 && posed.raster->seenAt(int(Middle), y) < Rim * Rim) ++y;
    return {x - Middle, y - Middle};
}

void the_screen_tells_the_ball()
{
    Picture picture(ScreenSize * ScreenSize);
    constexpr float Rim = Radius * feel::Size;
    for (const int eye : one_of_each()) {
        const Style& style   = style_of(eye);
        const std::string of = std::string("the iris of ") + design_file(eye);
        PosedEye posed(eye);
        for (const float white : {1.0f, 0.5f, 0.2f}) {
            Pose pose{.upper = style.upper_rest, .lower = style.lower_rest, .white = white};
            posed.draw(pose, picture);
            need(!flat(posed), of + " is not the flat round pattern while its white is there");
            const Halves is = iris_of(posed);
            const float tall = 1.0f + (style.iris_tall - 1.0f) * white;
            need(std::fabs(is.wide - Rim) <= 1.0f, of + " is as wide as the pattern of its pack: " + std::to_string(is.wide));
            need(std::fabs(is.high - Rim * tall) <= 1.5f,
                 of + " is " + std::to_string(tall) + " times as high as wide with the white at " + std::to_string(white) +
                     ": now " + std::to_string(is.high) + " pixels above " + std::to_string(is.wide));
        }
        // The pattern alone is round: before the white comes, and where an eye has no lids.
        Pose alone{.upper = style.upper_rest, .lower = style.lower_rest, .white = 0.0f};
        posed.draw(alone, picture);
        const Halves before = iris_of(posed);
        need(std::fabs(before.wide - Rim) <= 1.0f && std::fabs(before.high - Rim) <= 1.0f,
             of + " is round before its white comes: now " + std::to_string(before.high) + " pixels above " +
                 std::to_string(before.wide));
        Pose bare{.white = 1.0f};
        posed.draw(bare, picture, false);
        need(flat(posed), of + " is the flat round pattern where the eye has no lids");
    }
    // An eye of a round style in the same build stays round, whatever its white.
    if (const int eye = round_eye(); eye >= 0 && styles::Tall) {
        const Style& style = style_of(eye);
        PosedEye posed(eye);
        Pose pose{.upper = style.upper_rest, .lower = style.lower_rest, .white = 1.0f};
        posed.draw(pose, picture);
        const Halves is = iris_of(posed);
        need(std::fabs(is.wide - Rim) <= 1.0f && std::fabs(is.high - Rim) <= 1.0f,
             std::string("the iris of ") + design_file(eye) + " is round in a build with tall eyes: now " +
                 std::to_string(is.high) + " pixels above " + std::to_string(is.wide));
    }
}

// What is drawn has that height, to the pixel: the pattern of a ball that is taller is lit over as many more rows,
// in the columns in which it was lit, with nothing cut off above or below. Looked at without the lids, where all of
// it is seen.
struct Lit {
    int from = ScreenSize, to = -1;
    void add(int at)
    {
        from = std::min(from, at), to = std::max(to, at);
    }
    float middle() const
    {
        return 0.5f * float(from + to + 1);
    }
    float length() const
    {
        return float(to + 1 - from);
    }
};
struct Extent {
    Lit across, down;
};
Extent lit_in(const Picture& picture)
{
    Extent lit;
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x)
            if (brightness(picture[y * ScreenSize + x]) > 0) lit.across.add(x), lit.down.add(y);
    return lit;
}
void the_picture_has_the_height()
{
    Picture picture(ScreenSize * ScreenSize);
    for (const int eye : one_of_each()) {
        const std::string of = std::string("the pattern of ") + design_file(eye);
        PosedEye posed(eye);
        const Pose pose{.white = 1.0f};
        posed.draw(pose, picture, false);
        const Extent round = lit_in(picture);
        need(round.down.to > round.down.from, of + " is lit");
        for (const float taller : {0.1f, style_of(eye).iris_tall - 1.0f}) {
            posed.taller_alone = taller;
            posed.draw(pose, picture, false);
            const Extent tall = lit_in(picture);
            need(tall.across.from == round.across.from && tall.across.to == round.across.to,
                 of + " is as wide when it is taller: columns " + std::to_string(tall.across.from) + " to " +
                     std::to_string(tall.across.to) + ", and round " + std::to_string(round.across.from) + " to " +
                     std::to_string(round.across.to));
            need(std::fabs(tall.down.length() - round.down.length() * (1.0f + taller)) <= 2.0f,
                 of + " is lit over " + std::to_string(1.0f + taller) + " times as many rows when it is that tall: " +
                     std::to_string(tall.down.length()) + " rows, and round " + std::to_string(round.down.length()));
            need(std::fabs(tall.down.middle() - round.down.middle()) <= 1.0f, of + " keeps its middle when it is taller");
        }
        posed.taller_alone = 0.0f;
    }
}

// The raster takes the rows above and below the flat round pattern for night without being asked, and only those of
// that pattern: a ball that is taller reaches into them. Asked of the raster itself, with a ball without lids.
void a_tall_ball_is_not_the_flat_pattern()
{
    const auto built = [](PosedEye& posed, const Eyeball::Pose& look) {
        posed.raster->look(look);
        posed.raster->begin(posed.figure, 1.0f, 0.0f, 0.0f);
        for (int half = 0; half < EyeRaster::Halves; ++half) posed.raster->build(half, posed.figure, *posed.iris);
        posed.raster->end();
    };
    for (const int eye : one_of_each()) {
        PosedEye posed(eye);
        built(posed, Eyeball::Pose{});
        need(flat(posed), "above the flat round pattern is night");
        for (const float taller : {0.01f, style_of(eye).iris_tall - 1.0f}) {
            Eyeball::Pose look{};
            heighten(look, taller);
            built(posed, look);
            for (int strip = 0; strip < EyeRaster::Strips; ++strip)
                need(!posed.raster->dark(strip * EyeRaster::StripRows, EyeRaster::StripRows),
                     std::string("no strip of the tall iris of ") + design_file(eye) +
                         " is taken for night: strip " + std::to_string(strip));
        }
        built(posed, Eyeball::Pose{});
        need(flat(posed), "and above the flat round pattern is night again");
    }
}

void the_rooms_hold()
{
    Picture picture(ScreenSize * ScreenSize);
    int most = 0, twice = 0, coming = 0, resting = 0;
    bool once = false;
    for (const int eye : tall_eyes()) {
        const std::string of = std::string("the tall eye of ") + design_file(eye);
        PosedEye posed(eye);
        // For the sheet: wide open with half of its white, as it comes, and with all of it.
        Pose half{.white = 0.5f};
        posed.draw(half, picture);
        coming = std::max(coming, posed.raster->links());
        Pose rest{.white = 1.0f};
        posed.draw(rest, picture);
        resting = std::max(resting, posed.raster->links());
        // As near as an eye is drawn, wide open, with all of its height.
        Pose pose{.white = 1.0f, .near = NearBounds.greatest};
        posed.draw(pose, picture);
        most = std::max(most, posed.raster->links());
        need(posed.raster->links() * 3 <= EyeRaster::MaxLinks * 2,
             of + " leaves a third of the room for the edges of its outlines when it is as near as it comes: " +
                 std::to_string(posed.raster->links()) + " of " + std::to_string(EyeRaster::MaxLinks));
        // In an afterimage every shape is seen twice. A tall eye at rest has room for that too.
        Pose split{.white = 1.0f, .split = 1.0f};
        posed.draw(split, picture);
        twice = std::max(twice, posed.raster->links());
        need(posed.raster->copies() == 2, of + " is seen twice in an afterimage: " +
                                              std::to_string(posed.raster->links()) + " edges in two copies");
        // Both at once is more than two copies have room for, for the eye with the most edges: the raster draws it
        // once then, and that fits as it does without an afterimage.
        Pose both{.white = 1.0f, .near = NearBounds.greatest, .split = 1.0f};
        posed.draw(both, picture);
        once = once || posed.raster->copies() == 1;
        need(posed.raster->copies() >= 1 && posed.raster->links() <= EyeRaster::MaxLinks,
             of + " has room for its edges when it is as near as it comes in an afterimage: " +
                 std::to_string(posed.raster->links()) + " in " + std::to_string(posed.raster->copies()) + " copies");
    }
    if (std::getenv("EYES_SAY") && styles::Tall)
        std::printf("the most edges in bands: %d with half of the white, %d with all of it, %d of %d as near as an eye "
                    "comes, %d seen twice; near and twice at once %s\n",
                    coming, resting, most, EyeRaster::MaxLinks, twice,
                    once ? "an eye is drawn once" : "every eye is drawn twice");
}

void the_panel_shows_the_picture()
{
    for (const int eye : one_of_each()) {
        EyeScreen screen(eye);
        Panel panel;
        Picture whole;
        uint32_t now = 0;
        bool tall    = false;
        for (int i = 0; i < 520; ++i) {
            // A fight lights the eye at once, a rest follows, and a key brings the next eye.
            screen.shake(i >= 90 && i < 120 ? 1.0f : 0.0f);
            if (i == 420) screen.step(1);
            screen.touch(false, 233, 233, now += 17);
            panel.show(screen, whole);
            need(panel.wrong(whole).empty(), std::string("the panel shows the picture of ") + design_file(eye) +
                                                 " in every strip: picture " + std::to_string(i));
            tall = tall || (screen.life().pose().white >= 1.0f && i < 420);
        }
        need(tall, "the eye was a whole eye in the test of the panel");
        need(panel.seams == 0, "no strip of the panel changes without being sent anew");
    }
}

}  // namespace

int main()
{
    a_build_holds_what_it_needs();
    the_press_is_the_number_it_was<Eyeball::Pose>();
    if (styles::Tall) {
        the_screen_tells_the_ball();
        the_picture_has_the_height();
        a_tall_ball_is_not_the_flat_pattern();
        the_rooms_hold();
        the_panel_shows_the_picture();
    }
    std::printf("eye_tall_test: %d of %d styles have a tall iris\n", int(one_of_each().size()), int(styles::All.size()));
    return 0;
}
