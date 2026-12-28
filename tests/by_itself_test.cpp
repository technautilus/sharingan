/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The firmware that opens the eyes by itself: with its keys as the app reads them, each eye is shown and tapped once,
// the app is left, opened again for one eye, and then let alone.
#undef NDEBUG
#include "apps/app_eyes/by_itself.h"
#include "apps/app_eyes/engine/model/eye_input.h"
#include <cassert>

int main()
{
    using eyes::ByItself, eyes::EyeInput;
    constexpr int Eyes      = 25;
    constexpr uint32_t Step = 17;

    ByItself it;
    uint32_t now = 4200;
    for (int round = 1; round <= ByItself::Rounds; ++round) {
        const uint32_t begin = now;
        while (!it.opens(now)) now += Step;
        assert(now - begin >= ByItself::WaitMs && now - begin < ByItself::WaitMs + 2 * Step);

        // The app takes its time to open: reading the pack, and the display.
        now += 300;
        it.open(now, Eyes);
        EyeInput input;
        int steps = 0, taps = 0, tapped_in = -1;
        bool leaves = false;
        for (const uint32_t opened = now; !leaves; now += Step) {
            const auto got = input.update({.now = now, .left = it.left(now), .right = it.right(now)});
            leaves         = got.leave;
            // The two keys that leave take each other back.
            if (!it.left(now)) steps += got.step;
            if (it.taps(now) && tapped_in != steps) ++taps, tapped_in = steps;
            assert(now - opened < Eyes * ByItself::EachMs + 1000);
        }
        const int shown = round == 1 ? Eyes : 1;
        assert(steps == shown - 1 && taps == shown);
        assert(it.close() == (round == ByItself::Rounds));
        assert(!it.left(now) && !it.right(now) && !it.taps(now));
    }
    // From here on the watch is anybody's: also when somebody opens the app.
    for (int i = 0; i < 1000; ++i) assert(!it.opens(now += Step));
    it.open(now, Eyes);
    for (int i = 0; i < 10000; ++i, now += Step) assert(!it.left(now) && !it.right(now) && !it.taps(now));
    assert(!it.close());
}
