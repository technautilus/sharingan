/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// c++ -std=c++20 -Wall -Wextra tests/eye_input_test.cpp -o build/eye_input_test && build/eye_input_test
#undef NDEBUG
#include "../main/apps/app_eyes/model/eye_input.h"
#include <cassert>
#include <cstdio>
#include <utility>

using eyes::EyeInput;

namespace {

// Runs the input at 60 frames per second and adds up what it says.
struct Watch {
    EyeInput input;
    EyeInput::Raw raw{.now = 1000};
    int steps = 0, slides = 0, leaves = 0, changes = 0;

    void run(uint32_t ms)
    {
        for (const uint32_t end = raw.now + ms; raw.now < end; raw.now += 17) {
            const auto result = input.update(raw);
            steps += result.step;
            changes += result.step != 0;
            slides += result.slides;
            leaves += result.leave;
        }
    }
    void press(bool& key, uint32_t down, uint32_t up)
    {
        key = true;
        run(down);
        key = false;
        run(up);
    }
};

}  // namespace

int main()
{
    {  // Every quick press counts, and at once.
        Watch w;
        w.run(100);
        w.raw.right = true;
        w.run(17);
        assert(w.steps == 1);
        w.raw.right = false;
        w.run(50);
        for (int i = 0; i < 9; ++i) w.press(w.raw.right, 34, 34);
        assert(w.steps == 10);
        for (int i = 0; i < 12; ++i) w.press(w.raw.left, 34, 34);
        assert(w.steps == -2 && w.leaves == 0 && w.slides == 0);
    }
    {  // A long press is one press.
        Watch w;
        w.run(100);
        w.press(w.raw.left, 3000, 100);
        assert(w.steps == -1 && w.leaves == 0);
    }
    for (const int late : {0, 17, 200}) {  // Both keys leave, once, at the eye where it began.
        Watch w;
        w.run(100);
        w.raw.left = true;
        w.run(late);
        w.raw.right = true;
        w.run(450);
        assert(w.leaves == 0 && w.steps == 0);
        w.run(2000);
        assert(w.leaves == 1 && w.steps == 0);
        if (late == 0) assert(w.changes == 0);
    }
    {  // The keys that opened the app must be let go first.
        Watch w;
        w.raw.right = true;
        w.run(1000);
        assert(w.steps == 0);
        w.raw.right = false;
        w.run(100);
        w.press(w.raw.right, 50, 50);
        assert(w.steps == 1);
    }
    {  // A tap and a shaking finger do nothing, a slide in any direction counts.
        Watch w;
        w.run(100);
        w.raw.x = w.raw.y = 200;
        w.press(w.raw.touch, 100, 100);
        w.raw.touch = true;
        for (int i = 0; i < 20; ++i) {
            w.raw.x = 200 + i % 2 * 8;
            w.run(17);
        }
        assert(w.slides == 0);
        w.press(w.raw.touch, 17, 100);
        for (const auto& [dx, dy] : {std::pair{5, 0}, {-5, 0}, {0, 5}, {0, -5}, {4, 4}}) {
            Watch s;
            s.run(100);
            s.raw.x = s.raw.y = 233;
            s.raw.touch = true;
            s.run(17);
            for (int i = 0; i < 6; ++i) {
                s.raw.x += dx, s.raw.y += dy;
                s.run(17);
            }
            assert(s.slides == 1 && s.steps == 0);
        }
    }
    {  // A slide counts before the finger lifts, and once, however long it is and wherever it turns.
        Watch w;
        w.run(100);
        const auto slide = [&](int lost) {
            w.raw.x = w.raw.y = 233;
            w.raw.touch = true;
            w.run(17);
            w.raw.x += EyeInput::SlidePx;
            const int before = w.slides;
            w.run(17);
            assert(w.slides == before + 1);
            for (int i = 0; i < 60; ++i) {
                w.raw.x     = 233 + (i / 10 % 2 ? 100 - i % 10 * 20 : i % 10 * 20 - 100);
                w.raw.touch = i % 20 >= lost;  // The panel loses the finger for a moment.
                w.run(17);
            }
            assert(w.slides == before + 1);
            w.raw.touch = false;
            w.run(100);
        };
        slide(0);
        slide(0);
        slide(3);
        assert(w.slides == 3);
    }
    {  // A hand at the corner of the square touch panel is no slide.
        Watch w;
        w.run(100);
        w.raw.touch = true;
        for (int i = 0; i < 10; ++i) {
            w.raw.x = 20 + i * 6, w.raw.y = 20;
            w.run(17);
        }
        assert(w.slides == 0);
    }
    std::puts("ok");
}
