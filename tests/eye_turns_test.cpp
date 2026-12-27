/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Whose pattern goes with a finger, in the watch as it comes: a finger goes around the middle of each eye. All that
// have a shape that one can see turn do so. Four Rinnegan are rings that are the same all around, and do not. Their
// characters say it (Turns), and one that says it wrongly would be found by no other test.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>

using namespace eyes;

// A key takes such rings to the next eye by waves, as it does the others without a white, and nothing turns on the way.
void waves()
{
    for (const EyeDesign& from : designs()) {
        for (const EyeDesign& to : designs()) {
            if (&from == &to || (from.white && to.white)) continue;
            const Change& change  = changes::between(from, to).change;
            const std::string way = std::string(from.name) + " to " + to.name;
            need(change.colours == Colours::Ripples, way + ": by waves");
            need(characters::both_turn(from, to) || (change.turn == 0.0f && change.swing == 0.0f),
                 way + ": nothing turns if one of them does not");
        }
    }
}

constexpr const char* Rings[] = {"nagato", "momoshiki", "momoshiki_gold", "urashiki_blue"};

int main()
{
    constexpr float Around = 1.5f;  // So far the finger goes, in radians.
    constexpr int Pictures = 60;
    int number             = 0;
    waves();
    for (const EyeDesign& eye : designs()) {
        const std::string who = eye.name;
        const bool turns =
            std::none_of(std::begin(Rings), std::end(Rings), [&](auto name) { return eye_named(name) == number; });
        need(bool(characters::of(eye).turns) == turns, who + ": its character says whether it turns");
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
        if (!turns) {
            need(turned == 0.0f, who + ": the finger does not turn its rings, " + std::to_string(turned));
            continue;
        }
        need(turned > 0.5f * Around, who + ": the finger takes its pattern along, " + std::to_string(turned));
    }
}
