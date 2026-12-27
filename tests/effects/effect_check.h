/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What the tests of the effects have in common: one effect alone, used as the life uses it, and what every effect
// must keep whatever it shows.
#pragma once
#include "../eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace eyes {

// One use of an effect, picture by picture.
struct Shown {
    Times times{};
    std::vector<Pose> poses;  // What it made of an empty pose in each picture, until it was over.
    std::vector<Lean> leans;  // Where it took the lids and the look in each of them.
    float took() const
    {
        return poses.size() * Refresh;
    }
};

// One use of an effect, for the words of a test that fails.
struct Use {
    const Effect& effect;
    const EyeDesign& eye;
    uint32_t seed;
    float pace;
    float stop_after = -1.0f;  // Seconds, or below zero if nothing cuts it short.

    // What an effect must keep: if this use of it does not, the test says which one it is, and ends.
    __attribute__((format(printf, 3, 4))) void keeps(bool kept, const char* what, ...) const
    {
        if (kept) return;
        std::printf("%s on %s, with seed %u and pace %.2f", effect.name(), eye.name, unsigned(seed), pace);
        if (stop_after >= 0.0f) std::printf(", stopped after %.3f s", stop_after);
        std::printf(": ");
        std::va_list more;
        va_start(more, what);
        std::vprintf(what, more);
        va_end(more);
        std::printf("\n");
        std::exit(1);
    }
};

// Uses it once: planned with these dice, begun, and stopped after so many seconds if that is not below zero. The seeds
// may be 1, 2, 3 and so on: dice that begin with a small number always throw a low one first, so they are spread here.
inline Shown show(Effect& effect, const EyeDesign& eye, uint32_t seed, float pace, float stop_after = -1.0f)
{
    const Use use{effect, eye, seed, pace, stop_after};
    use.keeps(effect.fits(eye), "fits() says that this eye cannot show it");
    use.keeps(effect.over() && effect.left() == 0.0f, "before it is used, over() must be true and left() 0");
    Dice dice(seed * 2654435761u);
    Shown shown;
    shown.times = effect.plan({eye, pace}, dice);
    use.keeps(effect.over(), "after plan() it is still over: nothing is seen of it before begin()");
    effect.begin();
    bool stopped = false;
    for (int i = 0;; ++i) {
        if (stop_after >= 0.0f && !stopped && i * Refresh >= stop_after) effect.stop(), stopped = true;
        effect.update(Refresh);
        if (effect.over()) break;
        Pose pose;
        effect.show(pose);
        shown.poses.push_back(pose);
        effect.lean(shown.leans.emplace_back());
        use.keeps(i < 900, "it does not end by itself: after %.0f s over() is still false", 900 * Refresh);
    }
    use.keeps(effect.left() == 0.0f, "it is over, and left() is %.3f instead of 0", effect.left());
    return shown;
}

// What every effect keeps, for this eye: it says truly how long it takes, it is the same again from the same dice,
// it ends by itself, soon when it is stopped, and it leaves nothing behind.
inline void check(Effect& effect, const EyeDesign& eye)
{
    assert(effect.name() && effect.name()[0] != 0);  // The previews and the tests call it by its name().
    float longest = 0.0f;
    for (uint32_t seed = 1; seed <= 30; ++seed) {
        for (const feel::Power& power : feel::Powers) {
            const Shown whole = show(effect, eye, seed, power.pace);
            const Times times = whole.times;
            const Use use{effect, eye, seed, power.pace};
            use.keeps(times.held > 0.0f && times.held <= times.over && times.over < 6.0f,
                      "plan() says held %.2f and over %.2f: it must be 0 < held <= over < 6 seconds", times.held,
                      times.over);
            use.keeps(!whole.poses.empty() && whole.took() < times.over + 1.5f,
                      "it takes %.2f s, and plan() said over %.2f", whole.took(), times.over);
            // Until the lids let go, it is in the picture.
            use.keeps(whole.took() >= times.held - Refresh,
                      "it is over after %.2f s, and plan() said held %.2f: the lids wait so long for something to see",
                      whole.took(), times.held);
            longest = std::max(longest, whole.took());
            const Shown again = show(effect, eye, seed, power.pace);
            use.keeps(
                again.poses == whole.poses,
                "used again with the same dice, it is not the same: begin() must reset all that update() has changed, "
                "and only plan() may throw the dice");
            for (const float after : {0.0f, 0.05f, 0.2f, 0.5f * times.held, times.held}) {
                const Shown cut = show(effect, eye, seed, power.pace, after);
                Use{effect, eye, seed, power.pace, after}.keeps(
                    cut.took() <= whole.took() + Refresh, "it takes %.2f s, longer than the %.2f s without the stop",
                    cut.took(), whole.took());
            }
        }
    }
    std::printf("%s on %s: it takes at most %.2f s\n", effect.name(), eye.name, longest);
}

}  // namespace eyes
