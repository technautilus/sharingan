/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Shapes in a colour (Ink in engine/model/eye_design.h): what they cover, what covers them, and how they come and go.
// The eyes are those of tests/packs/inks.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cmath>

using namespace eyes;

namespace {

constexpr float Unit = ScreenSize / 300.0f;  // Of a drawing, in pixels, for an iris that fills the screen.

struct Light {
    int r, g, b;  // As the panel has them: 0..31, 0..63 and 0..31.
};
Light light_of(uint16_t pixel)
{
    const unsigned p = uint16_t(pixel << 8 | pixel >> 8);
    return {int(p >> 11), int(p >> 5 & 63), int(p & 31)};
}
Light light_of(Rgb colour)
{
    return {int(std::lround(colour.r * 31 / 255.0)), int(std::lround(colour.g * 63 / 255.0)),
            int(std::lround(colour.b * 31 / 255.0))};
}
bool near(Light a, Light b, int apart = 1)
{
    return std::abs(a.r - b.r) <= apart && std::abs(a.g - b.g) <= 2 * apart && std::abs(a.b - b.b) <= apart;
}
bool black(Light one)
{
    return one.r + one.g + one.b == 0;
}
// What lies at a place of the drawing, in an iris that is drawn alone in the middle.
Light at(const Picture& picture, float x, float y)
{
    const float size = pattern_size();
    const int column = int(Radius + (x - 150) * Unit * size), row = int(Radius + (y - 150) * Unit * size);
    return light_of(picture[row * ScreenSize + column]);
}
Picture alone(PosedEye& posed, const Life::Pose& pose = {})
{
    Picture picture(ScreenSize * ScreenSize);
    posed.draw(pose, picture, false);
    return picture;
}

void what_covers_what()
{
    const int lamp  = eye_named("lamp");
    const auto inks = designs()[lamp].inks;
    PosedEye posed(lamp);
    const Picture picture = alone(posed);
    need(near(at(picture, 110, 110), light_of(inks[0].colour)), "an ink of full strength has its own colour");
    // The second one lets half of the first one through, and half of the iris beside it.
    const Light both = at(picture, 150, 150), one = light_of(inks[0].colour), beside = at(picture, 88, 150),
                iris = at(picture, 88, 130);
    need(near(both, {(one.r + 31) / 2, (one.g + 63) / 2, (one.b + 31) / 2}),
         "an ink of half strength lies on the one before it");
    need(near(beside, {(iris.r + 31) / 2, (iris.g + 63) / 2, (iris.b + 31) / 2}), "and lets half of the iris through");
}

void ink_and_black()
{
    PosedEye with(eye_named("facets")), without(eye_named("no_ink"));
    const Picture one = alone(with), other = alone(without);
    const Light red = light_of(designs()[eye_named("facets")].inks[0].colour);
    need(near(at(one, 150, 150), red), "an ink lies on the black");
    need(black(at(one, 150, 118)) && black(at(one, 150, 70)), "beside it the black stays");
    need(!black(at(one, 150, 125)) && !near(at(one, 150, 125), red), "the ring that keeps its colour is there still");
    need(near(at(one, 190, 98), red), "a facet has the ink");
    need(near(at(one, 190, 81), at(other, 190, 81)), "and its hole shows what lies below");
    // Where no ink is, the pictures are the same to the bit.
    int same = 0, changed = 0;
    for (int i = 0; i < ScreenSize * ScreenSize; ++i) {
        if (one[i] == other[i])
            ++same;
        else
            ++changed;
    }
    const float size   = Unit * Unit * pattern_size() * pattern_size();
    const float facets = 3.1416f * size * (6 * (24 * 24 - 8 * 8) + 15 * 15);
    need(std::fabs(float(changed) - facets) < 0.12f * facets,
         "nothing but the ink is another colour: " + std::to_string(changed) + " pixels, and the facets have " +
             std::to_string(int(facets)));
    need(same > 0, "the rest is as without the ink");
}

void it_gets_dark_with_the_iris()
{
    PosedEye posed(eye_named("facets"));
    const Light red = light_of(designs()[eye_named("facets")].inks[0].colour);
    const auto lit  = [&](float light, float dim, float dark) {
        Picture picture(ScreenSize * ScreenSize);
        posed.pose({}, false);
        posed.iris->set(1.0f, 1.0f, 0.0f);
        for (int half = 0; half < Iris::Halves; ++half) posed.iris->update(half);
        posed.raster->begin(posed.figure, 1.0f, 0.0f);
        posed.raster->light(posed.figure, light, dim, dark);
        for (int half = 0; half < EyeRaster::Halves; ++half) posed.raster->build(half, posed.figure, *posed.iris);
        posed.raster->end();
        assemble(picture, [&](int strip, uint16_t* pixels) {
            for (int half = 0; half < EyeRaster::Halves; ++half) posed.raster->draw(strip, half, *posed.iris, pixels);
        });
        return at(picture, 190, 98);
    };
    need(near(lit(1.0f, 0.0f, 0.0f), red), "in full light it has its colour");
    need(near(lit(0.5f, 0.0f, 0.0f), {red.r / 2, red.g / 2, red.b / 2}), "and in half of it half");
    need(near(lit(1.0f, 0.5f, 0.0f), {red.r / 2, red.g / 2, red.b / 2}), "it is dimmed as the iris is");
    need(black(lit(1.0f, 0.0f, 1.0f)), "it is gone when all of the iris is dark");
    need(near(lit(1.0f, 0.0f, 0.1f), red), "and not before the dark has come to it");
}

// What the inks of a figure cover in all.
float covered(const EyeFigure& figure)
{
    float sum = 0.0f;
    for (int ink = 1; ink <= figure.inks(); ++ink) sum += figure.strength(ink);
    return sum;
}
int inked(const EyeFigure& figure)
{
    int count = 0;
    for (int i = 0; i < figure.count(); ++i) {
        need(figure.ink(i) <= figure.inks(), "a shape has an ink that is there");
        count += figure.ink(i) > 0;
    }
    return count;
}
void it_is(const EyeFigure& figure, const EyeDesign& eye, const std::string& when)
{
    int count = 0;
    for (const Contour& contour : eye.contours) count += contour.ink > 0 ? contour.repeat : 0;
    need(figure.inks() == int(eye.inks.size()) && inked(figure) == count,
         when + " there are the inks of that eye alone");
    for (int ink = 1; ink <= figure.inks(); ++ink) {
        need(figure.strength(ink) == eye.inks[ink - 1].strength, when + " each covers as much as it should");
        // Every ink of these eyes has one kind of shape, but for that of the facets, which has a dot in the middle too.
        float nearest = 1e9f, furthest = 0.0f;
        for (const Contour& contour : eye.contours) {
            if (contour.ink != ink) continue;
            nearest  = std::min(nearest, contour.radius / Radius),
            furthest = std::max(furthest, contour.radius / Radius);
        }
        need(figure.reach(ink) >= nearest - 1e-5f && figure.reach(ink) <= furthest + 1e-5f,
             when + " each knows how far out it lies");
    }
}

void they_come_and_go()
{
    const auto all = designs();
    for (const Change* how : {&changes::Rings::How, &changes::Ripples::How, &changes::Waves::How})
        for (const bool backward : {false, true})
            for (int from = 0; from < int(all.size()); ++from)
                for (int to = 0; to < int(all.size()); ++to) {
                    if (from == to) continue;
                    const std::string which = std::string(all[from].name) + " to " + all[to].name;
                    EyeFigure figure;
                    figure.put(all[from], 0.0f);
                    it_is(figure, all[from], which + ", before it");
                    const float whole = covered(figure);
                    figure.show(all[to], 1, *how, backward);
                    need(std::fabs(covered(figure) - whole) < 1e-4f, which + ": it begins with what is there");
                    float before = whole, after = 0.0f, last = covered(figure);
                    for (const Ink& ink : all[to].inks) after += ink.strength;
                    for (int i = 0; i < 600 && figure.changing(); ++i) {
                        figure.update(Refresh);
                        const float now = covered(figure);
                        need(now > std::min(before, after) - 1e-3f && now < std::max(before, after) + 1e-3f,
                             which + ": one ink goes while the other comes");
                        need(std::fabs(now - last) <= 0.3f * std::max(before, after),
                             which + ": no ink is there or gone from one picture to the next");
                        last = now;
                        inked(figure);
                    }
                    need(!figure.changing(), which + ": it ends");
                    it_is(figure, all[to], which + ", after it");
                }
}

// Keys that come faster than the eye can change.
void quick_keys()
{
    const auto all = designs();
    for (const int every : {1, 3, 8, 20}) {
        EyeFigure figure;
        figure.put(all[0], 0.0f);
        for (int key = 1; key < 40; ++key) {
            const EyeDesign& next = all[key % all.size()];
            const int black       = figure.count() - inked(figure);
            figure.show(next, key % 3 ? 1 : -1, changes::Rings::How);
            int more = 0;
            for (const Contour& contour : next.contours) more += contour.ink == 0 ? contour.repeat : 0;
            need(figure.count() - inked(figure) <= black + more, "the shapes of an ink that has no room do not get black");
            need(figure.inks() <= EyeFigure::MaxInks && figure.count() <= EyeFigure::MaxShapes,
                 "there is room for all of them");
            for (int i = 0; i < every; ++i) figure.update(Refresh), inked(figure);
        }
        for (int i = 0; i < 600 && figure.changing(); ++i) figure.update(Refresh);
        it_is(figure, all[39 % all.size()], "after quick keys");
    }
}

// The table of a fast turn has no colours. An eye with inks turns as fast, and they are seen in it.
void in_a_fast_turn()
{
    PosedEye posed(eye_named("lamp")), plain(eye_named("no_ink"));
    for (PosedEye* one : {&posed, &plain}) {
        one->pose({}, false);
        one->figure.turn(0.5f, 30.0f, Refresh);
        one->raster->begin(one->figure, 1.0f, 1.5f * EyeRaster::turnArc());
    }
    need(plain.raster->copies() == 0, "without inks the table is used");
    need(posed.raster->copies() > 0, "and with them the outlines are drawn");
}

// The whole eye with its life: the light of the app is that of the inks too.
void with_the_app()
{
    const auto screen = std::make_unique<EyeScreen>(eye_named("lamp"), 1);
    Picture picture(ScreenSize * ScreenSize);
    const auto middle = [&] {
        draw(*screen, picture);
        return at(picture, 150, 110);
    };
    int last = 0;
    for (int i = 0; i < 30; ++i) {
        screen->update(Refresh);
        const Light now = middle();
        need(now.r >= last - 1, "it comes with the light of the app");
        last = now.r;
    }
    // The lids stay open while the app ends: what gets dark is the light alone.
    screen->leave();
    int steps = 0;
    for (; !screen->closed() && steps < 100; ++steps) {
        screen->update(Refresh);
        const Light now = middle();
        need(now.r <= last, "it goes with the light of the app");
        last = now.r;
    }
    need(steps > 3 && last == 0, "and it is dark when the app has ended");
}

}  // namespace

int main()
{
    what_covers_what();
    ink_and_black();
    it_gets_dark_with_the_iris();
    they_come_and_go();
    quick_keys();
    in_a_fast_turn();
    with_the_app();
    std::puts("shapes have a colour, and it comes and goes with their eye");
}
