/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Every eye of the pack turns its pattern: a finger that goes around the middle takes it along. It is for a pack whose
// eyes are all of that kind, as those of the watch as it comes. Their characters say it (Turns), and a character of a
// single eye that says no would take it from that eye alone, which no other test would find.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <cmath>
#include <memory>
#include <string>

using namespace eyes;

int main()
{
    constexpr float Around = 1.5f;  // So far the finger goes, in radians.
    constexpr int Pictures = 60;
    int number             = 0;
    for (const EyeDesign& eye : designs()) {
        const std::string who = eye.name;
        need(characters::of(eye).turns, who + ": its character says that it turns");
        const auto screen = std::make_unique<EyeScreen>(number++);
        uint32_t now      = 1000;
        const auto step   = [&](bool down, float angle) {
            const float middle = ScreenSize / 2.0f;
            screen->touch(down, int(middle + 150.0f * std::cos(angle)), int(middle + 150.0f * std::sin(angle)),
                          now += 17);
            screen->update(Refresh);
            screen->finish();
        };
        for (int i = 0; i < 400; ++i) step(false, 0.0f);
        const float before = screen->figure().turnedByHand();
        for (int i = 0; i < Pictures; ++i) step(true, Around * float(i) / Pictures);
        const float turned = std::fabs(std::remainder(screen->figure().turnedByHand() - before, 6.2831853f));
        need(turned > 0.5f * Around, who + ": the finger takes its pattern along, " + std::to_string(turned));
    }
}
