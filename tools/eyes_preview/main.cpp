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
#include <thread>
#include <vector>

using namespace eyes;

namespace {

constexpr float Refresh = 0.016822f;  // Seconds: one picture of the panel.

// Both halves of a piece of work at the same time, like the two cores of the watch.
template <typename Work>
void both(Work work)
{
    std::thread other([&] { work(1); });
    work(0);
    other.join();
}

class Player {
public:
    explicit Player(int eye) : _screen(std::make_unique<EyeScreen>(eye)) {}

    EyeScreen& screen()
    {
        return *_screen;
    }
    // The picture after this many refreshes of the panel.
    const std::vector<uint16_t>& run(int frames)
    {
        for (int frame = 0; frame < frames; ++frame) {
            _screen->update(Refresh);
            both([&](int half) { _screen->prepare(half); });
            _screen->finish();
            for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
                std::vector<uint16_t> pixels(ScreenSize * EyeRaster::StripRows);
                const int left  = EyeScreen::border(strip);
                const int width = ScreenSize - 2 * left;
                both([&](int half) { _screen->draw(strip, half, pixels.data()); });
                _screen->drawName(strip, pixels.data());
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

    // A finger on the glass for one frame.
    void touch(bool down, int x = 0, int y = 0)
    {
        _screen->touch(down, x, y, _now);
        _now += 17;
    }
    void tap()
    {
        touch(false);
        touch(true, 233, 233);
        touch(false);
    }

private:
    uint32_t _now = 1000;
    std::unique_ptr<EyeScreen> _screen;
    std::vector<uint16_t> _picture = std::vector<uint16_t>(ScreenSize * ScreenSize);
};

// Every frame of the first second after the steps, and how the method of drawing changes.
void write_change(const std::filesystem::path& out, const std::string& name, Player& player)
{
    std::vector<preview::Shot> shots;
    for (int frame = 1; frame <= 60; ++frame) {
        const auto& picture = player.run(1);
        const int copies    = player.screen().copies();
        char speed[32];
        std::snprintf(speed, sizeof(speed), "%.1f rad/s", player.screen().speed());
        shots.push_back(preview::make_shot(picture, 200, std::to_string(frame) + (copies ? " outlines" : " table"),
                                           speed, copies == 0));
        if (frame <= 2 || (frame >= 19 && frame <= 23)) {
            preview::write_png(out / (name + "-frame-" + std::to_string(frame) + ".png"), ScreenSize, ScreenSize,
                               picture.data());
        }
    }
    preview::write_sheets(out, name, shots, 10, 6);
}

}  // namespace

int main(int argc, char** argv)
{
    const std::filesystem::path out = argc > 1 ? argv[1] : "out";
    std::filesystem::create_directories(out);
    std::printf("EyeScreen: %zu bytes\n", sizeof(EyeScreen));

    // Every eye at rest, one after the other, and with its name.
    Player player(0);
    player.run(90);
    const int count = int(designs().size());
    for (int i = 0; i < count; ++i) {
        char name[32];
        std::snprintf(name, sizeof(name), "eye-%02d.png", i + 1);
        preview::write_png(out / name, ScreenSize, ScreenSize, player.run(90).data());
        std::snprintf(name, sizeof(name), "name-%02d.png", i + 1);
        player.tap();
        preview::write_png(out / name, ScreenSize, ScreenSize, player.run(30).data());
        player.tap();
        player.run(30);
        player.screen().step(1);
    }

    // Changes, frame by frame.
    for (const auto& [from, step] : {std::pair{0, 1}, {1, 1}, {2, 1}, {3, 1}, {5, 1}, {12, 1}, {18, 1}, {19, 1}, {21, -1}}) {
        Player change(from);
        change.run(120);
        change.screen().step(step);
        write_change(out, "change-" + std::to_string(from + 1) + (step > 0 ? "-on" : "-back"), change);
    }

    // A second press in the middle of a change, and one that goes back.
    for (const int second : {1, -1}) {
        Player press(0);
        press.run(120);
        press.screen().step(1);
        press.run(9);
        press.screen().step(second);
        write_change(out, second > 0 ? "press-on" : "press-back", press);
    }

    // A flick with the finger, and a press while the eye still turns fast.
    {
        Player flick(5);
        flick.run(120);
        flick.touch(false);
        std::vector<preview::Shot> shots;
        for (int frame = 0; frame < 40; ++frame) {
            const float angle = frame * 0.17f;
            flick.touch(frame < 8, 233 + int(150 * std::cos(angle)), 233 + int(150 * std::sin(angle)));
            if (frame == 24) flick.screen().step(1);
            const auto& picture = flick.run(1);
            char speed[32];
            std::snprintf(speed, sizeof(speed), "%.1f rad/s", flick.screen().speed());
            shots.push_back(preview::make_shot(picture, 200, frame < 8 ? "finger" : frame < 24 ? "run" : "change", speed,
                                               frame == 24));
        }
        preview::write_sheets(out, "flick", shots, 10, 4);
    }

    // Presses in the middle of a change end at the right eye.
    Player quick(0);
    for (int i = 0; i < 40; ++i) {
        quick.screen().step(1);
        quick.run(4);
    }
    preview::write_png(out / "quick.png", ScreenSize, ScreenSize, quick.run(90).data());
    std::printf("after 40 quick steps: %d of %d\n", quick.screen().current() + 1, count);
    return 0;
}
