/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Turns every eye once around, in the smallest steps that there are: no picture may differ much from the one before.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_spin_test
#undef NDEBUG
#include "../main/apps/app_eyes/engine/view/eye_figure.h"
#include "../main/apps/app_eyes/engine/view/eye_raster.h"
#include "../main/apps/app_eyes/engine/view/iris.h"
#include <atomic>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <numbers>
#include <thread>
#include <vector>

using namespace eyes;

namespace {

constexpr float Around = 2.0f * std::numbers::pi_v<float>;
constexpr float Frame  = 1.0f / 60.0f;
constexpr int Strip    = EyeRaster::Strips / 2;  // Its rows go from the rim through the middle to the rim.

int green(uint16_t pixel)
{
    return __builtin_bswap16(pixel) >> 5 & 63;
}
int red(uint16_t pixel)
{
    return __builtin_bswap16(pixel) >> 11;
}

// The most pixels that change a lot in one step.
int turn(int eye)
{
    const auto figure = std::make_unique<EyeFigure>();
    const auto iris   = std::make_unique<Iris>();
    const auto raster = std::make_unique<EyeRaster>();
    iris->show(designs()[eye]);
    iris->set(1.0f, 1.0f, 0.0f);
    for (int half = 0; half < Iris::Halves; ++half) iris->update(half);

    // The table of the fast spin leaves out the angle of the whole eye: so the shapes themselves are turned.
    std::vector<Contour> contours(designs()[eye].contours.begin(), designs()[eye].contours.end());
    EyeDesign design = designs()[eye];
    design.contours  = contours;
    const Change change{.turn = 0.01f, .pace = 60.0f, .bounce = 0.0f, .morph = 0.9f, .shutter = 1.0f,
                        .spread = 0.9f};
    std::vector<uint16_t> pixels(ScreenSize * EyeRaster::StripRows), before;
    int most = 0;
    for (int step = 0; step <= EyeFigure::FullTurn; ++step) {
        for (auto& contour : contours) contour.angle += Around / EyeFigure::FullTurn;
        figure->show(design, 1, change);
        while (figure->changing()) figure->update(Frame);
        // Just fast enough for the table: the smaller the iris, the longer the arc of the same blur at its rim.
        const float speed = std::max(6.0f, 1.05f * EyeRaster::turnArc() / Frame);
        figure->turn(0.0f, speed, Frame);
        raster->begin(*figure, 1.0f, speed * Frame);
        assert(raster->copies() == 0);
        for (int half = 0; half < EyeRaster::Halves; ++half) raster->build(half, *figure, *iris);
        raster->end();
        for (int half = 0; half < EyeRaster::Halves; ++half) raster->draw(Strip, half, *iris, pixels.data());
        int changed = 0;
        for (std::size_t i = 0; i < before.size(); ++i) {
            changed += std::abs(red(pixels[i]) - red(before[i])) > 8 || std::abs(green(pixels[i]) - green(before[i])) > 16;
        }
        most   = std::max(most, changed);
        before = pixels;
    }
    return most;
}

}  // namespace

int main()
{
    const int count = int(designs().size());
    std::vector<int> most(count);
    std::atomic<int> next{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < 6; ++i) {
        threads.emplace_back([&] {
            for (int eye = next++; eye < count; eye = next++) most[eye] = turn(eye);
        });
    }
    for (auto& thread : threads) thread.join();
    int worst = 0;
    for (int eye = 0; eye < count; ++eye) {
        if (most[eye] > 40) std::printf("eye %d: %d pixels change at once\n", eye + 1, most[eye]);
        worst = std::max(worst, most[eye]);
    }
    std::printf("at most %d pixels\n", worst);
    assert(worst <= 40);
    std::puts("ok");
}
