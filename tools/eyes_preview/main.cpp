/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "sheet.h"
#include <apps/app_eyes/view/eye_screen.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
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

private:
    uint32_t _now = 1000;
    std::unique_ptr<EyeScreen> _screen;
    std::vector<uint16_t> _picture = std::vector<uint16_t>(ScreenSize * ScreenSize);
};

// How bright the picture is in each of eight rings around the middle, 0..255.
constexpr int Bands = 8;
std::array<float, Bands> brightness(const std::vector<uint16_t>& picture)
{
    std::array<double, Bands> sum{};
    std::array<int, Bands> count{};
    for (int y = 0; y < ScreenSize; ++y) {
        for (int x = 0; x < ScreenSize; ++x) {
            const float distance = std::hypot(x - 232.5f, y - 232.5f);
            const int band       = int(distance * Bands / 230.0f);
            if (band >= Bands) continue;
            const uint16_t pixel = picture[y * ScreenSize + x];
            const int r = (pixel >> 11) * 255 / 31, g = (pixel >> 5 & 63) * 255 / 63, b = (pixel & 31) * 255 / 31;
            sum[band] += 0.30 * r + 0.59 * g + 0.11 * b;
            ++count[band];
        }
    }
    std::array<float, Bands> mean{};
    for (int band = 0; band < Bands; ++band) mean[band] = float(sum[band] / count[band]);
    return mean;
}

/**
 * @brief The frames of a scene, one for each refresh of the panel: a sheet of pictures, and the brightness of every
 * ring from frame to frame in numbers.
 */
class Scene {
public:
    Scene(std::string name, FILE* numbers) : _name(std::move(name)), _numbers(numbers) {}

    void run(Player& player, int frames, const std::string& title, bool marked = false)
    {
        for (int frame = 0; frame < frames; ++frame) {
            const auto& picture = player.run(1);
            char detail[48];
            std::snprintf(detail, sizeof(detail), "%.1f rad/s %s", player.screen().speed(),
                          player.screen().copies() ? "" : "table");
            _shots.push_back(preview::make_shot(picture, Size, std::to_string(_shots.size() + 1) + " " + title, detail,
                                                marked && frame == 0));
            _bright.push_back(brightness(picture));
        }
    }
    // A part of the scene that has nothing to do with the frames before it.
    void cut()
    {
        _cuts.push_back(int(_bright.size()));
    }

    void write(const std::filesystem::path& out)
    {
        preview::write_sheets(out, _name, _shots, 8, 100);
        // A step is the change from one frame to the next. A jump is a step that differs from the steps around it.
        std::fprintf(_numbers, "%s\nframe", _name.c_str());
        for (int band = 0; band < Bands; ++band) std::fprintf(_numbers, "   ring%d", band + 1);
        std::fprintf(_numbers, "   largest step, largest jump\n");
        float worst_step = 0.0f, worst_jump = 0.0f;
        int step_frame = 0, jump_frame = 0;
        for (int frame = 0; frame < int(_bright.size()); ++frame) {
            std::fprintf(_numbers, "%5d", frame + 1);
            float step = 0.0f, jump = 0.0f;
            const auto cut = [&](int at) { return std::find(_cuts.begin(), _cuts.end(), at) != _cuts.end(); };
            for (int band = 0; band < Bands; ++band) {
                std::fprintf(_numbers, " %7.1f", _bright[frame][band]);
                if (frame == 0 || cut(frame)) continue;
                const float now = _bright[frame][band] - _bright[frame - 1][band];
                step            = std::max(step, std::fabs(now));
                if (frame + 1 >= int(_bright.size()) || cut(frame + 1) || frame < 2 || cut(frame - 1)) continue;
                const float before = _bright[frame - 1][band] - _bright[frame - 2][band];
                const float after  = _bright[frame + 1][band] - _bright[frame][band];
                jump               = std::max(jump, std::fabs(now - 0.5f * (before + after)));
            }
            std::fprintf(_numbers, "   %6.1f %6.1f\n", step, jump);
            if (step > worst_step) worst_step = step, step_frame = frame + 1;
            if (jump > worst_jump) worst_jump = jump, jump_frame = frame + 1;
        }
        std::fprintf(_numbers, "largest step %.1f at frame %d, largest jump %.1f at frame %d\n\n", worst_step,
                     step_frame, worst_jump, jump_frame);
        std::printf("%-22s largest step %5.1f at frame %2d, largest jump %5.1f at frame %2d\n", _name.c_str(),
                    worst_step, step_frame, worst_jump, jump_frame);
    }

private:
    static constexpr int Size = 232;
    std::string _name;
    FILE* _numbers;
    std::vector<preview::Shot> _shots;
    std::vector<std::array<float, Bands>> _bright;
    std::vector<int> _cuts;
};

// One change from an eye at rest, with the frame before it.
void write_kind(const std::filesystem::path& out, FILE* numbers, const std::string& name, int from, int step,
                int frames = 48)
{
    Player player(from);
    player.run(120);
    Scene scene(name, numbers);
    scene.run(player, 1, "rest");
    player.screen().step(step);
    scene.run(player, frames - 1, std::to_string(from + 1) + (step > 0 ? " on" : " back"), true);
    scene.write(out);
}

// The eye that is given by its file in tools/eyes/patterns/, or by its number from 1 on: it must be there.
int eye_given(const char* word)
{
    const int count = int(designs().size());
    for (int i = 0; i < count; ++i)
        if (std::string(word) == design_file(i)) return i;
    char* end        = nullptr;
    const long place = std::strtol(word, &end, 10);
    if (end != word && *end == 0 && place >= 1 && place <= count) return int(place) - 1;
    std::printf("no eye is %s. Give a number from 1 to %d, or one of:", word, count);
    for (int i = 0; i < count; ++i) std::printf(" %s", design_file(i));
    std::printf("\n");
    std::exit(1);
}

}  // namespace

int main(int argc, char** argv)
{
    const std::filesystem::path out = argc > 1 ? argv[1] : "out";
    std::vector<int> given;  // The eyes that are named after the folder: a wrong one is said before anything is drawn.
    for (int i = 2; i < argc; ++i) given.push_back(eye_given(argv[i]));
    std::filesystem::create_directories(out);
    std::printf("EyeScreen: %zu bytes\n", sizeof(EyeScreen));

    // Every eye at rest, one after the other.
    Player player(0);
    player.run(90);
    const int count = int(designs().size());
    for (int i = 0; i < count; ++i) {
        char name[32];
        std::snprintf(name, sizeof(name), "eye-%02d.png", i + 1);
        preview::write_png(out / name, ScreenSize, ScreenSize, player.run(90).data());
        player.screen().step(1);
    }

    // Every kind of change, frame by frame: forward and backward, between simple and complex eyes.
    FILE* numbers = std::fopen((out / "brightness.txt").string().c_str(), "w");
    // Between two levels the first and the last pair of neighbours, and every pair with a brother's part.
    const auto pairs = [&](Level one, Level other) {
        std::vector<int> found;
        for (int i = 0; i < count; ++i)
            if (designs()[i].level == one && designs()[(i + 1) % count].level == other) found.push_back(i);
        if (found.size() > 2 && other != Level::Eternal) found = {found.front(), found.back()};
        return found;
    };
    constexpr std::array Levels = {Level::Tomoe, Level::Mangekyo, Level::Eternal, Level::Rinnegan};
    const auto write_pair = [&](int eye) {
        const int next = (eye + 1) % count;
        char name[32];
        std::snprintf(name, sizeof(name), "kind-%02d-%02d", eye + 1, next + 1);
        write_kind(out, numbers, name, eye, 1);
        std::snprintf(name, sizeof(name), "kind-%02d-%02d", next + 1, eye + 1);
        write_kind(out, numbers, name, next, -1);
    };
    for (const Level one : Levels)
        for (const Level other : Levels)
            for (const int eye : pairs(one, other)) write_pair(eye);
    // And all changes to and from the eyes that are given.
    for (const int eye : given) write_pair((eye + count - 1) % count), write_pair(eye);

    // Presses in the middle of a change: a second one of each kind, on and back.
    {
        Scene scene("kind-presses", numbers);
        struct Press {
            int from, first, wait, second;
        };
        const int awakening = pairs(Level::Tomoe, Level::Mangekyo).front();
        const int rings     = pairs(Level::Mangekyo, Level::Mangekyo).front();
        const int joining   = pairs(Level::Mangekyo, Level::Eternal).front();
        const int ripples   = pairs(Level::Eternal, Level::Rinnegan).front();
        for (const Press& press : {Press{0, 1, 6, 1}, {awakening, 1, 8, 1}, {rings, 1, 10, -1}, {joining, 1, 12, -1},
                                   {joining, 1, 12, 1}, {ripples, 1, 9, 1}, {ripples + 1, 1, 12, -1}}) {
            Player player(press.from);
            player.run(120);
            scene.cut();
            player.screen().step(press.first);
            scene.run(player, press.wait, std::to_string(press.from + 1) + (press.first > 0 ? " on" : " back"), true);
            player.screen().step(press.second);
            scene.run(player, 24 - press.wait, press.second > 0 ? "on" : "back", true);
        }
        scene.write(out);
    }
    std::fclose(numbers);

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

    // The eye alone: the first blink, and then a fight and its end.
    {
        Player alone(5);
        std::vector<preview::Shot> shots;
        const auto shoot = [&](const char* what, bool first) {
            alone.touch(false);
            const auto& picture = alone.run(1);
            shots.push_back(preview::make_shot(picture, 200, what, "", first));
        };
        while (alone.screen().life().quiet()) alone.touch(false), alone.run(1);
        for (int i = 0; i < 24; ++i) shoot("blink", i == 0);
        for (int i = 0; i < 40; ++i) alone.touch(false), alone.run(1);
        alone.screen().shake(0.9f);
        for (int i = 0; i < 48; ++i) shoot("shaken", i == 0);
        alone.screen().shake(0.0f);
        for (int i = 0; i < 48; ++i) shoot("over", i == 0), alone.touch(false), alone.run(1);
        preview::write_sheets(out, "alone", shots, 10, 6);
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
