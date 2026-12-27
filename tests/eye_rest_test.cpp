/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Every eye comes to rest without a last sudden step: after a change in both directions, and after a turn by hand.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_rest_test
#undef NDEBUG
#include <apps/app_eyes/engine/view/eye_screen.h>
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <thread>
#include <vector>

using namespace eyes;

namespace {

constexpr float Refresh = 0.016822f;
constexpr float Slow    = 1.0f;  // Radians per second: from here on the eye is about to stop.
constexpr int Step      = 6;     // Of 190 levels of brightness. Less cannot be seen in a single pixel.
constexpr int Allowed   = 400;   // The sum of what a picture may change more than those around it.

int brightness(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return (c >> 11) * 2 + (c >> 5 & 63) + (c & 31) * 2;
}

struct Picture {
    int change  = 0;
    float speed = 0.0f;
};

// The largest step near the end, compared with the two pictures before and after it.
int worst(int eye, int direction, float flick)
{
    const auto screen = std::make_unique<EyeScreen>(eye);
    std::vector<uint16_t> strip(ScreenSize * EyeRaster::StripRows), last(ScreenSize * ScreenSize);
    uint32_t now    = 1000;
    const auto draw = [&] {
        screen->update(Refresh);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen->prepare(half);
        screen->finish();
        int change = 0;
        for (int i = 0; i < EyeRaster::Strips; ++i) {
            const int left  = EyeScreen::border(i);
            const int width = ScreenSize - 2 * left;
            for (int half = 0; half < EyeScreen::Halves; ++half) screen->draw(i, half, strip.data());
            for (int row = 0; row < EyeRaster::StripRows && i * EyeRaster::StripRows + row < ScreenSize; ++row) {
                for (int x = 0; x < width; ++x) {
                    uint16_t& before  = last[(i * EyeRaster::StripRows + row) * ScreenSize + left + x];
                    const int by      = std::abs(brightness(strip[row * width + x]) - brightness(before));
                    before            = strip[row * width + x];
                    change += by > Step ? by : 0;
                }
            }
        }
        return Picture{change, screen->speed()};
    };
    for (int i = 0; i < 30; ++i) draw();
    screen->touch(false, 0, 0, now);
    screen->step(direction);
    std::vector<Picture> pictures;
    float angle = 0.0f;
    for (int i = 0; i < (flick != 0.0f ? 560 : 170); ++i) {
        const bool finger = flick != 0.0f && i >= 40 && i < 48;
        if (finger) angle += flick * Refresh;
        screen->touch(finger, 233 + int(180.0f * std::cos(angle)), 233 + int(180.0f * std::sin(angle)), now += 17);
        const Picture picture = draw();
        if (!screen->life().quiet()) break;  // The first blink: the eye has come to rest long ago.
        pictures.push_back(picture);
    }
    assert(screen->speed() == 0.0f);
    int most = 0;
    for (std::size_t i = flick != 0.0f ? 52 : 20; i + 2 < pictures.size(); ++i) {
        if (std::fabs(pictures[i].speed) > Slow) continue;
        const int around = std::max({pictures[i - 2].change, pictures[i - 1].change, pictures[i + 1].change,
                                     pictures[i + 2].change});
        most             = std::max(most, pictures[i].change - around * 13 / 10);
    }
    return most;
}

}  // namespace

int main()
{
    struct Case {
        int eye, direction;
        float flick;
        int most = 0;
    };
    std::vector<Case> cases;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        for (const int direction : {1, -1}) {
            for (const float flick : {0.0f, 6.0f, -9.0f}) cases.push_back({eye, direction, flick});
        }
    }
    std::atomic<std::size_t> next{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < 6; ++i) {
        threads.emplace_back([&] {
            for (std::size_t c = next++; c < cases.size(); c = next++)
                cases[c].most = worst(cases[c].eye, cases[c].direction, cases[c].flick);
        });
    }
    for (auto& thread : threads) thread.join();
    int most = 0;
    for (const Case& c : cases) {
        most = std::max(most, c.most);
        if (c.most > Allowed)
            std::printf("from %s by %d, flick %.0f: a last step on the way to rest changes %d, and may change %d\n",
                        design_file(c.eye), c.direction, c.flick, c.most, Allowed);
    }
    if (most > Allowed)
        std::printf(
            "A change with a large pull does that: it follows the speed to the very end. Try a smaller pull.\n");
    std::printf("%zu stops, at most %d\n", cases.size(), most);
    assert(most <= Allowed);
    std::puts("ok");
}
