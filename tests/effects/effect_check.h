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
#include <vector>

namespace eyes {

// One use of an effect, picture by picture.
struct Shown {
    Times times{};
    std::vector<Pose> poses;  // What it made of an empty pose in each picture, until it was over.
    float took() const
    {
        return poses.size() * Refresh;
    }
};

// Uses it once: planned with these dice, begun, and stopped after so many seconds if that is not below zero.
inline Shown show(Effect& effect, const EyeDesign& eye, uint32_t seed, float pace, float stop_after = -1.0f)
{
    assert(effect.fits(eye) && effect.over() && effect.left() == 0.0f);
    Dice dice(seed);
    Shown shown;
    shown.times = effect.plan({eye, pace}, dice);
    assert(effect.over());  // Nothing is seen of a plan.
    effect.begin();
    bool stopped = false;
    for (int i = 0;; ++i) {
        if (stop_after >= 0.0f && !stopped && i * Refresh >= stop_after) effect.stop(), stopped = true;
        effect.update(Refresh);
        if (effect.over()) break;
        Pose pose;
        effect.show(pose);
        shown.poses.push_back(pose);
        assert(i < 900);  // It ends by itself.
    }
    assert(effect.left() == 0.0f);
    return shown;
}

// What every effect keeps, for this eye: it says truly how long it takes, it is the same again from the same dice,
// it ends by itself, soon when it is stopped, and it leaves nothing behind.
inline void check(Effect& effect, const EyeDesign& eye)
{
    assert(effect.name() && effect.name()[0] != 0);
    float longest = 0.0f;
    for (uint32_t seed = 1; seed <= 30; ++seed) {
        for (const feel::Power& power : feel::Powers) {
            const Shown whole = show(effect, eye, seed, power.pace);
            const Times times = whole.times;
            assert(times.held > 0.0f && times.held <= times.over && times.over < 6.0f);
            assert(!whole.poses.empty() && whole.took() < times.over + 1.5f);
            // Until the lids let go, it is in the picture.
            assert(whole.took() >= times.held - Refresh);
            longest = std::max(longest, whole.took());
            const Shown again = show(effect, eye, seed, power.pace);
            assert(again.poses == whole.poses);
            for (const float after : {0.0f, 0.05f, 0.2f, 0.5f * times.held, times.held}) {
                const Shown cut = show(effect, eye, seed, power.pace, after);
                assert(cut.took() <= whole.took() + Refresh);
            }
        }
    }
    std::printf("%s on %s: it takes at most %.2f s\n", effect.name(), eye.name, longest);
}

}  // namespace eyes
