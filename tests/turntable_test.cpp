/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// c++ -std=c++20 -Wall -Wextra tests/turntable_test.cpp -o build/turntable_test && build/turntable_test
#undef NDEBUG
#include "../main/apps/app_eyes/engine/model/turntable.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <functional>
#include <random>
#include <utility>
#include <vector>

using eyes::Turntable;

namespace {

constexpr float Pi = 3.14159265f;

// A finger on the wheel, seen once for each frame.
struct Hand {
    Turntable wheel;
    uint32_t now  = 1000;
    int frame     = 17;
    int taps      = 0;
    float turned  = 0.0f;
    float largest = 0.0f;  // Step from one frame to the next.
    float radius = 150.0f, angle = 0.0f;
    int x = 0, y = 0;

    explicit Hand(int frame = 17, bool grip = eyes::feel::Grip) : wheel(grip), frame(frame)
    {
        up(100);
    }
    void tick(bool down)
    {
        taps += wheel.touch(down, x, y, now);
        const float step = wheel.advance(frame / 1000.0f);
        turned += step;
        largest = std::fmax(largest, std::fabs(step));
        now += frame;
    }
    void up(int ms)
    {
        for (int t = 0; t < ms; t += frame) tick(false);
    }
    void at(int px, int py)
    {
        x = px, y = py;
        tick(true);
    }
    void polar()
    {
        at(int(std::lround(233 + radius * std::cos(angle))), int(std::lround(233 + radius * std::sin(angle))));
    }
    // Goes round at this speed.
    void drag(float speed, int ms)
    {
        for (int t = 0; t < ms; t += frame) {
            angle += speed * frame / 1000.0f;
            polar();
        }
    }
};

bool near(float a, float b, float error)
{
    return std::fabs(a - b) <= error;
}

// What holds for the wheel as it was first, and for the turntable.
void basics(const bool grip)
{
    const auto Wheel = [grip](int frame = 17) { return Hand(frame, grip); };
    {  // A tap counts when the finger has lifted for sure, once, also with a shaking finger. The wheel stays.
        Hand h = Wheel();
        h.at(300, 200);
        h.at(303, 204);
        h.at(306, 204);
        h.up(Turntable::LostMs);
        assert(h.taps == 0);
        h.tick(false);
        assert(h.taps == 1);
        h.up(500);
        assert(h.taps == 1 && near(h.turned, 0.0f, 1e-4f) && h.wheel.still());
    }
    for (const int shake : {1, 2, 3, 6}) {  // The wheel stays where it was, in all directions of the shake.
        for (const auto [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
            for (const float radius : {40.0f, 100.0f, 200.0f}) {
                Hand h   = Wheel();
                h.radius = radius;
                h.polar();
                h.at(h.x + shake * dx, h.y + shake * dy);
                h.largest = 0.0f;
                h.up(500);
                assert(h.taps == 1 && near(h.turned, 0.0f, 1e-4f) && h.wheel.still());
                if (shake <= Turntable::ShakePx) assert(h.largest == 0.0f);
            }
        }
    }
    {  // A long touch is no tap.
        Hand h = Wheel();
        for (int i = 0; i < 60; ++i) h.at(300, 200);
        h.up(200);
        assert(h.taps == 0 && h.turned == 0.0f);
    }
    {  // As long as a finger may still be only a tap, it is no hand on the wheel: the wheel is quiet. That ends when
       // the finger has been there too long, or has gone too far, and for a tap when it is counted.
        Hand h = Wheel();
        assert(h.wheel.quiet() && !h.wheel.mayTap());
        h.at(300, 200);
        h.at(304, 203);  // It shakes, and the wheel goes with it a little.
        assert(h.wheel.mayTap() && h.wheel.quiet() && !h.wheel.free());
        h.up(Turntable::LostMs);
        assert(h.wheel.mayTap() && h.wheel.quiet() && h.taps == 0);
        h.tick(false);
        assert(h.taps == 1 && !h.wheel.mayTap() && h.wheel.quiet());
        h.up(200);
        assert(h.wheel.quiet() && h.wheel.free());

        int held = 0;
        for (; h.wheel.mayTap() || held == 0; ++held) h.at(300, 200), assert(held < 100);
        assert(std::abs(held * h.frame - int(Turntable::TapMs)) <= 2 * h.frame && !h.wheel.quiet());
        h.up(200);
        assert(h.taps == 1 && h.wheel.quiet());

        h.at(300, 200);
        h.at(300 + Turntable::TapPx / 2, 200);
        assert(h.wheel.mayTap() && h.wheel.quiet());
        h.at(300 + Turntable::TapPx + 1, 200);
        assert(!h.wheel.mayTap() && !h.wheel.quiet());
        h.up(17);
        // A wheel that runs is not quiet, and a finger on it is a hand at once.
        h.up(300);
        h.drag(12.0f, 150);
        h.up(100);
        assert(!h.wheel.quiet() && !h.wheel.still());
        h.polar();
        assert(!h.wheel.mayTap() && !h.wheel.quiet());
    }
    for (const float way : {2.0f, -2.0f}) {  // The wheel goes exactly as far as the finger, from its first pixel on.
        Hand h = Wheel();
        h.polar();
        h.drag(way, 1000);
        const float gone = h.angle;
        for (int i = 0; i < 20; ++i) h.polar();  // It rests before it lifts: no run.
        assert(near(h.turned, gone, 0.01f));
        h.up(500);
        assert(near(h.turned, gone, 0.01f) && h.wheel.still() && h.taps == 0);
    }
    {  // It follows a slow slide without a dead start and without a jump.
        Hand h = Wheel();
        h.polar();
        for (int i = 0; i < 40; ++i) {
            h.drag(0.4f, 17);
            if (i > 12) assert(near(h.turned, h.angle, 0.04f));
        }
        assert(h.largest < 0.02f);
    }
    for (const int frame : {17, 34}) {  // A flick runs on with the speed of the finger, and slows down to a stop.
        Hand h = Wheel(frame);
        h.polar();
        h.drag(10.0f, 120);
        const float before = h.turned;
        h.tick(false);
        assert(near(h.wheel.speed(), 10.0f, 0.8f));
        float last = h.wheel.speed();
        while (!h.wheel.still()) {
            h.tick(false);
            assert(h.wheel.speed() <= last);
            last = h.wheel.speed();
        }
        std::printf("flick with 10 rad/s, %d ms frames: %.1f turns in %.1f s\n", frame, (h.turned - before) / 2 / Pi,
                    (h.now - 1000) / 1000.0f);
        assert(h.turned - before > 1.5f * 2 * Pi && h.taps == 0);
    }
    {  // One bad sample at the end does little harm.
        Hand h = Wheel();
        h.polar();
        h.drag(8.0f, 136);
        h.angle -= 0.06f;
        h.polar();
        h.tick(false);
        assert(h.wheel.speed() > 5.0f && h.wheel.speed() < 9.0f);
    }
    {  // A finger stops the running wheel at once. That is no tap, and the wheel can be turned from there.
        Hand h = Wheel();
        h.polar();
        h.drag(10.0f, 120);
        h.up(300);
        assert(h.wheel.speed() > 5.0f);
        const float before = h.turned;
        h.polar();
        assert(h.turned == before && h.wheel.speed() == 0.0f);
        for (int i = 0; i < 5; ++i) h.polar();
        h.up(300);
        assert(h.taps == 0 && h.turned == before && h.wheel.still());
        // The next touch may be a tap again.
        h.polar();
        h.up(100);
        assert(h.taps == 1);
    }
    {  // Flicks in the same direction add up, to a limit. One in the other direction does not.
        Hand h = Wheel();
        float last = 0.0f;
        for (int i = 0; i < 3; ++i) {
            h.polar();
            h.drag(6.0f, 100);
            h.up(100);
            assert(h.wheel.speed() > last + 0.5f);
            last = h.wheel.speed();
        }
        h.polar();
        h.drag(-6.0f, 100);
        h.up(34);
        // The turntable has to be braked first.
        if (grip) assert(h.wheel.speed() < -1.0f && h.wheel.speed() > -5.0f);
        if (!grip) assert(h.wheel.speed() < -5.0f && h.wheel.speed() > -6.5f);
        for (int i = 0; i < 12; ++i) {
            h.polar();
            h.drag(-20.0f, 100);
            h.up(100);
        }
        assert(h.wheel.speed() < -20.0f && h.wheel.speed() >= -eyes::feel::TopSpeed);
    }
    {  // A slide straight through the middle, and one that just misses it, do not throw the wheel round.
        for (const int y : {233, 236, 245}) {
            Hand h = Wheel();
            for (int x = 60; x <= 400; x += 17) h.at(x, y);
            const float turned = std::fabs(h.turned);
            assert(turned < 0.8f && h.largest < 0.15f && h.taps == 0);
        }
    }
    {  // The panel loses the finger for a moment: no tap, and no jump.
        Hand h = Wheel();
        h.polar();
        h.drag(3.0f, 300);
        h.up(34);
        h.angle += 3.0f * 0.034f;
        h.largest = 0.0f;
        h.drag(3.0f, 300);
        h.up(100);
        assert(h.taps == 0 && h.largest < 0.12f);
    }
    for (const int before : {17, 100, 300}) {  // Also when it has just come: a finger that holds the wheel is no tap.
        for (const int shake : {0, 1, 2, 3, 5}) {
            Hand h = Wheel();
            h.polar();
            h.drag(0.0f, before);
            h.x += shake;
            h.tick(true);
            h.tick(false);
            for (int i = 0; i < 60; ++i) h.tick(true);
            h.up(300);
            assert(h.taps == 0 && std::fabs(h.turned) < (shake > Turntable::ShakePx ? 0.05f : 1e-6f));
            // A short touch with such a gap is one tap, and the wheel goes back to its place.
            Hand t = Wheel();
            t.polar();
            t.drag(0.0f, before);
            t.x += shake;
            t.tick(true);
            t.tick(false);
            t.tick(true);
            t.up(300);
            assert(t.taps == 1 && near(t.turned, 0.0f, 1e-4f) && t.wheel.still());
        }
    }
    {  // It may be lost when a slide has just begun: that goes on without a jump.
        Hand h = Wheel();
        h.polar();
        h.drag(2.0f, 34);
        h.up(17);
        h.angle += 2.0f * 0.017f;
        h.drag(2.0f, 500);
        const float gone = h.angle;
        for (int i = 0; i < 20; ++i) h.polar();
        h.up(300);
        assert(h.taps == 0 && h.largest < 0.12f && near(h.turned, gone, 0.05f));
    }
    {  // Two quick taps are two, also when nothing is reported between the second one and the end of the first.
        Hand h = Wheel();
        h.polar();
        h.tick(false);
        h.now += Turntable::LostMs;
        h.polar();
        assert(h.taps == 1);
        h.up(100);
        assert(h.taps == 2);
    }
    {  // A hand at the corner of the square panel, and a finger that has just turned the dark screen on.
        Hand h = Wheel();
        for (int i = 0; i < 10; ++i) h.at(20 + i * 6, 20);
        h.up(100);
        assert(h.taps == 0 && h.turned == 0.0f);
        h.polar();
        h.wheel.ignore();
        h.drag(5.0f, 200);
        h.up(100);
        assert(h.taps == 0 && h.turned == 0.0f);
    }
    {  // A change of the eye takes the speed over, and the wheel has none any more.
        Hand h = Wheel();
        h.polar();
        h.drag(10.0f, 120);
        h.up(17);
        assert(h.wheel.speed() > 8.0f);
        h.wheel.stop();
        assert(h.wheel.speed() == 0.0f);
    }
}

// A finger as the panel sees it: a report every 9.5 ms in whole pixels with some noise, read every 8.5 ms. The way is
// from the middle of the screen, by the time in seconds.
struct Way {
    using Place = std::pair<float, float>;
    std::function<Place(float)> at;
    float noise = 0.4f;
    Turntable wheel{true};
    std::mt19937 random{1};
    float t = 0.0f, next = 0.003f, report = -1.0f;
    int x = 0, y = 0;
    float turned = 0.0f, step = 0.0f, sure = 0.0f;
    std::function<void()> frame = [] {};  // After every picture.

    explicit Way(std::function<Place(float)> at, int seed = 1) : at(std::move(at)), random(seed)
    {
        wheel.touch(false, 0, 0, 1000);
    }
    uint32_t now() const
    {
        return 1100 + uint32_t(t * 1000.0f);
    }
    void run(float until, bool down = true)
    {
        std::normal_distribution<float> shake(0.0f, noise);
        for (; t < until; t += 0.0085f) {
            const float time = std::floor(t / 0.0095f) * 0.0095f;
            if (down && time != report) {
                report             = time;
                const auto [px, py] = at(time);
                x                  = int(std::lround(233 + px + shake(random)));
                y                  = int(std::lround(233 + py + shake(random)));
            }
            wheel.touch(down, x, y, now());
            if (t < next) continue;
            next += 0.0168f;
            step = wheel.advance(0.0168f);
            turned += step;
            sure = std::fmax(sure, wheel.circling());
            frame();
        }
    }
    // The finger lifts: the speed of the disc.
    float lift()
    {
        wheel.touch(false, x, y, now());
        return wheel.speed();
    }
};

std::function<Way::Place(float)> around(std::function<float(float)> angle, float radius, float cx = 0.0f,
                                        float cy = 0.0f, float oval = 1.0f)
{
    return [=](float t) {
        const float a = angle(t);
        return Way::Place{cx + radius * std::cos(a), cy + radius * oval * std::sin(a)};
    };
}

// The mean speed after many flicks, as a part of the one that the finger had at the end.
float flicks(float speed, float seconds, int kind, float radius = 130.0f)
{
    float sum = 0.0f;
    for (int i = 0; i < 100; ++i) {
        Way way(around([=](float t) {
                    const float part = t / seconds;
                    return i + speed * seconds * (kind == 0 ? part : kind == 1 ? part * part / 2 : part * part * part / 3);
                }, radius), i + 1);
        way.t = way.next = i * 0.00008f;
        way.run(seconds + i * 0.00008f);
        sum += way.lift() / speed;
    }
    return sum / 100;
}

void speeds()
{
    using namespace eyes;
    // Steady, faster and faster, and with a burst at the end; long and short.
    for (const float speed : {5.0f, 10.0f, 18.0f}) {
        const float steady = flicks(speed, 0.2f, 0), quick = flicks(speed, 0.05f, 0);
        const float faster = flicks(speed, 0.12f, 1), burst = flicks(speed, 0.15f, 2);
        std::printf("flick with %.0f rad/s: steady %.0f %%, short %.0f %%, faster and faster %.0f %%, burst %.0f %%\n",
                    speed, steady * 100, quick * 100, faster * 100, burst * 100);
        assert(near(steady, 1.0f, 0.06f) && near(quick, 1.0f, 0.12f) && faster > 0.8f && faster < 1.05f &&
               burst > 0.75f && burst < 1.05f);
    }
    // The same way of the finger turns the disc faster near the middle.
    assert(flicks(5.0f, 0.12f, 0, 180.0f) * 180 < flicks(10.0f, 0.12f, 0, 90.0f) * 2 * 180);
    // A harder flick is always faster, and none is faster than the limit.
    float last = 0.0f;
    for (const float speed : {15.0f, 20.0f, 25.0f, 32.0f, 40.0f, 55.0f, 80.0f}) {
        const float got = flicks(speed, 0.1f, 0) * speed;
        assert(got > last + 0.6f && got <= feel::TopSpeed);
        last = got;
    }
    // Slowing down to a stop, or resting, before it lifts: no run.
    for (int i = 0; i < 100; ++i) {
        Way slows(around([](float t) { return t < 0.3f ? 10.0f * (t - t * t / 0.6f) : 1.5f; }, 130.0f), i);
        slows.run(0.3f);
        assert(std::fabs(slows.lift()) < 3.0f);
        Way rests(around([](float t) { return 10.0f * std::fmin(t, 0.2f); }, 130.0f), i);
        rests.run(0.32f);
        assert(std::fabs(rests.lift()) < 0.5f);
    }
    // The disc leaves the finger without a jump.
    for (int i = 0; i < 50; ++i) {
        Way way(around([](float t) { return 9.0f * t; }, 130.0f), i);
        way.run(0.25f);
        way.lift();
        way.frame = [&] { assert(way.step > 0.6f * 9.0f * 0.0168f && way.step < 2.2f * 9.0f * 0.0168f); };
        way.run(0.28f, false);
    }
    // Against the run: a weak flick brakes, a strong one turns the disc back, each by its strength.
    float before = 1e9f;
    for (const float speed : {-1.0f, -3.0f, -8.0f, -16.0f}) {
        Way way(around([=](float t) { return t < 0.2f ? 12.0f * t : speed * t; }, 130.0f));
        way.noise = 0.0f;
        way.run(0.2f);
        way.lift();
        way.run(0.4f, false);
        way.run(0.5f);
        const float got = way.lift();
        assert(got <= 0.0f && got > speed && (got < before || got == 0.0f));
        if (speed == -1.0f) assert(got == 0.0f);
        if (speed == -16.0f) assert(got < -10.0f);
        before = got;
    }
}

void circles()
{
    // A small circle beside the middle: one turn of the disc for each of the finger, in its direction.
    for (const float turns : {0.7f, 1.5f, 3.0f}) {
        for (const auto [cx, radius] : {std::pair{0.0f, 40.0f}, {40.0f, 50.0f}, {60.0f, 70.0f}, {100.0f, 30.0f},
                                        {-100.0f, 100.0f}, {130.0f, 20.0f}, {-150.0f, 60.0f}}) {
            for (const float direction : {1.0f, -1.0f}) {
                for (const float oval : {1.0f, 0.6f}) {
                    const float speed = direction * 2 * Pi * turns;
                    Way way(around([=](float t) { return 1 + speed * t; }, radius, cx, 30.0f, oval));
                    way.run(1.5f / turns);
                    const float first = way.turned;
                    way.run(4.5f / turns);
                    assert(near((way.turned - first) / (6 * Pi * direction), 1.0f, 0.06f));
                    // Lifting then lets the disc run on. An oval has a speed that goes up and down.
                    const float left = way.lift() / speed;
                    assert(oval == 1.0f ? near(left, 1.0f, 0.3f) : left > 0.3f && left < 1.7f);
                }
            }
        }
    }
    {  // Turning back in the circle turns the disc back at once.
        Way way(around([](float t) { return t < 1.5f ? 8.0f * t : 24.0f - 8.0f * t; }, 50.0f, 110.0f));
        way.run(1.56f);
        way.frame = [&] { assert(way.step < 0.01f); };
        way.run(2.5f);
    }
    // Other ways are no circles.
    const std::vector<std::pair<std::function<Way::Place(float)>, float>> others = {
        {[](float t) { return Way::Place{-180 + 1200 * t, 0}; }, 0.3f},
        {[](float t) { return Way::Place{-180 + 1200 * t, 60}; }, 0.3f},
        {[](float t) { return Way::Place{150 * std::sin(8 * t), 60}; }, 2.0f},
        {[](float t) { return Way::Place{40 + 150 * t, 30 + 80 * t}; }, 1.0f},
        {around([](float t) { return 6 * t; }, 150.0f), 3.0f},
        {around([](float t) { return 6 * t; }, 130.0f, 25.0f), 3.0f},
        {around([](float t) { return 8 * t; }, 60.0f, 100.0f), Pi / 8},
        {around([](float t) { return 1.4f * std::sin(6 * t); }, 60.0f, 110.0f), 3.0f},
        {[](float) { return Way::Place{100, 60}; }, 3.0f},
    };
    for (const auto& [at, seconds] : others) {
        Way way(at);
        way.run(seconds);
        assert(way.sure < 0.05f);
    }
}

void following()
{
    // Behind the finger when the picture is seen, 34 ms after the calculation began. Without the lead it was 58 ms.
    constexpr float Seen = 0.034f;
    double behind = 0.0, uneven = 0.0;
    int count = 0;
    Way way(around([](float t) { return 9.4f * t; }, 130.0f));
    float last = 0.0f;
    way.frame  = [&] {
        if (way.t > 0.3f) {
            behind += 9.4f * (way.t + Seen) - way.turned;
            uneven += (way.step - last) * (way.step - last);
            ++count;
        }
        last = way.step;
    };
    way.run(4.0f);
    behind = behind / count / 9.4;
    uneven = std::sqrt(uneven / count) / (9.4 * 0.0168);
    std::printf("behind the finger: %.0f ms, steps uneven by %.0f %%\n", behind * 1000, uneven * 100);
    assert(behind < 0.042 && uneven < 0.16);

    for (int i = 0; i < 40; ++i) {
        // A finger that stops: the disc hardly runs past it, and comes to rest under it.
        Way stops(around([](float t) {
                      const float s = std::fmin(std::fmax(t - 0.6f, 0.0f), 0.08f);
                      return 9.4f * (std::fmin(t, 0.6f) + s - s * s / 0.16f);
                  }, 130.0f), i);
        const float end = 9.4f * 0.64f;
        stops.frame     = [&] { assert(stops.turned < end + 0.08f); };
        stops.run(1.5f);
        assert(near(stops.turned, end, 0.02f));
        // A finger that rests or hardly moves does not make it tremble.
        for (const float speed : {0.0f, 0.2f}) {
            Way slow(around([=](float t) { return speed * t; }, 130.0f), i);
            float back = 0.0f;
            slow.frame = [&] { back += std::fmax(-slow.step, 0.0f); };
            slow.run(3.0f);
            assert(back < 0.12f);
        }
    }
}

// A disc that stands upright in some positions, and where it is: what the finger has turned goes on from there.
struct Upright {
    int ways;
    float pace;
    float frame = Frame;
    Turntable wheel{true};
    uint32_t now = 1000;
    float at     = 0.0f;  // The angle of the disc.
    float last   = 0.0f;  // Its speed in the picture before.
    float jump   = 0.0f;  // The most that the speed has changed from one picture to the next with no finger there.
    int taps     = 0;
    float angle = 0.0f;  // Of the finger.

    static constexpr float Frame = 0.0168f;

    Upright(int ways, float pace, float frame = Frame) : ways(ways), pace(pace), frame(frame)
    {
        tick(false);
    }
    float whole() const
    {
        return 2 * Pi / ways;
    }
    // How far it is from the upright position nearest to it.
    float aslant() const
    {
        return std::remainder(at, whole());
    }
    void tick(bool down)
    {
        now += uint32_t(frame * 1000.0f + 0.5f);
        taps += wheel.touch(down, int(std::lround(233 + 150 * std::cos(angle))),
                            int(std::lround(233 + 150 * std::sin(angle))), now);
        at += wheel.advance(frame, {ways, pace, std::remainder(at, 2 * Pi)});
        if (!down) jump = std::fmax(jump, std::fabs(wheel.speed() - last));
        last = wheel.speed();
    }
    // The finger turns it by this angle and lifts: from a stop, or with a flick at the end.
    void turn(float way, float flick = 0.0f)
    {
        constexpr int Pictures = 40;
        for (int i = 0; i < Pictures; ++i) tick(true), angle += way / Pictures;
        for (int i = 0; i < 25; ++i) tick(true);
        for (float t = 0.0f; flick != 0.0f && t < 0.12f; t += frame) angle += flick * frame, tick(true);
        last = wheel.speed();
        jump = 0.0f;
    }
    // Until it rests: the seconds that it took. Before that it is never said to be quiet.
    float settle()
    {
        float time = 0.0f;
        do {
            tick(false), time += frame;
            assert(time < 8.0f && (std::fabs(aslant()) < 0.003f || !wheel.quiet()));
            // It never stops on its way.
            assert(std::fabs(aslant()) < 0.003f || time < 0.08f || wheel.speed() != 0.0f);
        } while (!wheel.free());
        return time;
    }
};

// Let go, it swings to the upright position nearest to where it was going, whatever it was doing: it ends exactly
// there, runs past it once at most as far as an eye sees, and nothing jerks.
void upright()
{
    using namespace eyes;
    constexpr float Seen = 0.01f;  // Two pixels at the rim.
    float longest = 0.0f, furthest = 0.0f;
    for (const float frame : {Upright::Frame, 2 * Upright::Frame}) {
        for (const int ways : {1, 2, 4}) {
            for (const float pace : {3.0f, 6.0f, 12.0f}) {
                for (int i = -12; i <= 12; ++i) {
                    Upright disc(ways, pace, frame);
                    const float way = i * disc.whole() / 24.5f;  // Up to half way to the next.
                    disc.turn(way);
                    assert(near(disc.at, way, 0.02f) && disc.wheel.speed() == 0.0f);
                    const float from = disc.at;
                    const bool set   = std::fabs(from) < 0.002f;
                    float past = 0.0f, time = 0.0f, near_at = 0.0f, first = 0.0f;
                    int passes = 0, side = 0;
                    do {
                        disc.tick(false), time += frame;
                        if (first == 0.0f) first = disc.jump;
                        const float beyond = from < 0.0f ? disc.at : -disc.at;
                        past               = std::fmax(past, beyond);
                        const int now      = beyond > Seen ? 1 : beyond < -Seen ? -1 : 0;
                        if (now != 0) passes += side != 0 && now != side, side = now;
                        if (std::fabs(beyond) > 0.05f) near_at = time;
                        assert(time < 8.0f);
                    } while (!disc.wheel.free());
                    assert(std::fabs(disc.at) < 1e-5f && passes <= 1);
                    assert(past <= std::fabs(from) * 0.06f + 0.002f);
                    // It is a muscle and no spring that was held: the speed comes in softly.
                    const float full = std::fabs(from) * pace * pace * frame;
                    assert(set || (first <= 0.15f * full && disc.jump <= full + 0.02f));
                    if (pace == 6.0f && ways == 2) longest = std::fmax(longest, near_at), furthest = std::fmax(furthest, past);
                }
            }
        }
    }
    std::printf("a quarter turn aslant at a pace of 6: upright in %.2f s, %.0f degrees past it\n", longest,
                furthest * 180 / Pi);
    assert(longest < 1.2f);

    int onward = 0;
    // After a flick it runs as a free one does until it is slow, and it does not stop on its way before it is there.
    for (const int ways : {1, 2, 4}) {
        for (const float flick : {-14.0f, -5.0f, -2.0f, 2.0f, 3.0f, 8.0f, 20.0f}) {
            for (int tenths = 0; tenths < 16; ++tenths) {
                const float way = tenths * 0.1f;
                Upright disc(ways, 6.0f), free(0, 6.0f);
                disc.turn(way, flick), free.turn(way, flick);
                // The first pictures after the finger: it may only be lost for a moment.
                for (int i = 0; i < 4; ++i) {
                    disc.tick(false), free.tick(false);
                    assert(disc.at == free.at && disc.wheel.speed() == free.wheel.speed());
                }
                while (std::fabs(free.wheel.speed()) > feel::UprightCatch) {
                    assert(disc.at == free.at);
                    disc.tick(false), free.tick(false);
                }
                const float caught = disc.at, speed = disc.wheel.speed();
                const float past = std::copysign(disc.aslant(), disc.aslant() * speed);
                disc.settle();
                // Nearly half way to the next and still going there, it goes on to that one.
                if (std::fabs(speed) > 2.0f && past > disc.whole() / 2 - 0.3f)
                    assert((disc.at - caught) * speed > 0.0f), ++onward;
                assert(std::fabs(disc.aslant()) < 1e-5f);
                // To the nearest from where it was heading: never further than half way round to it and that lead.
                assert(std::fabs(disc.at - caught) < disc.whole() / 2 + feel::UprightCatch * 0.25f);
                assert(disc.jump < 1.0f);
            }
        }
    }
    assert(onward > 10);
    {  // A finger takes it in the middle of its way: that is a hand and no tap. It holds it, and turns it on.
        Upright disc(2, 6.0f);
        disc.turn(1.2f);
        while (std::fabs(disc.at) > 0.6f) disc.tick(false);
        assert(disc.wheel.speed() < -1.0f);
        const float held = disc.at;
        for (int i = 0; i < 4; ++i) disc.tick(true);
        assert(disc.at == held && !disc.wheel.quiet());
        for (int i = 0; i < 4; ++i) disc.tick(false);
        assert(disc.taps == 0 && !disc.wheel.quiet());
        disc.settle();
        disc.turn(1.0f);
        assert(near(disc.at, 1.0f, 0.02f));
        // Also in its first pictures, when it has no speed yet, or hardly any.
        for (int pictures = 3; pictures < 9; ++pictures) {
            disc.settle();
            disc.turn(1.0f);
            for (int i = 0; i < pictures; ++i) disc.tick(false);
            for (int i = 0; i < 4; ++i) disc.tick(true);
            for (int i = 0; i < 8; ++i) disc.tick(false);
            assert(disc.taps == 0);
        }
        disc.settle();
    }
    {  // A finger that the panel loses for a moment still holds it.
        Upright disc(1, 20.0f);
        disc.turn(1.5f);
        const float held = disc.at;
        for (int i = 0; i < 20; ++i) disc.tick(i % 4 == 3), assert(near(disc.at, held, 1e-6f));
    }
    {  // A tap is a tap, and the little that the disc goes with it is not aslant.
        Upright disc(2, 6.0f);
        disc.tick(true);
        disc.angle += 5.0f / 150.0f;
        disc.tick(true), disc.tick(true);
        assert(disc.at != 0.0f);
        for (int i = 0; i < 40; ++i) disc.tick(false), assert(disc.wheel.quiet());
        assert(disc.taps == 1 && std::fabs(disc.at) < 1e-5f && disc.wheel.free());
    }
    {  // A key takes over where it stands and the speed that it has: there is no way back any more.
        Upright disc(2, 6.0f);
        disc.turn(1.2f);
        for (int i = 0; i < 20; ++i) disc.tick(false);
        assert(disc.wheel.speed() != 0.0f);
        disc.wheel.stop();
        disc.at = 0.0f;
        assert(disc.wheel.quiet());
        disc.tick(false);
        assert(disc.at == 0.0f && disc.wheel.free());
    }
    {  // Its power turns it: then nothing pulls at it, and it is said to be quiet.
        Upright disc(2, 6.0f);
        disc.at   = 1.0f;
        disc.ways = 0;
        disc.tick(false);
        assert(disc.at == 1.0f && disc.wheel.free());
    }
}

}  // namespace

int main()
{
    basics(false);
    basics(true);
    upright();
    speeds();
    circles();
    following();
    std::puts("ok");
}
