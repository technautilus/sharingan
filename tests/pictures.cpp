/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What a pack shows, as sums: the life of each eye, each effect that it can show, a finger and a hand that shakes, and
// the changes between its eyes.
//
//     pictures_of_a_file main/apps/app_eyes/packs/kimetsu/pack.bin
//     pictures_compiled_kimetsu
//
// The first plays any file, as the watch does: its engine has nothing of what an eye shows. The second is a build into
// which a pack is compiled. Both print the same lines. They are kept in tests/pictures/, one file for each pack, and
// tests/pictures.py compares them and writes them. One bit in one pixel makes another sum.
#include "eye_pictures.h"
#include <array>
#include <cinttypes>
#include <cstring>
#ifdef EYES_OF_A_FILE
#include "../main/apps/app_eyes/pack_file.h"
#include <fstream>
#include <iterator>
#endif

using namespace eyes;

#ifdef EYES_OF_A_FILE
namespace {
std::vector<uint32_t> bytes_of_file;  // At a multiple of 4, as a file has to lie.
}
std::span<const uint8_t> eyes::pack_bytes()
{
    return {reinterpret_cast<const uint8_t*>(bytes_of_file.data()), bytes_of_file.size() * 4};
}
#endif

namespace {

struct Sum {
    uint64_t value = 14695981039346656037ull;
    void add(const void* bytes, std::size_t count)
    {
        const auto* from = static_cast<const unsigned char*>(bytes);
        for (std::size_t i = 0; i < count; ++i) value = (value ^ from[i]) * 1099511628211ull;
    }
};
// Every number of a pose, but for how tall and how large the eye is: only some builds have those two, and the pictures
// show them. The inks count where one is lit: so an eye that has none keeps the sum that it had before there were any.
void add(Sum& sum, const Pose& pose)
{
    const std::array numbers{pose.look.x,      pose.look.y,     pose.upper,   pose.lower,        pose.glare,
                             pose.bright,      pose.follow,     pose.white,   float(pose.press), pose.near,
                             pose.tight,       pose.split,      pose.turn,    pose.glow,         pose.smile,
                             pose.slant,       pose.dim,        pose.dark,    pose.pupil,        pose.negative.from,
                             pose.negative.to, pose.blood.from, pose.blood.to};
    const std::array inks{pose.ink1, pose.ink2, pose.ink3, pose.ink4};
    static_assert(
        sizeof(Pose) == (numbers.size() + inks.size() - 1 + styles::Sized) * sizeof(float) + sizeof(PressedInLife),
        "a new number of the pose is missing in these lists");
    sum.add(numbers.data(), sizeof numbers);
    if (inks != std::array{0.0f, 0.0f, 0.0f, 0.0f}) sum.add(inks.data(), sizeof inks);
}

void add(Sum& sum, const Picture& picture)
{
    sum.add(picture.data(), picture.size() * sizeof picture[0]);
}

// An effect has here the name that the lists of the characters have for it.
std::string named(const Effects& effects, int which)
{
    return which < Effects::Built ? std::string(name_in(EYES_TEXT(EYES_EFFECTS), which)) : effects[which].name();
}

// Twenty minutes: it rests and makes its gestures, is asked for its power, and is shaken now and then, also in the
// middle of an effect.
void life(int eye)
{
    constexpr int Pictures = 71000;
    Life life(uint32_t(eye) * 7919u + 3u);
    life.be(designs()[eye]);
    Sum lived;
    std::array<bool, Effects::Count> seen{};
    int casts = 0, heavy = 0;
    for (int i = 0; i < Pictures; ++i) {
        if (i % 700 == 350) casts += life.cast();
        const int at = i % 5000;
        life.update(Refresh, true, at >= 4260 && at < 4350 ? 1.0f : 0.0f);
        add(lived, life.pose());
        heavy += life.heavy();
        for (int which = 0; which < Effects::Count; ++which) seen[which] = seen[which] || !life.effects()[which].over();
    }
    std::string names;
    for (int which = 0; which < Effects::Count; ++which)
        if (seen[which]) names += " " + named(life.effects(), which);
    std::printf("%s: life %016" PRIx64 ", %d uses of the power, %d heavy:%s\n", designs()[eye].name, lived.value, casts,
                heavy, names.c_str());
}

// An eye as the watch plays it: before every picture it hears that no finger is on the glass. Else it never rests.
struct Shown {
    std::unique_ptr<EyeScreen> screen;
    uint32_t now = 1000;

    void next(Picture* picture = nullptr)
    {
        screen->touch(false, 0, 0, now), now += 17;
        look(picture);
    }
    // All pictures are prepared, as the next one builds on that, and few of them are drawn.
    void look(Picture* picture)
    {
        if (picture) return draw(*screen, *picture);
        screen->update(Refresh);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen->prepare(half);
        screen->finish();
    }
};

// Each effect that the eye can show, alone, from the moment in which it is asked for it. Every twelfth picture is
// drawn.
void powers(int eye)
{
    const Effects effects;
    Picture picture;
    for (int8_t which = 0; which < Effects::Count; ++which) {
        if (!effects.fits(which, designs()[eye])) continue;
        Shown shown{std::make_unique<EyeScreen>(eye)};
        EyeScreen& screen = *shown.screen;
        for (int i = 0; i < 200; ++i) shown.next();  // It opens.
        need(screen.idle() && screen.cast(which), "an eye that rests takes a wish");
        Sum all;
        bool seen = false;
        for (int i = 0; i < 240; ++i) {
            seen = seen || !screen.life().effects()[which].over();
            shown.next(i % 12 == 0 ? &picture : nullptr);
            if (i % 12 == 0) add(all, picture);
        }
        need(seen, "the wish is seen in the pictures");
        std::printf("%s, %s: pictures %016" PRIx64 "\n", designs()[eye].name, named(effects, which).c_str(), all.value);
    }
}

// A finger that goes round and lets go, two taps, and a hand that shakes the watch, weakly and hard.
void touched(int eye)
{
    Shown shown{std::make_unique<EyeScreen>(eye)};
    Picture picture;
    Sum all;
    for (int i = 0; i < 200; ++i) shown.next();
    for (int i = 0; i < 560; ++i) {
        const bool drag = i < 90, tap = i == 200 || i == 201 || i == 230 || i == 231;
        const int x = drag ? 233 + i : 300, y = drag ? 380 - 3 * i : 200;
        shown.screen->shake(i >= 300 && i < 340 ? 0.3f : i >= 400 && i < 480 ? 1.0f : 0.0f);
        shown.screen->touch(drag || tap, x, y, shown.now), shown.now += 17;
        shown.look(i % 8 == 0 ? &picture : nullptr);
        if (i % 8 == 0) add(all, picture);
    }
    std::printf("%s, touched and shaken: pictures %016" PRIx64 "\n", designs()[eye].name, all.value);
}

// Which change every two eyes have.
void chosen(int eye)
{
    std::printf("%s, into the others:", designs()[eye].name);
    for (const EyeDesign& other : designs()) {
        if (&other == &designs()[eye]) continue;
        const changes::Pick pick    = changes::between(designs()[eye], other);
        const std::string_view name = changes::name_of(pick.change);
        std::printf(" %.*s%s/%d/%g", int(name.size()), name.data(), pick.backward ? "<" : "", int(pick.needs),
                    double(pick.change.turn));
    }
    std::puts("");
}

// The key to the next eye, the key back, and one key in the middle of another.
void keys(int eye)
{
    Shown shown{std::make_unique<EyeScreen>(eye)};
    EyeScreen& screen = *shown.screen;
    Picture picture;
    Sum all;
    const auto run = [&](int many) {
        for (int i = 0; i < many; ++i) {
            shown.next(i % 4 == 0 ? &picture : nullptr);
            if (i % 4 == 0) add(all, picture);
        }
    };
    for (int i = 0; i < 200; ++i) shown.next();
    screen.step(1), run(130);
    screen.step(-1), run(130);
    screen.step(1), run(9);
    screen.step(1), run(5);
    screen.step(-1), run(130);
    need(screen.figure().resting(), "every change is over after two seconds");
    std::printf("%s, keys: pictures %016" PRIx64 "\n", designs()[eye].name, all.value);
}

}  // namespace

int main([[maybe_unused]] int count, [[maybe_unused]] char** arguments)
{
#ifdef EYES_OF_A_FILE
    static_assert(Effects::Built == 0, "this build has no effect of its own");
    need(count == 2, "it is given the file of a pack");
    std::ifstream file(arguments[1], std::ios::binary);
    const std::vector<char> bytes{std::istreambuf_iterator<char>(file), {}};
    need(!bytes.empty(), std::string("there is a file ") + arguments[1]);
    bytes_of_file.resize((bytes.size() + 3) / 4);
    std::memcpy(bytes_of_file.data(), bytes.data(), bytes.size());
#endif
    for (int eye = 0; eye < int(designs().size()); ++eye) life(eye), powers(eye), touched(eye), chosen(eye), keys(eye);
    return 0;
}
