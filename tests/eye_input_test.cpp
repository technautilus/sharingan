/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
// c++ -std=c++20 -Wall -Wextra tests/eye_input_test.cpp -o build/eye_input_test && build/eye_input_test
#undef NDEBUG
#include "../main/apps/app_eyes/model/eye_input.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>

using eyes::EyeInput;

namespace {

// Runs the input at 60 frames per second and adds up what it says.
struct Watch {
    EyeInput input;
    EyeInput::Raw raw{.now = 1000};
    int steps = 0, leaves = 0, changes = 0;

    void run(uint32_t ms)
    {
        for (const uint32_t end = raw.now + ms; raw.now < end; raw.now += 17) {
            const auto result = input.update(raw);
            steps += result.step;
            changes += result.step != 0;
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
        assert(w.steps == -2 && w.leaves == 0);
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
    std::puts("ok");
}
