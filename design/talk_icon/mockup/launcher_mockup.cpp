/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Draws the launcher on the computer with the firmware's own scene, fonts, renderer and baked icons.
//   launcher_mockup <icon: current|a|b|c> <carousel offset in pixels> <output.ppm>
#include <launcher_scene.h>
#include <mooncake_ui/render/software_rasterizer.h>
#include <icon_badge.h>
#include <icon_clock.h>
#include <icon_fft.h>
#include <icon_fluidbox.h>
#include <icon_imu.h>
#include <icon_lucky_wheel.h>
#include <icon_setup.h>
#include <icon_stopwatch.h>
#include <icon_sweep.h>
#include <icon_talk.h>
#include <icon_talk_a.h>
#include <icon_talk_b.h>
#include <icon_talk_c.h>
#include <icon_watch_face.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace mcui::render;
using namespace stopwatch_assets;

namespace {

constexpr int16_t ScreenSize = 466;

class Panel final : public IDisplayBackend {
public:
    DisplayCaps Caps() const override
    {
        return {.width = ScreenSize, .height = ScreenSize, .align_x = 2, .align_y = 2};
    }
    void Present(const Rect& area, const Surface& source) override
    {
        for (int16_t y = 0; y < area.height; ++y) {
            std::copy_n(source.RowPtr(y), area.width, pixels.data() + (area.y + y) * ScreenSize + area.x);
        }
    }
    std::vector<uint16_t> pixels = std::vector<uint16_t>(ScreenSize * ScreenSize);
};

mooncake::AppProps_t app(const char* name, const SurfaceView& icon)
{
    return {{name, const_cast<SurfaceView*>(&icon)}};
}

}  // namespace

int main(int argc, char** argv)
{
    if (argc != 4) return 2;
    const SurfaceView& talk = !std::strcmp(argv[1], "a")   ? icon_talk_a
                              : !std::strcmp(argv[1], "b") ? icon_talk_b
                              : !std::strcmp(argv[1], "c") ? icon_talk_c
                                                           : icon_talk;
    // Names and order as installed in main/main.cpp.
    const std::vector<mooncake::AppProps_t> apps{
        app("AlarmClock", icon_clock), app("WatchFace", icon_watch_face),   app("Stopwatch", icon_stopwatch),
        app("Badge", icon_badge),      app("IMU", icon_imu),                app("Audio.FFT", icon_fft),
        app("LuckyWheel", icon_lucky_wheel), app("Sweep", icon_sweep),      app("Talk", talk),
        app("Settings", icon_setup),   app("FluidBox", icon_fluidbox),
    };

    std::vector<DrawCmd> commands(view::LauncherFixedCommands + apps.size());
    DisplayList list(commands.data(), commands.size());
    const Rect screen{0, 0, ScreenSize, ScreenSize};
    Canvas canvas(list, screen);
    view::draw_launcher_scene(canvas, screen,
                              {.apps          = apps,
                               .page          = 8,
                               .offset        = std::atoi(argv[2]),
                               .minute        = 10 * 60 + 8,
                               .status_y      = -85,  // Hidden, as at rest.
                               .battery_level = 80,
                               .charging      = false});

    Panel panel;
    SoftwareRasterizer rasterizer;
    constexpr int16_t Rows = 16;
    std::vector<uint16_t> strip(ScreenSize * Rows);
    Compositor compositor(panel, rasterizer,
                          {.mode = RenderMode::kPartialStrip, .primary_surface = {strip.data(), ScreenSize, Rows, ScreenSize}});
    if (compositor.RenderFrame(list).status != RenderStatus::kOk) return 1;

    std::FILE* file = std::fopen(argv[3], "wb");
    if (!file) return 1;
    std::fprintf(file, "P6\n%d %d\n255\n", ScreenSize, ScreenSize);
    for (const uint16_t p : panel.pixels) {
        const int r = p >> 11, g = p >> 5 & 63, b = p & 31;
        const uint8_t rgb[] = {uint8_t(r << 3 | r >> 2), uint8_t(g << 2 | g >> 4), uint8_t(b << 3 | b >> 2)};
        std::fwrite(rgb, 1, 3, file);
    }
    return std::fclose(file);
}
