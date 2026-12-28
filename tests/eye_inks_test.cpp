/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Shapes in a colour (Ink in engine/model/eye_design.h): what they cover, what covers them, and how they come and go.
// And lights, which do not turn with the pattern.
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
    for (const auto& shapes : {eye.contours, eye.lights})
        for (const Contour& contour : shapes) count += contour.ink > 0 ? contour.repeat : 0;
    need(figure.inks() == int(eye.inks.size()) && inked(figure) == count,
         when + " there are the inks of that eye alone");
    for (int ink = 1; ink <= figure.inks(); ++ink) {
        need(figure.strength(ink) == eye.inks[ink - 1].strength, when + " each covers as much as it should");
        // Every ink of these eyes has one kind of shape, but for that of the facets, which has a dot in the middle too.
        float nearest = 1e9f, furthest = 0.0f;
        for (const auto& shapes : {eye.contours, eye.lights})
            for (const Contour& contour : shapes) {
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

using Outline = std::array<EyeFigure::Point, PointsEach>;
// The outlines of the lights as they are now, turned back as a blur asks for it.
std::vector<Outline> lights_of(const EyeFigure& figure, float back = 0.0f)
{
    std::vector<Outline> all;
    for (int i = 0; i < figure.count(); ++i)
        if (figure.still(i)) figure.outline(i, back, 1.0f, all.emplace_back().data());
    return all;
}
bool alike(const std::vector<Outline>& a, const std::vector<Outline>& b)
{
    return std::equal(a.begin(), a.end(), b.begin(), b.end(), [](const Outline& one, const Outline& other) {
        return std::equal(one.begin(), one.end(), other.begin(),
                          [](const auto& p, const auto& q) { return p.x == q.x && p.y == q.y; });
    });
}

void a_light_does_not_turn()
{
    const int gleam = eye_named("gleam");
    PosedEye posed(gleam);
    const auto there = lights_of(posed.figure);
    need(there.size() == 2, "the lights of an eye are there");
    const Picture before = alone(posed);
    const Light white = at(before, 110, 100), red = light_of(designs()[gleam].inks[0].colour);
    need(near(white, {(255 * 9 + 90) * 31 / 2550, (255 * 9 + 110) * 63 / 2550, (255 * 9 + 90) * 31 / 2550}),
         "a light has the colour and the strength of its ink");
    need(near(at(before, 150, 215), red), "beside it there is a shape with an ink");
    // The finger turns the pattern by half of the way from one shape to the next.
    posed.figure.turn(3.14159265f / 3.0f, 0.0f, Refresh);
    need(alike(lights_of(posed.figure), there), "a finger does not turn the lights");
    const Picture after = alone(posed);
    need(near(at(after, 110, 100), white) && near(at(after, 190, 200), at(before, 190, 200)),
         "they are drawn where they were");
    need(!near(at(after, 150, 215), red, 3) && near(at(after, 150, 85), red),
         "and the other shapes with an ink have turned");
    need(alike(lights_of(posed.figure, 0.4f), there), "a light has no blur when the pattern turns");
    EyeFigure figure;
    figure.put(designs()[gleam], 1.0f);
    need(alike(lights_of(figure), there), "nor does an eye that is there at once, turned by hand, turn its lights");
    // It lies above the shapes of the inks before it. Here a red one is turned below it.
    const float way = std::atan2(100.0f - 150.0f, 110.0f - 150.0f) - std::atan2(215.0f - 150.0f, 0.0f);
    PosedEye below(gleam);
    below.figure.turn(way, 0.0f, Refresh);
    const Light above = at(alone(below), 110, 100);
    need(above.r >= white.r && above.g < white.g && above.g > 50,
         "a light lies above the shapes of the inks before it");
}

// Two eyes with the same highlight: it stays as it is while everything else changes.
void a_light_that_both_have_stays()
{
    const EyeDesign &one = designs()[eye_named("gleam")], &other = designs()[eye_named("gleam_too")];
    for (const Change* how : {&changes::Rings::How, &changes::Ripples::How, &changes::Waves::How})
        for (const bool backward : {false, true})
            for (const bool there : {false, true}) {
                const EyeDesign &from = there ? one : other, &to = there ? other : one;
                EyeFigure figure;
                figure.put(from, 0.0f);
                const auto lights = lights_of(figure);
                figure.turn(0.3f, 9.0f, Refresh);
                figure.show(to, 1, *how, backward);
                const auto stays = [&] {
                    need(alike(lights_of(figure), lights), "a light that both eyes have stays in its place");
                    int ink = 0, last = 0;
                    for (int i = 0; i < figure.count(); ++i) {
                        if (figure.still(i)) {
                            need(ink == 0 || figure.ink(i) == ink, "it is one ink");
                            ink = figure.ink(i);
                        } else {
                            last = std::max(last, figure.ink(i));
                        }
                    }
                    need(figure.strength(ink) == one.inks.back().strength, "it does not fade");
                    need(ink > last, "and it stays above the other inks of both eyes");
                };
                stays();
                while (figure.changing()) figure.update(Refresh), stays();
                it_is(figure, to, "after a change with a light that stays");
                // And once more in the middle of a change.
                figure.show(from, 1, *how, backward);
                for (int i = 0; i < 12; ++i) figure.update(Refresh), stays();
                figure.show(to, -1, *how, backward);
                stays();
                while (figure.changing()) figure.update(Refresh), stays();
                it_is(figure, to, "after a change back");
            }
    // A light in another colour is another one.
    std::vector<Ink> inks(other.inks.begin(), other.inks.end());
    inks.back().colour.g -= 60;
    EyeDesign third = other;
    third.inks      = inks;
    EyeFigure figure;
    figure.put(one, 0.0f);
    figure.show(third, 1, changes::Rings::How);
    need(lights_of(figure).size() == 4, "a light of another colour comes while the old one goes");
    while (figure.changing()) figure.update(Refresh);
    need(lights_of(figure).size() == 2 && figure.colour(figure.inks()).g == inks.back().colour.g,
         "and it is there then");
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
    a_light_does_not_turn();
    a_light_that_both_have_stays();
    with_the_app();
    std::puts("shapes have a colour, and it comes and goes with their eye");
}
