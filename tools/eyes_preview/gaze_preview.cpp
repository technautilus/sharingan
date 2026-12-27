/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Pictures of the eye that is alive, drawn by the watch's own code: scenes as films, picture by picture as the panel
// shows them, and single poses. The files are raw: red, green and blue of each pixel, one picture after the other.
// ImageMagick reads one of them with `magick -size 233x233 -depth 8 rgb:- picture.png`.
//
//   build/eyes_preview/gaze_preview film   out.rgb itachi 20 [shrink [seed [shake_from shake_to [how_hard [key_at [taps]]]]]]
//   build/eyes_preview/gaze_preview effect out.rgb itachi afterimage [shrink [seed]]
//   build/eyes_preview/gaze_preview poses  out.rgb itachi
//   build/eyes_preview/gaze_preview work
//
// An eye is named by its file in tools/eyes/patterns/, as here, or by the name that the file gives it.
#include "../../tests/eye_pictures.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>

using namespace eyes;

namespace {

// The light of a level of the panel, and back.
float light(int level, int levels)
{
    return std::pow(float(level) / (levels - 1), 2.2f);
}
int level(float light, int levels)
{
    return std::min(int(std::pow(std::clamp(light, 0.0f, 1.0f), 1.0f / 2.2f) * (levels - 1) + 0.5f), levels - 1);
}

// Raw pictures in a file, one after the other: red, green and blue of every pixel. Smaller, each pixel is the mean
// of the light of those that it stands for.
class Film {
public:
    Film(const char* path, int shrink) : _file(std::fopen(path, "wb")), _shrink(shrink)
    {
        if (!_file) std::printf("cannot write %s\n", path), std::exit(1);
    }
    ~Film()
    {
        std::fclose(_file);
    }
    void add(const Picture& picture)
    {
        const int size = ScreenSize / _shrink;
        std::vector<uint8_t> bytes(size * size * 3);
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                float r = 0, g = 0, b = 0;
                for (int i = 0; i < _shrink * _shrink; ++i) {
                    const int c = __builtin_bswap16(picture[(y * _shrink + i / _shrink) * ScreenSize + x * _shrink + i % _shrink]);
                    r += light(c >> 11, 32), g += light(c >> 5 & 63, 64), b += light(c & 31, 32);
                }
                const float share = 1.0f / (_shrink * _shrink);
                uint8_t* to       = &bytes[(y * size + x) * 3];
                to[0] = uint8_t(level(r * share, 256)), to[1] = uint8_t(level(g * share, 256)), to[2] = uint8_t(level(b * share, 256));
            }
        }
        std::fwrite(bytes.data(), 1, bytes.size(), _file);
        ++_count;
    }
    int count() const
    {
        return _count;
    }

private:
    FILE* _file;
    int _shrink;
    int _count = 0;
};

// Beside a film there is a line for each picture: what the life gave.
class Notes {
public:
    explicit Notes(const char* film) : _lines(std::fopen((std::string(film) + ".txt").c_str(), "w"))
    {
        if (!_lines) std::printf("cannot write the notes of %s\n", film), std::exit(1);
    }
    ~Notes()
    {
        std::fclose(_lines);
    }
    void add(int picture, float time, const EyeScreen& screen)
    {
        const Life::Pose pose = screen.life().pose();
        std::fprintf(_lines, "%d %.3f look %.3f %.3f upper %.3f lower %.3f glare %.3f white %.3f near %.3f tight %.3f speed %.2f "
                             "split %.3f glow %.3f negative %.3f %.3f blood %.3f %.3f copies %d%s\n",
                     picture, time, pose.look.x, pose.look.y, pose.upper, pose.lower, pose.glare, pose.white, pose.near,
                     pose.tight, screen.speed(), pose.split, pose.glow, pose.negative.from, pose.negative.to, pose.blood.from,
                     pose.blood.to, screen.copies(), screen.life().casting() ? " power" : "");
    }

private:
    FILE* _lines;
};

// One eye on the screen for some seconds, as the watch shows it. The watch may be shaken for a while, a key may be
// pressed, and a finger may tap: at the seconds in a list like 2,6.5.
void film(const char* path, const char* name, float seconds, int shrink, uint32_t seed, float shake_from, float shake_to,
          float how_hard, float key_at, const char* taps)
{
    constexpr float TapTime = 0.07f;  // Seconds that the finger is on the glass.
    std::vector<float> tapped;
    for (const char* at = taps; at && *at;) {
        char* end = nullptr;
        tapped.push_back(std::strtof(at, &end));
        at = *end == ',' ? end + 1 : end;
        if (end == at && *end != '\0') break;
    }
    Film film(path, shrink);
    Notes notes(path);
    const auto screen = std::make_unique<EyeScreen>(eye_named(name), seed);
    Picture picture;
    bool pressed = false;
    for (float time = 0.0f; time < seconds; time += Refresh) {
        screen->shake(time >= shake_from && time < shake_to ? how_hard : 0.0f);
        if (key_at >= 0.0f && time >= key_at && !pressed) screen->step(1), pressed = true;
        bool finger = false;
        for (const float at : tapped) finger = finger || (time >= at && time < at + TapTime);
        screen->touch(finger, 233, 300, uint32_t(time * 1000.0f));
        draw(*screen, picture);
        film.add(picture);
        notes.add(film.count() - 1, time, *screen);
    }
    std::printf("%s: %d pictures of %d pixels\n", path, film.count(), ScreenSize / shrink);
}

// One use of the power that shows one effect alone: from a moment before it until a moment after it. The eye has had
// its first blink by then, and looks at you.
void effect(const char* path, const char* name, const char* which, int shrink, uint32_t seed)
{
    constexpr float Before = 0.5f, After = 1.2f;  // Seconds around it.
    const int eye = eye_named(name);
    const Effects effects;
    const int8_t number = effects.named(which);
    if (number == Effects::None || !effects[number].fits(designs()[eye])) {
        std::printf("%s cannot show \"%s\". It can show:", name, which);
        for (int i = 0; i < Effects::Count; ++i)
            if (effects[i].fits(designs()[eye])) std::printf(" %s", effects[i].name());
        std::printf("\n");
        std::exit(1);
    }
    Film film(path, shrink);
    Notes notes(path);
    const auto screen = std::make_unique<EyeScreen>(eye, seed);
    Picture picture;
    float time      = 0.0f;
    const auto next = [&](bool keep) {
        screen->touch(false, 0, 0, uint32_t(time * 1000.0f));
        draw(*screen, picture);
        if (keep) film.add(picture), notes.add(film.count() - 1, time, *screen);
        time += Refresh;
    };
    while (screen->life().pose().white < 1.0f && time < 60.0f) next(false);
    for (int i = 0; i < int(Before / Refresh); ++i) next(true);
    if (!screen->cast(number)) std::printf("the eye does not take it now\n"), std::exit(1);
    next(true);
    while (screen->life().casting() && film.count() < 2000) next(true);
    for (int i = 0; i < int(After / Refresh); ++i) next(true);
    std::printf("%s: %s, %d pictures of %d pixels, %.1f s\n", path, effects[number].name(), film.count(), ScreenSize / shrink,
                film.count() * Refresh);
}

// The poses of the lids and the looks of the ball, one picture each.
void poses(const char* path, const char* name)
{
    constexpr float Apart = effects::afterimage.tracks[0].keys[0].to.times;  // The two images of an afterimage, at most.
    Film film(path, 1);
    PosedEye eye(eye_named(name));
    Picture picture;
    constexpr float U = feel::UpperRest, L = feel::LowerRest;
    const Life::Pose all[] = {
        {.upper = U, .lower = L, .white = 1},                                             // 0 at rest
        {.look = {0.72f, -0.06f}, .upper = U, .lower = L, .follow = -0.06f, .white = 1},  // 1 into the outer corner
        {.look = {-0.70f, 0.12f}, .upper = U, .lower = L, .follow = 0.12f, .white = 1},   // 2 into the inner corner
        {.look = {0.0f, -0.24f}, .upper = U, .lower = L, .follow = -0.24f, .white = 1},   // 3 up
        {.look = {0.0f, 0.30f}, .upper = U, .lower = L, .follow = 0.30f, .white = 1},     // 4 down
        {.upper = feel::UpperWide, .lower = feel::LowerWide, .white = 1, .near = feel::StareNear, .tight = feel::StareTight},  // 5 the stare
        {.upper = U, .lower = L, .glare = 1, .white = 1},                                 // 6 the glare
        {.upper = U, .lower = L, .glare = 0.5f, .white = 1},                              // 7 half way to it
        {.upper = feel::UpperBored, .lower = feel::LowerBored, .white = 1},               // 8 bored
        {.upper = 0.55f, .lower = L, .white = 1, .press = 0.01f},                         // 9 half shut
        {.upper = 0.85f, .lower = L, .white = 1, .press = 0.02f},                         // 10 nearly shut
        {.look = {0.45f, 0.2f}, .upper = feel::UpperBored, .lower = feel::LowerBored, .follow = 0.2f, .white = 1},  // 11 away
        {.upper = feel::UpperAlert, .lower = feel::LowerAlert, .white = 1},               // 12 alert
        {.look = {0.85f, 0.0f}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .white = 1},   // 13 the fight, far right
        {.look = {-0.85f, 0.0f}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .white = 1},  // 14 far left
        {.upper = U, .lower = L, .white = 0.4f},                                          // 15 the white comes up
        {.look = {0.0f, -feel::FightUp}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .follow = -feel::FightUp, .white = 1},     // 16 the fight, up
        {.look = {0.0f, feel::FightDown}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .follow = feel::FightDown, .white = 1},   // 17 down
        {.look = {0.6f, -0.35f}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .follow = -0.35f, .white = 1},   // 18 up and out
        {.look = {-0.6f, 0.34f}, .upper = feel::UpperAlert, .lower = feel::LowerAlert, .follow = 0.34f, .white = 1},    // 19 down and in
        {.upper = feel::UpperWide, .lower = feel::LowerWide, .white = 1, .near = feel::StareNear, .tight = feel::StareTight,
         .split = Apart},                                                                  // 20 the afterimage of the power
        {.upper = feel::UpperWide, .lower = feel::LowerWide, .white = 1, .near = feel::StareNear, .tight = feel::StareTight,
         .split = 0.4f * Apart},                                                           // 21 going together again
        {.upper = feel::UpperWide, .lower = feel::LowerWide, .white = 1, .near = feel::StareNear, .tight = feel::StareTight,
         .glow = 1},                                                                       // 22 the glow of the power
        {.upper = U, .lower = L, .glare = 1, .white = 1, .glow = feel::GlareGlow},         // 23 the glare glows
        {.upper = U, .lower = L, .glare = 0.2f, .white = 1, .glow = 0.6f},                 // 24 and the eye by itself
        {.upper = U, .lower = L, .white = 1, .negative = {0.0f, 1.0f}},                    // 25 the negative of the power
        {.upper = U, .lower = L, .white = 1, .negative = {0.0f, 0.5f}},                    // 26 as it bursts out
        {.upper = U, .lower = L, .white = 1, .negative = {0.5f, 1.0f}},                    // 27 and as the picture comes back
        {.upper = U, .lower = L, .white = 1, .blood = {0.0f, 1.0f}},                       // 28 the blood of the power
        {.upper = U, .lower = L, .white = 1, .blood = {0.0f, 0.14f}},                      // 29 as it wells up
        {.upper = U, .lower = L, .white = 1, .blood = {0.0f, 0.45f}},                      // 30 as it runs
        {.upper = U, .lower = L, .white = 1, .blood = {0.55f, 1.0f}},                      // 31 as it runs off
        {.upper = feel::UpperWide, .lower = feel::LowerWide, .white = 1, .near = feel::StareNear, .tight = feel::StareTight,
         .blood = {0.0f, 1.0f}},                                                           // 32 and below the stare
    };
    for (const Life::Pose& pose : all) {
        eye.draw(pose, picture);
        film.add(picture);
    }
    std::printf("%s: %d pictures\n", path, film.count());
}

// How long the computer takes for a picture: only to compare one way of drawing with another.
void work()
{
    using Clock = std::chrono::steady_clock;
    Picture picture;
    for (const char* name : {"itachi", "sasuke_eternal", "nagato"}) {
        PosedEye eye(eye_named(name));
        const Life::Pose rest{.upper = feel::UpperRest, .lower = feel::LowerRest, .white = 1};
        const Life::Pose pattern{};
        for (const auto& [what, base] : {std::pair{"the pattern alone", pattern}, std::pair{"the whole eye", rest}}) {
            const auto start = Clock::now();
            constexpr int Times = 300;
            for (int i = 0; i < Times; ++i) {
                Life::Pose pose = base;
                if (base.white > 0.0f) pose.look = {0.6f * std::sin(i * 0.37f), 0.15f * std::cos(i * 0.21f)};
                eye.draw(pose, picture);
            }
            const float each = std::chrono::duration<float, std::milli>(Clock::now() - start).count() / Times;
            std::printf("%-14s %-18s %.3f ms a picture on this computer\n", name, what, each);
        }
    }
}

}  // namespace

int main(int argc, char** argv)
{
    const std::string what = argc > 1 ? argv[1] : "";
    const auto number      = [&](int at, float otherwise) { return argc > at ? float(std::atof(argv[at])) : otherwise; };
    if (what == "film" && argc >= 5) {
        const uint32_t seed = argc > 6 ? uint32_t(std::strtoul(argv[6], nullptr, 10)) : feel::LifeSeed;
        film(argv[2], argv[3], number(4, 20.0f), int(number(5, 2.0f)), seed, number(7, -1.0f), number(8, -1.0f), number(9, 0.6f),
             number(10, -1.0f), argc > 11 ? argv[11] : "");
    } else if (what == "effect" && argc >= 5) {
        effect(argv[2], argv[3], argv[4], int(number(5, 2.0f)), argc > 6 ? uint32_t(std::strtoul(argv[6], nullptr, 10)) : feel::LifeSeed);
    } else if (what == "poses" && argc >= 4) {
        poses(argv[2], argv[3]);
    } else if (what == "work") {
        work();
    } else {
        std::printf("gaze_preview film out.rgb eye seconds [shrink [seed [shake_from shake_to [how_hard [key_at [taps]]]]]]\n"
                    "gaze_preview effect out.rgb eye effect [shrink [seed]]\n"
                    "gaze_preview poses out.rgb eye\ngaze_preview work\n");
        return 1;
    }
}
