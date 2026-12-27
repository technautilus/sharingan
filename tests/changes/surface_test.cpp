/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change in which a pattern comes out of the iris where it stands (changes/surface.h).
#undef NDEBUG
#include "change_film.h"
#include <algorithm>

using namespace eyes;
using changes::Bloom;
using changes::Rings;
using changes::Surface;

namespace {

// The middle of a shape, from the middle of the screen, in pixels.
std::pair<float, float> middle(const EyeFigure& figure, int shape)
{
    std::array<EyeFigure::Point, PointsEach> points;
    figure.outline(shape, 0.0f, 1.0f, points.data());
    float x = 0.0f, y = 0.0f;
    for (const auto& point : points) x += point.x, y += point.y;
    return {x / PointsEach * PointUnit - Radius, y / PointsEach * PointUnit - Radius};
}

// How far the middle of a shape is away from its place at most, in pixels, on the way to an eye or back from it.
float strays(const EyeDesign& eye, const Change& change, bool back)
{
    const EyeDesign& bare = eye_of(kinds::Rinnegan, false);
    const auto figure     = std::make_unique<EyeFigure>();
    figure->show(eye, 1, change);
    while (figure->changing()) figure->update(Refresh);
    std::vector<std::pair<float, float>> places;
    for (int i = 0; i < figure->count(); ++i) places.push_back(middle(*figure, i));
    assert(!places.empty());
    figure->show(bare, 1, change, true);
    if (!back) {
        while (figure->changing()) figure->update(Refresh);
        assert(figure->count() == 0);
        figure->show(eye, 1, change);
    }
    assert(figure->count() == int(places.size()));
    float most = 0.0f;
    // The last picture of the way back has no shapes any more.
    for (; figure->changing() && figure->way() < 0.95f; figure->update(Refresh))
        for (int i = 0; i < figure->count(); ++i) {
            const auto [x, y] = middle(*figure, i);
            most              = std::max(most, std::hypot(x - places[i].first, y - places[i].second));
        }
    return most;
}

// How many shapes there are at the beginning of a change from one eye to another: each of both, if none turns into one
// of the other eye.
int shapes(const EyeDesign& from, const EyeDesign& to, const Change& change)
{
    const auto figure = std::make_unique<EyeFigure>();
    figure->show(from, 1, change);
    while (figure->changing()) figure->update(Refresh);
    figure->show(to, 1, change);
    return figure->count();
}

}  // namespace

int main()
{
    // One of the two has no pattern, and both are of one kind.
    assert(gets("nagato", "sasuke_rinnegan", Surface::How) && gets("kaguya", "momoshiki", Surface::How));
    assert(!gets("sasuke_rinnegan", "kaguya", Surface::How) && !gets("nagato", "itachi", Surface::How));

    for (const char* name : {"three_tomoe", "sasuke_eternal", "kaguya"}) {
        const EyeDesign& eye = designs()[eye_named(name)];
        const float there = strays(eye, Surface::How, false), back = strays(eye, Surface::How, true);
        const float other = strays(eye, Bloom::How, false);
        std::printf(
            "%s: a shape is at most %.1f pixels from its place, and %.1f on the way back. From the pupil: %.0f\n", name,
            there, back, other);
        // It grows out of the point around which it is drawn, which need not be the middle of its outline.
        assert(there < 0.2f * other && back < 0.2f * other);
    }

    // Two eyes with patterns that have nothing in the same place: no shape turns into another one.
    const EyeDesign &tomoe = designs()[eye_named("three_tomoe")], &blades = designs()[eye_named("shisui")];
    const auto all = [](const EyeDesign& eye) {
        int count = 0;
        for (const Contour& contour : eye.contours) count += contour.repeat;
        return count;
    };
    std::printf("three_tomoe to shisui: %d shapes, and %d if they turn into each other\n",
                shapes(tomoe, blades, Surface::How), shapes(tomoe, blades, Rings::How));
    assert(shapes(tomoe, blades, Surface::How) == all(tomoe) + all(blades));
    assert(shapes(tomoe, blades, Rings::How) < all(tomoe) + all(blades));
    // And a pattern that is there already stays.
    assert(shapes(tomoe, tomoe, Surface::How) == all(tomoe));

    const int bare = eye_named("nagato"), other = eye_named("sasuke_rinnegan");
    for (const auto& [from, to] : {std::pair{bare, other}, {other, bare}}) {
        const auto seen = film(from, {{0, to}});
        for (const Seen& one : seen) assert(one.turned == 0.0f && one.smear == 0.0f);
        // It is quick: after half a second nothing moves any more that can be seen.
        assert(std::fabs(seen[30].lit - seen.back().lit) < 0.005f && !seen.back().changing);
        for (int i = 1; i < int(seen.size()); ++i) assert(std::fabs(seen[i].lit - seen[i - 1].lit) < 0.1f);
    }
    std::puts("ok");
}
