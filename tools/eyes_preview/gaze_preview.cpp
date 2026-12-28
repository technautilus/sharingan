/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Pictures of the eye that is alive, drawn by the watch's own code: scenes as films, picture by picture as the panel
// shows them, and single poses. The files are raw: red, green and blue of each pixel, one picture after the other.
// ImageMagick reads one of them with `magick -size 233x233 -depth 8 rgb:- picture.png`.
//
//   build/eyes_preview/gaze_preview film   out.rgb itachi 20 [shrink [seed [shake_from shake_to [how_hard [key_at
//   [taps]]]]]] build/eyes_preview/gaze_preview effect out.rgb itachi afterimage [shrink [seed]]
//   build/eyes_preview/gaze_preview film   out.rgb itachi 12 2 1 5 8 1.5g    shaken from 5 to 8 seconds by a hand
//   of 1.5 g build/eyes_preview/gaze_preview film   out.rgb itachi 12 2 1 0 0 0 -1 3,8@400:90    tapped twice, the
//   second time there build/eyes_preview/gaze_preview change out.rgb itachi sasuke@0.4 nagato@0.9
//   build/eyes_preview/gaze_preview finger out.rgb itachi [shrink [degrees]]
//   build/eyes_preview/gaze_preview slide out.rgb itachi [shrink]
//   build/eyes_preview/gaze_preview poses  out.rgb itachi
//   build/eyes_preview/gaze_preview count  itachi [minutes [seed]]
//   build/eyes_preview/gaze_preview work
//   build/eyes_preview/gaze_preview sums   [itachi]    a sum of every picture of some scenes: two builds show the same
//
// gaze_preview_file has no eyes of its own. It is given the file of a pack before all else, and shows what is in it.
// Its eyes are named by their place in the file, or by the name that the file gives them:
//
//   build/eyes_preview/gaze_preview_file main/apps/app_eyes/packs/kimetsu/pack.bin film out.rgb 1 20
//
// An eye is named by its file in tools/eyes/patterns/, as here, or by the name that the file gives it. Next to each
// film lies out.rgb.txt with a line for each of its pictures, and tools/eyes_preview/sheet.py puts pictures of films on
// one.
#include "../../main/apps/app_eyes/engine/model/shaking.h"
#include "../../tests/eye_pictures.h"
#include "../../tests/eye_poses.h"
#include <chrono>
#include <cinttypes>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <numbers>
#include <string>
#ifdef EYES_FILE_BY_NAME
#include "../../main/apps/app_eyes/pack_file.h"
#include <cstring>
#include <fstream>
#include <iterator>
#endif

using namespace eyes;

#ifdef EYES_FILE_BY_NAME
namespace {
std::vector<uint32_t> bytes_of_file;  // At a multiple of 4, as a file has to lie.
std::size_t size_of_file = 0;
}  // namespace
std::span<const uint8_t> eyes::pack_bytes()
{
    return {reinterpret_cast<const uint8_t*>(bytes_of_file.data()), size_of_file};
}
#endif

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
    void add(int picture, const char* name)
    {
        std::fprintf(_lines, "%d %s\n", picture, name);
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

// A hand that shakes the watch: strokes to and fro, four of each in a second, some stronger and some weaker. The mean of
// them is so many g. The watch reads its strength from that as it does on a wrist.
class Hand {
public:
    explicit Hand(float mean) : _mean(mean), _size(mean)
    {
    }
    float strength(bool shakes, bool in_use)
    {
        const float before = _phase;
        _phase += 4.0f * Refresh;
        if (int(2.0f * before) != int(2.0f * _phase)) _size = _mean * _dice.between(0.6f, 1.4f);
        const float push = shakes ? _size * std::sin(2.0f * std::numbers::pi_v<float> * _phase) : 0.0f;
        _shaking.update(Refresh, {{push, 0.0f, 1.0f}, {}}, in_use);
        return _shaking.strength();
    }

private:
    float _mean, _size, _phase = 0.0f;
    Dice _dice{2463534242u};  // Always the same hand.
    Shaking _shaking;
};

// One eye on the screen for some seconds, as the watch shows it. The watch may be shaken for a while, a key may be
// pressed, and a finger may tap: at the seconds in a list like 2,6.5, or 2,6.5@400:90 for a place of the screen. How
// hard it is shaken is a strength from 0 to 1, the same in every picture, or a hand of so many g: 1.5g.
void film(const char* path, const char* name, float seconds, int shrink, uint32_t seed, float shake_from, float shake_to,
          const char* how_hard, float key_at, const char* taps)
{
    constexpr float TapTime = 0.07f;  // Seconds that the finger is on the glass.
    struct Tap {
        float at;
        int x = 233, y = 300;
    };
    std::vector<Tap> tapped;
    for (const char* at = taps; at && *at;) {
        char* end = nullptr;
        tapped.push_back({std::strtof(at, &end)});
        if (*end == '@') tapped.back().x = int(std::strtol(end + 1, &end, 10));
        if (*end == ':') tapped.back().y = int(std::strtol(end + 1, &end, 10));
        at = *end == ',' ? end + 1 : end;
        if (end == at && *end != '\0') break;
    }
    Film film(path, shrink);
    Notes notes(path);
    const auto screen = std::make_unique<EyeScreen>(eye_named(name), seed);
    Picture picture;
    bool pressed = false;
    char* unit       = nullptr;
    const float hard = std::strtof(how_hard, &unit);
    const bool by_hand = *unit == 'g';
    Hand hand(hard);
    for (float time = 0.0f; time < seconds; time += Refresh) {
        const bool shakes = time >= shake_from && time < shake_to;
        if (by_hand)
            screen->shake(hand.strength(shakes, !screen->still()));
        else
            screen->shake(shakes ? hard : 0.0f);
        if (key_at >= 0.0f && time >= key_at && !pressed) screen->step(1), pressed = true;
        bool finger = false;
        int x = 233, y = 300;
        for (const Tap& tap : tapped)
            if (time >= tap.at && time < tap.at + TapTime) finger = true, x = tap.x, y = tap.y;
        screen->touch(finger, x, y, uint32_t(time * 1000.0f));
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
    if (number == Effects::None || !effects.fits(number, designs()[eye])) {
        std::printf("%s cannot show \"%s\". It can show:", name, which);
        for (int i = 0; i < Effects::Count; ++i)
            if (effects.fits(i, designs()[eye])) std::printf(" %s", effects[i].name());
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

// From one eye to others, whichever they are: each is asked for at the second behind its name, also while the change
// before it still runs. Without a second it is a moment after the start, and after the change before it.
void change(const char* path, const char* from, const std::vector<std::string>& others)
{
    constexpr float First = 0.3f, Each = 1.5f;  // Seconds.
    struct Ask {
        int eye;
        float at;
    };
    std::vector<Ask> asks;
    for (const std::string& other : others) {
        const size_t mark = other.rfind('@');
        const float at    = mark != std::string::npos ? std::strtof(other.c_str() + mark + 1, nullptr)
                            : asks.empty()            ? First
                                                      : asks.back().at + Each;
        need(asks.empty() || at >= asks.back().at, "the eyes come in the order of their seconds");
        asks.push_back({eye_named(other.substr(0, mark)), at});
    }
    const auto screen = std::make_unique<EyeScreen>(eye_named(from));
    Picture picture;
    for (int i = 0; i < 100; ++i) draw(*screen, picture);  // It opens.
    Film film(path, 2);
    Notes notes(path);
    size_t next = 0;
    for (float time = 0.0f; time < asks.back().at + Each; time += Refresh) {
        for (; next < asks.size() && time >= asks[next].at; ++next) screen->step(asks[next].eye - screen->current());
        draw(*screen, picture);
        film.add(picture), notes.add(film.count() - 1, time, *screen);
    }
    std::printf("%s: %d pictures of %d pixels, %.1f s\n", path, film.count(), ScreenSize / 2, film.count() * Refresh);
}

// An eye that has its lids, and a finger that comes down at its left, stays for a moment, slides below the middle to
// the right, stays there and goes. It turns the eye, or the eye looks at it, or is pushed along, as its character says.
void slide(const char* path, const char* name, int shrink)
{
    Film film(path, shrink);
    Notes notes(path);
    const auto screen = std::make_unique<EyeScreen>(eye_named(name));
    Picture picture;
    float time      = 0.0f;
    const auto next = [&](bool down, float way, bool keep) {
        const float gone = way * way * (3.0f - 2.0f * way);
        screen->touch(down, int(75.0f + 310.0f * gone), int(320.0f - 50.0f * gone), uint32_t(time * 1000.0f));
        draw(*screen, picture);
        if (keep) film.add(picture), notes.add(film.count() - 1, time, *screen);
        time += Refresh;
    };
    while (screen->life().pose().white < 1.0f && time < 60.0f) next(false, 0.0f, false);
    for (int i = 0; i < 60; ++i) next(false, 0.0f, i >= 30);
    for (int i = 0; i < 40; ++i) next(true, 0.0f, true);
    for (int i = 0; i < 90; ++i) next(true, i / 90.0f, true);
    for (int i = 0; i < 40; ++i) next(true, 1.0f, true);
    for (int i = 0; i < 150; ++i) next(false, 1.0f, true);
    std::printf("%s: %d pictures of %d pixels, %.1f s\n", path, film.count(), ScreenSize / shrink,
                film.count() * Refresh);
}

// An eye that has its lids, turned by a finger around the middle, faster and faster, and let go. Or slowly by so many
// degrees, held for a moment, and let go. That film, and any of an eye that stands upright, lasts until its lids are back.
void finger(const char* path, const char* name, int shrink, float degrees)
{
    constexpr float Middle = ScreenSize / 2, Out = 160.0f;  // Pixels: where the finger goes.
    constexpr float Faster = 0.008f, Fastest = 0.24f;       // Of a turn in radians, from picture to picture.
    Film film(path, shrink);
    Notes notes(path);
    const auto screen = std::make_unique<EyeScreen>(eye_named(name));
    Picture picture;
    float time = 0.0f, angle = 0.0f, pace = 0.0f;
    const auto next = [&](bool down, bool keep) {
        screen->touch(down, int(Middle + Out * std::cos(angle)), int(Middle + Out * std::sin(angle)),
                      uint32_t(time * 1000.0f));
        draw(*screen, picture);
        if (keep) film.add(picture), notes.add(film.count() - 1, time, *screen);
        time += Refresh;
    };
    while (screen->life().pose().white < 1.0f && time < 60.0f) next(false, false);
    for (int i = 0; i < 60; ++i) next(false, i >= 48);
    constexpr int Slow = 60;  // Pictures.
    for (int i = 0; i < Slow && degrees != 0.0f; ++i) angle += degrees * feel::Degree / Slow, next(true, true);
    for (int i = 0; i < 18 && degrees != 0.0f; ++i) next(true, true);
    for (int i = 0; i < 45 && degrees == 0.0f; ++i) {
        pace = std::min(pace + Faster, Fastest), angle += pace;
        next(true, true);
    }
    for (int i = 0; i < 150; ++i) next(false, true);
    const bool on = degrees != 0.0f || designs()[screen->current()].upright > 0;
    while (on && screen->life().pose().white < 1.0f && film.count() < 2000) next(false, true);
    std::printf("%s: %d pictures of %d pixels, %.1f s\n", path, film.count(), ScreenSize / shrink,
                film.count() * Refresh);
}

// What an eye that nobody touches does in a minute, as a mean of many: the numbers of characters/README.md. Nothing is
// drawn, and an hour takes less than a second.
void count(const char* name, float minutes, uint32_t seed)
{
    need(feel::Alive, "the eye of this build has no life");
    // Something begins when its measure comes above one bound, and is over when it falls below another.
    struct Counter {
        float from, until;
        bool on   = false;
        int times = 0;
        bool operator()(float value)
        {
            const bool before = on;
            on                = on ? value > until : value >= from;
            times += on && !before;
            return on;
        }
    };
    Life life(seed);
    life.be(designs()[eye_named(name)]);
    Counter aside{0.2f, 0.2f}, stares{0.5f, 0.2f}, glows{0.05f, 0.02f}, powers{0.5f, 0.5f};
    int shut = 0, half = 0, dark = 0, low = 0;  // Times, and pictures.
    float most         = 0.0f;                  // How far the upper lid came down since it was last open.
    const int pictures = int(minutes * 60.0f / Refresh);
    for (int i = 0; i < pictures; ++i) {
        life.update(Refresh, true);
        const Life::Pose pose = life.pose();
        aside(std::fabs(pose.look.x));
        const bool power = powers(life.casting());
        stares(power ? 0.0f : pose.tight / std::max(feel::StareTight, 0.001f));
        glows(power ? 0.0f : pose.glow);
        dark += pose.upper >= 0.999f, low += pose.upper >= 0.5f;
        if (pose.upper >= 0.5f) {
            most = std::max(most, pose.upper);
        } else if (most > 0.0f) {
            (most >= 0.999f ? shut : half) += 1;
            most = 0.0f;
        }
    }
    const auto line = [&](const char* what, float times) { std::printf("%6.1f  %s\n", times / minutes, what); };
    std::printf("%s, left alone for %.0f minutes. Times in a minute:\n", name, minutes);
    line("it shuts", shut);
    line("its upper lid sinks half way or further, and does not shut", half);
    line("it looks aside", aside.times);
    line("it stares", stares.times);
    line("it glows by itself", glows.times);
    line("it uses its power by itself", powers.times);
    std::printf("Of the time it is shut %.1f %%, and at least half shut %.1f %%.\n", 100.0f * dark / pictures,
                100.0f * low / pictures);
}

// The poses of the lids and the looks of the ball, one picture each.
void poses(const char* path, const char* name)
{
    Film film(path, 1);
    Notes notes(path);
    PosedEye eye(eye_named(name));
    Picture picture;
    for (const auto& [what, pose] : poses_of(designs()[eye_named(name)])) {
        // No picture of the sheet follows the one before it, but the skin changes its tone from one to the next, and
        // never twice running. So there is a night between them: it holds its tone, goes, and is ready to come again.
        for (int i = 0; i < 3; ++i) eye.pose({});
        eye.draw(pose, picture);
        film.add(picture), notes.add(film.count() - 1, what);
        std::printf("%d %s\n", film.count() - 1, what);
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
        const Style& style = styles::of(designs()[eye_named(name)]);
        const Life::Pose rest{.upper = style.upper_rest, .lower = style.lower_rest, .white = 1};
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

// A line for each scene of an eye, or of every eye: how many pictures it has, and a sum of all their pixels. Two
// programs that print the same lines show the same: the build of a pack, and gaze_preview_file with its file.
void sums(const std::string& name)
{
    constexpr int Long = 600, From = 200;  // Pictures: of a scene, and before something happens in it.
    enum Scene { Rest, Tap, Finger, Weak, Hard, Right, Left, Scenes };
    const char* const names[Scenes] = {"rest",         "tap",        "finger",   "weak shaking",
                                       "hard shaking", "keys right", "keys left"};
    const int only                  = name.empty() ? -1 : eye_named(name);
    Picture picture;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        if (only >= 0 && eye != only) continue;
        for (int scene = 0; scene < Scenes; ++scene) {
            const auto screen = std::make_unique<EyeScreen>(eye);
            uint64_t sum      = 14695981039346656037ull;
            for (int i = 0; i < Long; ++i) {
                const int since = i - From;
                const bool taps = scene == Tap && since >= 0 && since % 300 < 4;
                const bool rubs = scene == Finger && since >= 0 && since < 120;
                const int x = rubs ? 80 + since * 5 / 2 : 330, y = rubs ? 233 + since / 2 : 200;
                const bool shaken = (scene == Weak || scene == Hard) && since >= 0 && since < 200;
                screen->shake(!shaken ? 0.0f : scene == Weak ? 0.2f : 1.0f);
                if ((scene == Right || scene == Left) && i % 200 == 199) screen->step(scene == Right ? 1 : -1);
                screen->touch(taps || rubs, x, y, uint32_t(1000 + i * 17));
                draw(*screen, picture);
                for (const uint16_t pixel : picture) sum = (sum ^ pixel) * 1099511628211ull;
            }
            std::printf("%d %s, %s: %d pictures, %016" PRIx64 "\n", eye + 1, designs()[eye].name, names[scene], Long,
                        sum);
        }
    }
}

#ifdef EYES_FILE_BY_NAME
// The first word is the name of the file. All behind it is as in every other build.
void read_file(const char* path)
{
    std::ifstream file(path, std::ios::binary);
    const std::vector<char> bytes{std::istreambuf_iterator<char>(file), {}};
    if (bytes.empty()) std::printf("cannot read %s\n", path), std::exit(1);
    bytes_of_file.resize((bytes.size() + 3) / 4);
    std::memcpy(bytes_of_file.data(), bytes.data(), bytes.size());
    size_of_file = bytes.size();
}
#endif

}  // namespace

int main(int argc, char** argv)
{
#ifdef EYES_FILE_BY_NAME
    if (argc < 3) return std::printf("gaze_preview_file pack.bin, and then what every gaze_preview is asked\n"), 1;
    read_file(argv[1]);
    --argc, ++argv;
#endif
    const std::string what = argc > 1 ? argv[1] : "";
    const auto number      = [&](int at, float otherwise) { return argc > at ? float(std::atof(argv[at])) : otherwise; };
    if (what == "film" && argc >= 5) {
        const uint32_t seed = argc > 6 ? uint32_t(std::strtoul(argv[6], nullptr, 10)) : feel::LifeSeed;
        film(argv[2], argv[3], number(4, 20.0f), int(number(5, 2.0f)), seed, number(7, -1.0f), number(8, -1.0f), argc > 9 ? argv[9] : "0.6",
             number(10, -1.0f), argc > 11 ? argv[11] : "");
    } else if (what == "effect" && argc >= 5) {
        effect(argv[2], argv[3], argv[4], int(number(5, 2.0f)), argc > 6 ? uint32_t(std::strtoul(argv[6], nullptr, 10)) : feel::LifeSeed);
    } else if (what == "change" && argc >= 5) {
        change(argv[2], argv[3], {argv + 4, argv + argc});
    } else if (what == "slide" && argc >= 4) {
        slide(argv[2], argv[3], int(number(4, 2.0f)));
    } else if (what == "finger" && argc >= 4) {
        finger(argv[2], argv[3], int(number(4, 2.0f)), number(5, 0.0f));
    } else if (what == "count" && argc >= 3) {
        count(argv[2], number(3, 80.0f), argc > 4 ? uint32_t(std::strtoul(argv[4], nullptr, 10)) : feel::LifeSeed);
    } else if (what == "poses" && argc >= 4) {
        poses(argv[2], argv[3]);
    } else if (what == "work") {
        work();
    } else if (what == "sums") {
        sums(argc > 2 ? argv[2] : "");
    } else {
        std::printf(
            "gaze_preview film out.rgb eye seconds [shrink [seed [shake_from shake_to [how_hard [key_at [taps]]]]]]\n"
            "gaze_preview effect out.rgb eye effect [shrink [seed]]\n"
            "gaze_preview change out.rgb eye other_eye[@second] ...\n"
            "gaze_preview finger out.rgb eye [shrink]\n"
            "gaze_preview slide out.rgb eye [shrink]\n"
            "gaze_preview poses out.rgb eye\n"
            "gaze_preview count eye [minutes [seed]]\ngaze_preview work\ngaze_preview sums [eye]\n");
        return 1;
    }
}
