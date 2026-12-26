/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Every change without ripples, in both directions and with a second press in the middle: no spot of a few pixels may stand out from
// all that is around it in the blurred pictures.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_change_test
#undef NDEBUG
#include <apps/app_eyes/view/eye_screen.h>
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdio>
#include <memory>
#include <thread>
#include <vector>

using namespace eyes;

namespace {

constexpr float Refresh = 0.016822f;
constexpr int Blocks    = ScreenSize / 2;
constexpr int FirstRinnegan = 20;
constexpr int Around    = 3;    // Blocks from one to those that it is compared with.
constexpr int Dark      = 100;  // Of 4 times 190 levels of brightness. Below this nothing can be seen.
constexpr int Allowed   = 90;   // Per cent of the brightness: small shapes of the eyes are not all black in a blur.

int brightness(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return (c >> 11) * 2 + (c >> 5 & 63) + (c & 31) * 2;
}

struct Case {
    int eye, direction, second;  // The picture with the second press, or 0.
    int most = 0, picture = 0, x = 0, y = 0;
};

void run(Case& test)
{
    const auto screen = std::make_unique<EyeScreen>(test.eye);
    std::vector<uint16_t> strip(ScreenSize * EyeRaster::StripRows);
    std::vector<int> blocks(Blocks * Blocks);
    const auto draw = [&] {
        screen->update(Refresh);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen->prepare(half);
        screen->finish();
        std::fill(blocks.begin(), blocks.end(), 0);
        for (int i = 0; i < EyeRaster::Strips; ++i) {
            const int left = EyeScreen::border(i), width = ScreenSize - 2 * left;
            for (int half = 0; half < EyeScreen::Halves; ++half) screen->draw(i, half, strip.data());
            for (int row = 0; row < EyeRaster::StripRows; ++row) {
                const int y = i * EyeRaster::StripRows + row;
                if (y >= ScreenSize) break;
                for (int x = 0; x < width; ++x) blocks[y / 2 * Blocks + (left + x) / 2] += brightness(strip[row * width + x]);
            }
        }
    };
    for (int i = 0; i < 90; ++i) draw();
    screen->step(test.direction);
    for (int picture = 1; picture < 45; ++picture) {
        if (picture == test.second) screen->step(test.direction);
        draw();
        if (screen->copies() != 0) continue;
        for (int y = Around; y + Around < Blocks; ++y) {
            for (int x = Around; x + Around < Blocks; ++x) {
                const int here = blocks[y * Blocks + x];
                int low = 100000, high = 0;
                const auto look = [&](int dx, int dy) {
                    low  = std::min(low, blocks[(y + dy) * Blocks + x + dx]);
                    high = std::max(high, blocks[(y + dy) * Blocks + x + dx]);
                };
                for (int i = -Around; i < Around; ++i) look(i, -Around), look(Around, i), look(-i, Around), look(-Around, -i);
                // The lighter one of the two is the measure: a black spot in a dark red is seen as well.
                const int out = 100 * std::max(low - here, here - high) / std::max({low, here, Dark});
                if (out > test.most) test.most = out, test.picture = picture, test.x = 2 * x, test.y = 2 * y;
            }
        }
    }
}

}  // namespace

int main()
{
    std::vector<Case> cases;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        for (const int direction : {1, -1}) {
            for (const int second : {0, 5, 11, 17}) {
                // Ripples press real shapes so flat that they look like that.
                const int last = eye + (second > 0 ? 2 : 1) * direction;
                if (std::max(eye, last) < FirstRinnegan && last >= 0) cases.push_back({eye, direction, second});
            }
        }
    }
    std::atomic<std::size_t> next{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < 6; ++i) {
        threads.emplace_back([&] {
            for (std::size_t c = next++; c < cases.size(); c = next++) run(cases[c]);
        });
    }
    for (auto& thread : threads) thread.join();
    int most = 0;
    for (const Case& c : cases) {
        most = std::max(most, c.most);
        if (c.most > Allowed) {
            std::printf("from eye %d by %d, second press %d: picture %d has a spot at %d, %d (%d)\n", c.eye + 1,
                        c.direction, c.second, c.picture, c.x, c.y, c.most);
        }
    }
    std::printf("%zu changes, at most %d\n", cases.size(), most);
    assert(most <= Allowed);
    std::puts("ok");
}
