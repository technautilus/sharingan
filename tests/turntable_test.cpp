/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// c++ -std=c++20 -Wall -Wextra tests/turntable_test.cpp -o build/turntable_test && build/turntable_test
#undef NDEBUG
#include "../main/apps/app_eyes/model/turntable.h"
#include <cassert>
#include <cmath>
#include <cstdio>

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

    explicit Hand(int frame = 17) : frame(frame)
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

}  // namespace

int main()
{
    {  // A tap counts when the finger lifts, once, also with a shaking finger. The wheel stays where it was.
        Hand h;
        h.at(300, 200);
        h.at(303, 204);
        h.at(306, 204);
        assert(h.taps == 0);
        h.tick(false);
        assert(h.taps == 1);
        h.up(500);
        assert(h.taps == 1 && near(h.turned, 0.0f, 1e-4f) && h.wheel.still());
    }
    {  // A long touch is no tap.
        Hand h;
        for (int i = 0; i < 60; ++i) h.at(300, 200);
        h.up(200);
        assert(h.taps == 0 && h.turned == 0.0f);
    }
    for (const float way : {2.0f, -2.0f}) {  // The wheel goes exactly as far as the finger, from its first pixel on.
        Hand h;
        h.polar();
        h.drag(way, 1000);
        const float gone = h.angle;
        for (int i = 0; i < 20; ++i) h.polar();  // It rests before it lifts: no run.
        assert(near(h.turned, gone, 0.01f));
        h.up(500);
        assert(near(h.turned, gone, 0.01f) && h.wheel.still() && h.taps == 0);
    }
    {  // It follows a slow slide without a dead start and without a jump.
        Hand h;
        h.polar();
        for (int i = 0; i < 40; ++i) {
            h.drag(0.4f, 17);
            if (i > 12) assert(near(h.turned, h.angle, 0.03f));
        }
        assert(h.largest < 0.02f);
    }
    for (const int frame : {17, 34}) {  // A flick runs on with the speed of the finger, and slows down to a stop.
        Hand h(frame);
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
        Hand h;
        h.polar();
        h.drag(8.0f, 136);
        h.angle -= 0.06f;
        h.polar();
        h.tick(false);
        assert(h.wheel.speed() > 5.0f && h.wheel.speed() < 9.0f);
    }
    {  // A finger stops the running wheel at once. That is no tap, and the wheel can be turned from there.
        Hand h;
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
        Hand h;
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
        assert(h.wheel.speed() < -5.0f && h.wheel.speed() > -6.5f);
        for (int i = 0; i < 12; ++i) {
            h.polar();
            h.drag(-20.0f, 100);
            h.up(100);
        }
        assert(h.wheel.speed() < -20.0f && h.wheel.speed() >= -Turntable::TopSpeed);
    }
    {  // A slide straight through the middle, and one that just misses it, do not throw the wheel round.
        for (const int y : {233, 236, 245}) {
            Hand h;
            for (int x = 60; x <= 400; x += 17) h.at(x, y);
            const float turned = std::fabs(h.turned);
            assert(turned < 0.8f && h.largest < 0.15f && h.taps == 0);
        }
    }
    {  // The panel loses the finger for a moment: no tap, and no jump.
        Hand h;
        h.polar();
        h.drag(3.0f, 300);
        h.up(34);
        h.angle += 3.0f * 0.034f;
        h.largest = 0.0f;
        h.drag(3.0f, 300);
        h.up(100);
        assert(h.taps == 0 && h.largest < 0.12f);
    }
    {  // A hand at the corner of the square panel, and a finger that has just turned the dark screen on.
        Hand h;
        for (int i = 0; i < 10; ++i) h.at(20 + i * 6, 20);
        h.up(100);
        assert(h.taps == 0 && h.turned == 0.0f);
        h.polar();
        h.wheel.ignore();
        h.drag(5.0f, 200);
        h.up(100);
        assert(h.taps == 0 && h.turned == 0.0f);
    }
    {  // A change of the eye takes the speed over.
        Hand h;
        h.polar();
        h.drag(10.0f, 120);
        h.up(17);
        assert(h.wheel.take() > 8.0f && h.wheel.speed() == 0.0f);
    }
    std::puts("ok");
}
