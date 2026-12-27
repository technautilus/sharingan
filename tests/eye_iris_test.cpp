/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The iris leaves the pieces of its colours alone that would come out as they stand in its tables. Two irises get the
// same calls here, and one of them forgets before every picture what stands in its tables, so that it writes all of
// them: after every picture the tables of both must be the same. A third one makes its tables in the jobs that the
// two cores of the watch share, in an order that the dice throw: it must have the same tables, too. And an eye at
// rest must leave most pieces alone.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_iris_test
#undef NDEBUG
#include "../main/apps/app_eyes/engine/model/dice.h"
#include "../main/apps/app_eyes/engine/view/iris.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <memory>

using namespace eyes;

namespace {

constexpr float Refresh    = 0.016822f;
constexpr float BreathTime = 5.2f;  // As that of the screen.

// Something that stays for a while, then goes to another value in some pictures, and so on.
struct Wandering {
    float value = 0.0f, to = 0.0f, step = 0.0f;
    int stays = 0;

    float next(Dice& dice, float low, float high, bool ends)
    {
        if (value != to) {
            value = step > 0.0f ? std::min(value + step, to) : std::max(value + step, to);
        } else if (--stays < 0) {
            stays = int(dice.between(0.0f, 150.0f));
            // Often one of its ends, where it rests on the watch.
            to   = ends && dice.next() % 3 != 0 ? (dice.next() % 2 != 0 ? high : low) : dice.between(low, high);
            step = (to - value) / float(1 + dice.next() % 30);
            if (step == 0.0f) value = to;
        }
        return value;
    }
};

bool same(const Iris& a, const Iris& b)
{
    for (int row = 0; row < 2; ++row) {
        for (int column = 0; column < 2; ++column) {
            if (!std::equal(a.base(row, column), a.base(row, column) + Iris::Count, b.base(row, column))) return false;
            if (!std::equal(a.core(row, column), a.core(row, column) + Iris::CoreCount, b.core(row, column))) return false;
            if (a.beyond(row, column) != b.beyond(row, column)) return false;
        }
    }
    const Rgb one = a.glowing(), other = b.glowing();
    return a.coreRadius() == b.coreRadius() && a.even() == b.even() && a.evenFrom() == b.evenFrom() &&
           one.r == other.r && one.g == other.g && one.b == other.b;
}

// A life of an iris that the watch could not give it: every way to change it, in any order.
void twins(uint32_t seed, int pictures, long& left, long& all)
{
    const auto kept = std::make_unique<Iris>(), fresh = std::make_unique<Iris>(), shared = std::make_unique<Iris>();
    Dice dice(seed), order(seed + 1000);
    Wandering light, whole, glow, swell, part;
    float progress = 1.0f, pace = 0.0f, phase = dice.between(0.0f, 1.0f);
    int hurry = 0;
    for (int i = 0; i < pictures; ++i) {
        if (i == 0 || dice.next() % 90 == 0) {
            const EyeDesign& design = designs()[dice.next() % designs().size()];
            const Colours colours   = dice.next() % 2 != 0 ? Colours::Ripples : Colours::Spread;
            const bool inward       = dice.next() % 2 != 0;
            for (Iris* iris : {kept.get(), fresh.get(), shared.get()}) iris->show(design, colours, inward);
            // Sometimes the colours wait where they began, and sometimes they are there at once.
            progress = dice.next() % 6 == 0 ? 1.0f : 0.0f;
            pace     = dice.next() % 4 == 0 ? 0.0f : dice.between(0.01f, 0.2f);
        }
        progress = std::min(progress + pace, 1.0f);
        if (dice.next() % 200 == 0) progress = dice.between(0.0f, 1.0f);  // A second press turns it around.
        // The breath, which sometimes holds, and now and then a jump.
        if (dice.next() % 5 != 0) phase = std::fmod(phase + Refresh / BreathTime, 1.0f);
        if (dice.next() % 150 == 0) phase = dice.between(0.0f, 1.0f);
        if (--hurry < -20 && dice.next() % 40 == 0) hurry = 1 + int(dice.next() % 25);

        const float lit = light.next(dice, 0.0f, 1.6f, false), white = whole.next(dice, 0.0f, 1.0f, true);
        const float hot = glow.next(dice, 0.0f, 1.0f, true), wide = swell.next(dice, 0.0f, 60.0f, true);
        const float much = part.next(dice, 0.0f, 1.0f, true);
        // The white goes and comes back between two pictures, or is gone for one.
        const bool gone = dice.next() % 20 == 0, shut = dice.next() % 20 == 0;
        for (Iris* iris : {kept.get(), fresh.get(), shared.get()}) {
            if (gone) iris->whole(0.0f);
            iris->whole(shut ? 0.0f : white);
            iris->glow(hot);
            iris->swell(wide, much);
            iris->set(progress, lit, phase, hurry > 0);
        }
        fresh->forget();
        const int first = int(dice.next() % 2);  // The halves run at the same time on the watch.
        for (int half : {first, 1 - first}) kept->update(half), fresh->update(half);
        if (!same(*kept, *fresh)) {
            std::printf("seed %u, picture %d: an iris that keeps its pieces has other colours than one that writes all\n",
                        unsigned(seed), i);
            assert(false);
        }
        // The jobs of a picture, as two cores may come to them: every order is possible.
        std::array<int, Iris::Jobs> jobs{};
        for (int job = 0; job < Iris::Jobs; ++job) {
            const int at = int(order.next() % uint32_t(job + 1));
            jobs[job]    = jobs[at], jobs[at] = job;
        }
        for (const int job : jobs) shared->make(job);
        if (!same(*kept, *shared) || kept->written() != shared->written()) {
            std::printf("seed %u, picture %d: an iris that is made in jobs (%d %d %d %d) has other colours\n",
                        unsigned(seed), i, jobs[0], jobs[1], jobs[2], jobs[3]);
            assert(false);
        }
        left += fresh->written() - kept->written();
        all += fresh->written();
    }
}

// How many pieces an eye writes in a picture while it only breathes: the most and the mean, in per cent of all that
// it has.
struct Rest {
    int most  = 0;
    long mean = 0;
};

Rest rest(const EyeDesign& design, float whole, bool breathing)
{
    constexpr int Pictures = int(2.0f * BreathTime / Refresh);
    const auto iris        = std::make_unique<Iris>();
    iris->show(design);
    float phase = 0.0f;
    int pieces  = 0;  // That this eye has: those beyond the rim belong to the rings that go on there.
    long sum    = 0;
    Rest rest;
    for (int i = -1; i < Pictures; ++i) {
        iris->whole(whole);
        iris->set(1.0f, 1.0f, phase);
        for (int half = 0; half < Iris::Halves; ++half) iris->update(half);
        if (i < 0) {
            pieces = iris->written();  // The first picture writes all: without rings there, none beyond the rim.
            assert(pieces > Iris::allPieces() / 4 && pieces <= Iris::allPieces());
        } else {
            rest.most = std::max(rest.most, iris->written());
            sum += iris->written();
        }
        if (breathing) phase = std::fmod(phase + Refresh / BreathTime, 1.0f);
    }
    rest.most = rest.most * 100 / pieces;
    rest.mean = sum * 100 / (long(Pictures) * pieces);
    return rest;
}

// An eye with stops has their colours: one with a clean edge half way out is inside it the eye that has the one colour
// everywhere, and outside it the eye that has the other.
void stopped()
{
    constexpr Rgb Blue = {30, 90, 220}, Gold = {240, 180, 40};
    constexpr float Edge = 0.50f, Beyond = 0.52f;
    constexpr Stop Stops[] = {{0.0f, Blue}, {Edge, Blue}, {Beyond, Gold}, {1.0f, Gold}};
    const EyeDesign two    = {"two", Level::Mangekyo, {}, Blue, Gold, Gold, {}, 0.0f, 0.0f, 0.0f, Stops};
    const EyeDesign blue   = {"blue", Level::Mangekyo, {}, Blue, Blue, Blue, {}, 0.0f, 0.0f, 0.0f};
    const EyeDesign gold   = {"gold", Level::Mangekyo, {}, Gold, Gold, Gold, {}, 0.0f, 0.0f, 0.0f};
    const auto table       = [](const EyeDesign& design) {
        auto iris = std::make_unique<Iris>();
        iris->show(design);
        iris->set(1.0f, 1.0f, 0.0f);
        for (int half = 0; half < Iris::Halves; ++half) iris->update(half);
        return iris;
    };
    const auto both = table(two), in = table(blue), out = table(gold);
    int inside = 0, outside = 0;
    constexpr float Rim = 233.0f * feel::Size;  // In pixels, as the tables have the distance.
    for (int radius = 2; radius < int(Rim); ++radius) {
        const int square = radius * radius;
        const int place  = square < Iris::NearRadius * Iris::NearRadius ? square >> Iris::NearShift
                                                                        : Iris::FarOffset + (square >> Iris::FarShift);
        const float at   = radius / Rim;
        if (at < Edge - 0.02f) assert(both->base(0, 0)[place] == in->base(0, 0)[place]), ++inside;
        if (at > Beyond + 0.02f) assert(both->base(0, 0)[place] == out->base(0, 0)[place]), ++outside;
    }
    assert(inside > 40 && outside > 40 && in->base(0, 0)[0] != out->base(0, 0)[0]);
    std::puts("an eye with stops has the colours of its stops");
}

}  // namespace

int main()
{
    stopped();
    long left = 0, all = 0;
    for (uint32_t seed = 1; seed <= 48; ++seed) twins(seed, 700, left, all);
    // The test must have had both: pieces that were left alone, and pieces that had to be written.
    assert(left > all / 10 && left < all * 9 / 10);
    std::printf(
        "an iris that keeps its pieces left %ld of %ld alone and had the colours of one that writes all, and of "
        "one that is made in jobs in any order\n",
        left, all);

    Rest worst;
    for (const EyeDesign& design : designs()) {
        for (float whole : {0.0f, 1.0f}) {
            // With a breath that holds, nothing changes at all.
            assert(rest(design, whole, false).most == 0);
            const Rest breathing = rest(design, whole, true);
            worst.most           = std::max(worst.most, breathing.most);
            worst.mean           = std::max(worst.mean, breathing.mean);
        }
    }
    std::printf("an eye at rest writes at most %d per cent of its pieces in a picture, and %ld per cent in the mean\n",
                worst.most, worst.mean);
    assert(worst.most <= 60 && worst.mean <= 40);
    return 0;
}
