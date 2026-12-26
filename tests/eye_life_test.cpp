/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye that is alive: when it blinks and where it looks, and the black lids before the iris.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_life_test
#undef NDEBUG
#include "../main/apps/app_eyes/model/life.h"
#include "../main/apps/app_eyes/view/lids.h"
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

using namespace eyes;

namespace {

constexpr int Quick     = 3;  // Pictures after a key or a finger until nothing of it is left: feel::QuickEnd.

struct Seen {
    float closed, glare, x, y;
    bool operator==(const Seen&) const = default;
};
constexpr Seen Pattern{0.0f, 0.0f, 0.0f, 0.0f};  // Only the pattern: lids wide open, the look in the middle.
Seen seen(const Life& life)
{
    const Life::Pose pose = life.pose();
    return {pose.closed, pose.glare, pose.look.x, pose.look.y};
}
float far(const Seen& s)
{
    return std::hypot(s.x, s.y);
}

// The same seed gives the same life, another seed another one.
void same_again()
{
    Life one, two, other(12345);
    bool differs = false;
    for (int i = 0; i < 4000; ++i) {
        const float shaken = i > 1500 && i < 1700 ? 0.6f : 0.0f;
        one.update(Refresh, true, shaken), two.update(Refresh, true, shaken), other.update(Refresh, true, shaken);
        assert(seen(one) == seen(two));
        differs = differs || !(seen(one) == seen(other));
    }
    assert(differs);
}

// Nothing while the eye is used, also when the watch is shaken then, and nothing before the first blink.
void only_at_rest()
{
    Life life;
    for (int i = 0; i < 2000; ++i) {
        life.update(Refresh, false, i % 300 < 100 ? 1.0f : 0.0f);
        assert(seen(life) == Pattern);
    }
    int first = -1;
    for (int i = 0; i < 400 && first < 0; ++i) {
        life.update(Refresh, true);
        if (!(seen(life) == Pattern)) first = i;
    }
    const float time = first * Refresh;
    std::printf("first blink after %.2f s of rest\n", time);
    assert(time >= feel::FirstFrom - Refresh && time <= feel::FirstTo + Refresh);
    assert(life.pose().closed > 0.0f && far(seen(life)) == 0.0f);  // It is the blink.
}

// Three calm minutes: a blink every 4 to 12 s, glances only to the sides, exact and short, and never the stare.
void calm()
{
    Life life;
    Seen before = seen(life);
    int moving = 0, blinks = 0, glances = 0, longest = 0;
    bool shut = false, away = false;
    for (int i = 0; i < 3 * 3600; ++i) {
        life.update(Refresh, true);
        const Seen now = seen(life);
        assert(now.closed >= 0.0f && now.closed <= 1.0f && now.glare == 0.0f && !life.fighting());
        assert(now.y == 0.0f && std::fabs(now.x) <= Life::Reach[0] * feel::SideTo + 0.001f);
        const bool jumps = now.x != before.x || now.y != before.y;
        moving           = jumps ? moving + 1 : 0;
        longest          = std::max(longest, moving);
        if (now.closed == 1.0f && !shut) ++blinks;
        shut = now.closed == 1.0f;
        if (far(now) > 0.0f && !away) ++glances;
        away   = far(now) > 0.0f;
        before = now;
    }
    std::printf("three calm minutes: %d blinks, %d glances, jumps of at most %d pictures\n", blinks, glances, longest);
    assert(longest <= 4);  // 0.05 s, and the picture in which it began.
    assert(blinks >= 15 && blinks <= 50 && glances >= 2 && glances < blinks);
}

struct Fight {
    int began     = -1;  // Pictures from the first shake to the first jump,
    int open      = -1;  // and until the lids are wide open.
    int points    = 0;
    float locked  = 0.0f;  // Seconds on a point, on average,
    float reached = 0.0f;  // and how far the points are from the middle.
};

// Shaken from a picture on, for some pictures. Checks the fight and its end; the life is calm again afterwards.
Fight fight(Life& life, float shaken, int pictures)
{
    Fight result;
    Seen before = seen(life);
    std::vector<Seen> points;
    int still = 0, stops = 0;
    for (int i = 0; i < pictures; ++i) {
        life.update(Refresh, true, shaken);
        const Seen now = seen(life);
        assert(life.fighting());
        if (result.began < 0 && (now.x != before.x || now.y != before.y)) result.began = i;
        if (result.open < 0 && now.closed == 0.0f && now.glare == 0.0f) result.open = i;
        if (result.open >= 0) assert(now.closed == 0.0f && now.glare == 0.0f);  // Wide open for the whole fight.
        if (now.x == before.x && now.y == before.y && result.began >= 0) {
            if (++still == 1) {
                // Locked on a point: never the one before.
                // Another direction, not only another distance.
                assert(points.empty() || std::fabs(std::remainder(std::atan2(now.y, now.x) - std::atan2(points.back().y, points.back().x), 6.2831853f)) > 0.5f);
                points.push_back(now);
                result.reached += far(now);
                ++stops;
            }
            result.locked += Refresh;
        } else {
            still = 0;
        }
        before = now;
    }
    assert(result.began >= 0 && result.began * Refresh <= 0.1f && result.open * Refresh <= 0.1f);
    result.points = stops;
    result.locked /= std::max(stops, 1);
    result.reached /= std::max(stops, 1);

    // The end: last jumps, the middle, the lids narrow, the stare, a blink, wide open.
    enum { Jumps, Middle, Narrow, Stare, Shut, Open, Calm } stage = Jumps;
    for (int i = 0; i < 600 && stage != Calm; ++i) {
        life.update(Refresh, true, 0.0f);
        const Seen now = seen(life);
        if (stage == Jumps && far(now) == 0.0f) stage = Middle;
        if (stage == Middle) assert(far(now) == 0.0f && now.closed == 0.0f);
        if (stage == Middle && now.glare > 0.0f) stage = Narrow;
        if (stage == Narrow) assert(now.glare >= before.glare && now.closed == 0.0f && far(now) == 0.0f);
        if (stage == Narrow && now.glare == 1.0f) stage = Stare;
        if (stage == Stare && now.closed > 0.0f) stage = Shut;
        if (stage == Stare) assert(now.glare == 1.0f && far(now) == 0.0f);
        if (stage == Shut) assert(now.closed >= before.closed);
        if (stage == Shut && now.closed == 1.0f) stage = Open;
        if (stage == Open) assert((now.glare == 0.0f || now.closed == 1.0f) && now.closed <= std::max(before.closed, 1.0f));  // The stare ends behind the lids.
        if (stage == Open && now.closed == 0.0f) stage = Calm;
        before = now;
    }
    assert(stage == Calm && seen(life) == Pattern && !life.fighting());
    return result;
}

void fights()
{
    // In the calm rest, at two strengths: harder shaking makes the stops shorter and the jumps longer.
    Life weak, hard;
    for (int i = 0; i < 60; ++i) weak.update(Refresh, true), hard.update(Refresh, true);
    const Fight little = fight(weak, 0.2f, 600), much = fight(hard, 1.0f, 600);
    std::printf("fight: begins after %d pictures; weak %d points, %.2f s and %.2f radii each; hard %d points, %.2f s and %.2f\n",
                much.began, little.points, little.locked, little.reached, much.points, much.locked, much.reached);
    assert(much.locked < 0.6f * little.locked && much.reached > 1.3f * little.reached);

    // In every picture of the first blink, of the glance after it, and of the stare of an earlier fight.
    int moments = 0;
    for (int at = 100; at < 700; ++at) {
        Life life;
        for (int i = 0; i < at; ++i) life.update(Refresh, true);
        if (seen(life) == Pattern) continue;
        fight(life, 0.7f, 90);
        ++moments;
    }
    for (int at = 0; at < 250; at += 3) {
        Life life;
        for (int i = 0; i < 60; ++i) life.update(Refresh, true, 0.5f);
        for (int i = 0; i < at; ++i) life.update(Refresh, true);
        fight(life, 0.7f, 90);
        ++moments;
    }
    std::printf("%d fights that begin in the middle of something\n", moments);
    assert(moments > 150);
}

// A key or a finger at every moment, calm or in a fight or at its end: lids, stare and look go back at once, evenly,
// and after three pictures only the whole round pattern is left.
void input_wins()
{
    int cases = 0;
    for (int at = 0; at < 1500; ++at) {
        Life life;
        const auto shaken = [](int i) { return i > 500 && i < 700 ? 0.6f : 0.0f; };
        for (int i = 0; i < at; ++i) life.update(Refresh, true, shaken(i));
        const Seen from = seen(life);
        if (from == Pattern) continue;
        ++cases;
        Seen before = from;
        for (int i = 1; i <= Quick + 1; ++i) {
            life.update(Refresh, false, shaken(at + i));
            const Seen now = seen(life);
            // No jump: each picture takes at most its even share, and nothing grows.
            const float share = Refresh / feel::QuickEnd + 0.001f;
            assert(now.closed <= before.closed && before.closed - now.closed <= from.closed * share + 1e-6f);
            assert(now.glare <= before.glare && before.glare - now.glare <= from.glare * share + 1e-6f);
            assert(far(now) <= far(before) && far(before) - far(now) <= far(from) * share + 1e-5f);
            if (i >= Quick) assert(now == Pattern);
            before = now;
        }
        // And the next rest begins anew, with the pattern alone.
        for (int i = 0; i < int(feel::FirstFrom / Refresh) - 2; ++i) {
            life.update(Refresh, true);
            assert(seen(life) == Pattern);
        }
    }
    std::printf("%d moments of a key or a finger\n", cases);
    assert(cases > 400);
}

// ---------------------------------------------------------------------------------------------------------------------

constexpr float Middle     = ScreenSize / 2.0f;
constexpr float IrisRadius = Middle * feel::Size;

// Light in a circle around the middle.
Picture light(float radius)
{
    Picture picture(ScreenSize * ScreenSize, 0);
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x)
            if (std::hypot(x + 0.5f - Middle, y + 0.5f - Middle) < radius) picture[y * ScreenSize + x] = 0xFFFF;
    return picture;
}

// In strips and halves as the watch draws.
Picture cut(const Lids& lids, const Picture& from)
{
    Picture picture = from;
    std::vector<uint16_t> pixels(ScreenSize * EyeRaster::HalfRows);
    for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows) {
        const int left = EyeRaster::border(top / EyeRaster::StripRows), width = ScreenSize - 2 * left;
        const int rows = std::min(EyeRaster::HalfRows, ScreenSize - top);
        for (int row = 0; row < rows; ++row) std::copy_n(&from[(top + row) * ScreenSize + left], width, &pixels[row * width]);
        lids.draw(top, rows, left, width, pixels.data());
        for (int row = 0; row < rows; ++row) std::copy_n(&pixels[row * width], width, &picture[(top + row) * ScreenSize + left]);
    }
    return picture;
}

void lids()
{
    const Picture all = light(Middle), iris = light(IrisRadius), night(ScreenSize * ScreenSize, 0);
    Lids lids;
    const auto set = [&](float closed, float glare, float down) { lids.set(closed, glare, down, 0, ScreenSize); };
    const auto at  = [&](float u) { return lids.at(int(Middle + u * IrisRadius)); };
    // Wide open, the resting iris is whole: nothing gives the eye away.
    set(0.0f, 0.0f, 0.0f);
    assert(cut(lids, iris) == iris);
    const auto open = at(0.0f);
    // Shut, no light is left. The upper lid does nearly all of the way, and the line on which they meet is higher at the
    // outer end.
    set(1.0f, 0.0f, 0.0f);
    assert(cut(lids, all) == night);
    const auto shut = at(0.0f);
    assert(shut.upper - open.upper > 3 * (open.lower - shut.lower));
    assert(shut.upper > (Middle + 0.5f * IrisRadius) * Lids::Sub && at(1.0f).upper < at(-1.0f).upper);

    int off = 0;
    for (const float closed : {0.0f, 0.3f, 0.7f, 0.95f}) {
        for (const float glare : {0.0f, 0.5f, 1.0f}) {
            for (const float down : {-1.0f, 0.0f, 0.9f}) {
                set(closed, glare, down);
                const Picture seen = cut(lids, all);
                for (int y = 0; y < ScreenSize; ++y) {
                    const bool covered = lids.covers(y / EyeRaster::HalfRows * EyeRaster::HalfRows, EyeRaster::HalfRows);
                    for (int x = 0; x < ScreenSize; ++x) {
                        const uint16_t pixel = seen[y * ScreenSize + x];
                        if (covered) assert(pixel == 0);
                        // Light where the lids leave it, dark where they are, and a soft edge of a pixel between.
                        const auto a = lids.at(x), b = lids.at(x + 1);
                        const float upper = (a.upper + b.upper) / 128.0f, lower = (a.lower + b.lower) / 128.0f;
                        const float soft = 1.0f + std::fabs(b.upper - a.upper) / 64.0f + std::fabs(b.lower - a.lower) / 64.0f;
                        const float inside = std::min(y + 0.5f - upper, lower - y - 0.5f);
                        if (inside > soft && pixel != all[y * ScreenSize + x]) ++off;
                        if (inside < -soft && pixel != 0) ++off;
                    }
                }
                // The opening gets narrower towards both corners and ends there: never a straight shutter.
                const auto height = [&](float u) { return (at(u).lower - at(u).upper) / 64.0f; };
                assert(height(UchihaEye.inner_x - 0.03f) <= 0.0f && height(UchihaEye.outer_x + 0.03f) <= 0.0f);
                assert(height(UchihaEye.inner_x + 0.3f) < height(-0.9f) + 1.0f);
                assert(height(UchihaEye.outer_x - 0.3f) < height(0.9f) + 1.0f);
            }
        }
    }
    std::printf("%d pixels are not as the lids say\n", off);
    assert(off == 0);
}

// Where an eye looks: its picture is the resting one, moved and pressed together. That is worked out here point by point.
void looks()
{
    float worst = 0.0f;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        EyeFigure figure;
        figure.show(designs()[eye], 1, feel::Rings);
        for (int i = 0; i < 400; ++i) figure.update(Refresh);
        assert(figure.resting());
        Iris iris;
        iris.show(designs()[eye]);
        iris.set(1.0f, 1.0f, 0.0f);
        for (int half = 0; half < 2; ++half) iris.update(half);
        EyeRaster raster;
        Picture still, seen;
        draw(raster, figure, iris, 1.0f, 0.0f, still);
        for (int point = 0; point < Life::Points; ++point) {
            const auto look = Life::point(point, point & 1 ? 1.0f : 0.6f);
            raster.look(look.x, look.y);
            draw(raster, figure, iris, 1.0f, 0.0f, seen);
            const float far = std::hypot(look.x, look.y), nx = look.x / far, ny = look.y / far;
            const float narrow = std::sqrt(1.0f - far * far / (feel::Eyeball * feel::Eyeball));
            const int cx = int(std::lround(look.x * IrisRadius)), cy = int(std::lround(look.y * IrisRadius));
            double sum = 0.0, light = 0.0;
            for (int y = 0; y < ScreenSize; ++y) {
                const int left = EyeRaster::border(y / EyeRaster::StripRows);
                for (int x = left; x < ScreenSize - left; ++x) {
                    const float dx = x + 0.5f - Middle - cx, dy = y + 0.5f - Middle - cy;
                    const float more = (dx * nx + dy * ny) * (1.0f / narrow - 1.0f);
                    // Between the four pixels of the resting picture.
                    const float sx = Middle + dx + more * nx - 0.5f, sy = Middle + dy + more * ny - 0.5f;
                    const int px = int(std::floor(sx)), py = int(std::floor(sy));
                    float expected = 0.0f;
                    for (int k = 0; k < 4; ++k) {
                        const int qx = px + (k & 1), qy = py + (k >> 1);
                        if (qx < 0 || qy < 0 || qx >= ScreenSize || qy >= ScreenSize) continue;
                        expected += brightness(still[qy * ScreenSize + qx]) * (k & 1 ? sx - px : px + 1 - sx) * (k >> 1 ? sy - py : py + 1 - sy);
                    }
                    sum += std::fabs(brightness(seen[y * ScreenSize + x]) - expected), light += expected;
                }
            }
            if (sum / light > 0.06) std::printf("eye %d, point %d: %.3f\n", eye + 1, point, sum / light);
            worst = std::max(worst, float(sum / light));
        }
        // Back in the middle it is the same picture again.
        raster.look(0.0f, 0.0f);
        draw(raster, figure, iris, 1.0f, 0.0f, seen);
        assert(seen == still);
    }
    std::printf("where the eye looks, the picture differs by at most %.1f %% of its light\n", 100.0f * worst);
    assert(worst < 0.08f);
}

// The whole screen: calm it blinks, shaken it fights, and a finger ends both.
void screen()
{
    EyeScreen screen(3);
    Picture picture;
    uint32_t now = 1000;
    const auto next = [&](bool finger = false) {
        screen.touch(finger, 233, 60, now += 17);
        draw(screen, picture);
    };
    const auto light = [&] {
        double sum = 0.0;
        for (const uint16_t pixel : picture) sum += brightness(pixel);
        return sum;
    };
    for (int i = 0; i < 100; ++i) next();
    assert(screen.idle());
    const double whole = light();
    double least = whole;
    for (int i = 0; i < 400; ++i) next(), least = std::min(least, light());
    assert(least == 0.0);  // The first blink.
    screen.shake(0.8f);
    for (int i = 0; i < 100; ++i) next();
    assert(screen.life().fighting() && light() > 0.4 * whole);
    // The finger: after three pictures only the pattern is there, whole and round.
    for (int i = 0; i < 5; ++i) next(true);
    assert(!screen.life().fighting() && screen.life().quiet() && light() > 0.75 * whole);
    screen.shake(0.0f);
    // The name: no life while it is shown.
    for (int i = 0; i < 100; ++i) next();
    assert(screen.named() && !screen.idle());
    screen.shake(1.0f);
    for (int i = 0; i < 300; ++i) next(), assert(screen.life().quiet());
    // And a key in the middle of a fight.
    next(true);
    for (int i = 0; i < 100; ++i) next();
    assert(!screen.named() && screen.life().fighting());
    screen.step(1);
    for (int i = 0; i < 5; ++i) next();
    assert(screen.life().quiet() && screen.figure().changing());
}

}  // namespace

int main()
{
    std::printf("memory: the life %zu bytes, the lids %zu bytes\n", sizeof(Life), sizeof(Lids));
    assert(sizeof(Life) <= 400 && sizeof(Lids) <= 3000);
    same_again();
    only_at_rest();
    calm();
    fights();
    input_wins();
    lids();
    looks();
    screen();
    std::puts("ok");
}
