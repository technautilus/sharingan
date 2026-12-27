/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What the tests of single changes have in common. What every change must keep is tested by eye_changes_test.cpp.
#pragma once
#include "../eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

namespace eyes {

// One picture of a change, as numbers.
struct Seen {
    float way, smear;
    float lit;    // The part of the iris that is not black,
    float outer;  // and the same of its half that is further from the middle.
    bool changing;
    float turned;  // The angle of the whole eye.
};

struct Press {
    int picture, eye;  // Before this picture a key takes the screen to this eye.
};

// An eye that has come to rest, and then the keys.
inline std::vector<Seen> film(int from, const std::vector<Press>& presses, int pictures = 90)
{
    const auto screen = std::make_unique<EyeScreen>(from);
    Picture picture;
    for (int i = 0; i < 100; ++i) screen->update(Refresh);  // Shorter than the time to the first blink.
    std::vector<Seen> all;
    for (int i = 0; i < pictures; ++i) {
        for (const Press& press : presses)
            if (press.picture == i) screen->step(press.eye - screen->current());
        draw(*screen, picture);
        int count = 0, lit = 0, outer = 0, outer_lit = 0;
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const float distance = std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) / feel::Size;
                if (distance > 220.0f) continue;  // The rim itself is dark.
                const bool light = brightness(picture[y * ScreenSize + x]) > 12;
                ++count, lit += light;
                if (distance > 110.0f) ++outer, outer_lit += light;
            }
        }
        const EyeFigure& figure = screen->figure();
        all.push_back({figure.way(), figure.smear(), float(lit) / count, float(outer_lit) / outer, figure.changing(),
                       figure.turned()});
    }
    assert(screen->current() == (presses.empty() ? from : presses.back().eye));
    return all;
}

// Whether two eyes get this change, both ways.
inline bool gets(const char* one, const char* other, const Change& change)
{
    const EyeDesign &a = designs()[eye_named(one)], &b = designs()[eye_named(other)];
    return &changes::Roster::pick(a, b).change == &change && &changes::Roster::pick(b, a).change == &change;
}

}  // namespace eyes
