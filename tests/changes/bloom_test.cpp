/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change in which an eye grows out of the pupil without a turn (changes/bloom.h).
#undef NDEBUG
#include "change_film.h"

using namespace eyes;
using changes::Bloom;

namespace {

// A key while the eye still spins: how far the change has gone after so many pictures. The spin that is left may go
// the way of the new key or against it.
float gone(int direction, int pictures)
{
    const EyeDesign &low = designs()[eye_named("three_tomoe")], &high = designs()[eye_named("itachi")];
    EyeFigure figure;
    figure.show(low, direction, changes::Rings::How);
    for (int i = 0; i < 6; ++i) figure.update(Refresh);
    assert(std::fabs(figure.speed()) > 5.0f);
    figure.show(high, 1, Bloom::How);
    for (int i = 0; i < pictures; ++i) figure.update(Refresh);
    return figure.way();
}

// How far the old shapes are at most from where they stood, in pixels, until they are gone. The new ones are behind
// them in the list. Backward it is how far the shapes that come are from where they end.
float strays(const EyeDesign& low, const EyeDesign& high, bool backward)
{
    EyeFigure figure;
    const auto come = [&](const EyeDesign& eye) {
        while (figure.changing()) figure.update(Refresh);
        return figure.show(eye, 1, changes::Rings::How);
    };
    const auto rest = [&] {
        while (figure.changing()) figure.update(Refresh);
    };
    const auto radius = [&](int shape) {
        std::array<EyeFigure::Point, PointsEach> points;
        figure.outline(shape, 0.0f, 1.0f, points.data());
        float x = 0.0f, y = 0.0f;
        for (const auto& point : points) x += point.x, y += point.y;
        return std::hypot(x / PointsEach * PointUnit - Radius, y / PointsEach * PointUnit - Radius);
    };
    come(low), rest();
    const int count    = figure.count();
    const float before = radius(0);
    if (backward) come(high), rest();
    const int olds = figure.count();
    figure.show(backward ? low : high, 1, Bloom::How, backward);
    assert(figure.count() > olds);  // None turns into another one.
    const int first = backward ? olds : 0;
    float most      = 0.0f;
    const Span when = backward ? Bloom::How.sink.mirrored() : Bloom::How.sink;
    for (; figure.way() < when.to - 0.01f; figure.update(Refresh))
        for (int i = first; i < first + count; ++i) most = std::max(most, std::fabs(radius(i) - before));
    return most;
}

}  // namespace

int main()
{
    assert(gets("three_tomoe", "itachi", Bloom::How) && gets("itachi", "sasuke_eternal", Bloom::How));
    assert(!gets("one_tomoe", "two_tomoe", Bloom::How) && !gets("itachi", "sasuke", Bloom::How));  // Of one kind.

    const int low = eye_named("three_tomoe"), high = eye_named("itachi");
    for (const auto& [from, to] : {std::pair{low, high}, {high, low}}) {
        const auto seen = film(from, {{0, to}}, 200);
        for (const Seen& one : seen) assert(one.turned == 0.0f && one.smear == 0.0f);
        // It is slow: half a second is not enough for it, and three seconds are.
        assert(seen[30].way < 0.9f && !seen[180].changing);
        for (int i = 1; i < int(seen.size()); ++i) assert(std::fabs(seen[i].lit - seen[i - 1].lit) < 0.1f);
    }
    // The three tomoe sink where they stand, and come out there on the way back.
    const EyeDesign &tomoe = designs()[low], &blades = designs()[high];
    const float there = strays(tomoe, blades, false), back = strays(tomoe, blades, true);
    std::printf("an old shape is at most %.1f pixels from its place, and %.1f on the way back\n", there, back);
    assert(there < 12.0f && back < 12.0f);
    // So there are no lumps on the way: it is never darker than the darker one of the two eyes.
    for (const char* other : {"itachi", "sasuke_eternal", "shisui", "madara"}) {
        const auto seen   = film(low, {{0, eye_named(other)}}, 200);
        const float least = std::min(seen.front().lit, seen.back().lit);
        for (const Seen& one : seen) assert(one.lit > least - 0.04f);
    }
    // What is left of a spin does not hold it up: it takes the time that it takes from rest.
    for (const int pictures : {15, 30, 60}) {
        const float with = gone(1, pictures), against = gone(-1, pictures);
        std::printf("a key in a spin: after %d pictures %.2f of the way is gone, and %.2f against the spin\n", pictures,
                    with, against);
        assert(with > 0.0f && std::fabs(with - against) < 0.001f);
    }
    std::puts("ok");
}
