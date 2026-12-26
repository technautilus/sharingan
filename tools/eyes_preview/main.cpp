/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "sheet.h"
#include <apps/app_eyes/view/eye_screen.h>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

using namespace eyes;

namespace {

class Player {
public:
    explicit Player(int eye) : _screen(std::make_unique<EyeScreen>(eye)) {}

    EyeScreen& screen()
    {
        return *_screen;
    }
    uint32_t now() const
    {
        return _now;
    }
    const std::vector<uint16_t>& run(int ms)
    {
        for (const uint32_t end = _now + ms; _now < end;) {
            _now += 17;
            _screen->update(_now);
            for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
                std::vector<uint16_t> pixels(ScreenSize * EyeRaster::StripRows);
                const int left  = _screen->draw(strip, pixels.data());
                const int width = ScreenSize - 2 * left;
                for (int row = 0; row < EyeRaster::StripRows; ++row) {
                    const int y = strip * EyeRaster::StripRows + row;
                    if (y >= ScreenSize) break;
                    for (int x = 0; x < width; ++x)
                        _picture[y * ScreenSize + left + x] = __builtin_bswap16(pixels[row * width + x]);
                }
            }
        }
        return _picture;
    }

private:
    std::unique_ptr<EyeScreen> _screen;
    uint32_t _now = 1000;
    std::vector<uint16_t> _picture = std::vector<uint16_t>(ScreenSize * ScreenSize);
};

}  // namespace

int main(int argc, char** argv)
{
    const std::filesystem::path out = argc > 1 ? argv[1] : "out";
    std::filesystem::create_directories(out);
    std::printf("EyeScreen: %zu bytes\n", sizeof(EyeScreen));

    // Every eye at rest, one after the other, and with its name.
    Player player(0);
    player.run(1500);
    const int count = int(designs().size());
    for (int i = 0; i < count; ++i) {
        char name[32];
        std::snprintf(name, sizeof(name), "eye-%02d.png", i + 1);
        preview::write_png(out / name, ScreenSize, ScreenSize, player.run(1500).data());
        std::snprintf(name, sizeof(name), "name-%02d.png", i + 1);
        player.screen().showName(player.now());
        preview::write_png(out / name, ScreenSize, ScreenSize, player.run(500).data());
        player.run(4500);
        player.screen().step(1);
    }

    // Changes, frame by frame.
    for (const auto& [from, step] : {std::pair{0, 1}, {1, 1}, {2, 1}, {3, 1}, {5, 1}, {12, 1}, {18, 1}, {19, 1}, {21, -1}}) {
        Player change(from);
        change.run(2000);
        change.screen().step(step);
        std::vector<preview::Shot> shots;
        for (int frame = 0; frame < 20; ++frame)
            shots.push_back(preview::make_shot(change.run(frame < 12 ? 34 : 51), 200, std::to_string(change.now()), ""));
        preview::write_sheets(out, "change-" + std::to_string(from + 1) + (step > 0 ? "-on" : "-back"), shots, 10, 2);
    }

    // Presses in the middle of a change end at the right eye.
    Player quick(0);
    for (int i = 0; i < 40; ++i) {
        quick.screen().step(1);
        quick.run(60);
    }
    preview::write_png(out / "quick.png", ScreenSize, ScreenSize, quick.run(1500).data());
    std::printf("after 40 quick steps: %d of %d\n", quick.screen().current() + 1, count);
    return 0;
}
