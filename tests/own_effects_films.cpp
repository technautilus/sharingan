/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The effects of a pack, as numbers: the same whether the build has them or the file brings them.
//
//     own_effects_films_kimetsu
//     own_effects_films_given_kimetsu main/apps/app_eyes/packs/kimetsu/pack.bin
//
// The first is the build of a pack. The second is a build whose pack names no effect: all that its eyes show and how
// they behave comes from the file that it is given, as on a watch with STOPWATCH_EYES_FROM_FILE. Both print a line for
// the life of each eye, with the effects that it has begun, and one for the pictures of each effect that the eye can
// show. The tests own_effects_* compare the lines: a file shows the same on every watch.
#include "eye_pictures.h"
#include <array>
#include <cinttypes>
#include <cstring>
#ifdef EYES_FILE_BY_NAME
#include "../main/apps/app_eyes/pack_file.h"
#include <fstream>
#include <iterator>
#endif

using namespace eyes;

#ifdef EYES_FILE_BY_NAME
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
// show them.
void add(Sum& sum, const Pose& pose)
{
    const std::array numbers{pose.look.x,      pose.look.y,     pose.upper,   pose.lower,        pose.glare,
                             pose.bright,      pose.follow,     pose.white,   float(pose.press), pose.near,
                             pose.tight,       pose.split,      pose.turn,    pose.glow,         pose.smile,
                             pose.slant,       pose.dim,        pose.dark,    pose.pupil,        pose.negative.from,
                             pose.negative.to, pose.blood.from, pose.blood.to};
    static_assert(sizeof(Pose) == (numbers.size() - 1 + styles::Sized) * sizeof(float) + sizeof(PressedInLife),
                  "a new number of the pose is missing in this list");
    sum.add(numbers.data(), sizeof numbers);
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
        if (picture)
            draw(*screen, *picture);
        else
            screen->update(Refresh);
    }
};

// Each effect that the eye can show, alone, from the moment in which it is asked for it. Every twelfth picture is
// drawn.
void pictures(int eye)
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
        int slow  = 0;
        bool seen = false;
        for (int i = 0; i < 240; ++i) {
            slow += screen.at30();
            seen = seen || !screen.life().effects()[which].over();
            shown.next(i % 12 == 0 ? &picture : nullptr);
            if (i % 12 == 0) all.add(picture.data(), picture.size() * sizeof picture[0]);
        }
        need(seen, "the wish is seen in the pictures");
        std::printf("%s, %s: pictures %016" PRIx64 ", %d at 30\n", designs()[eye].name, named(effects, which).c_str(),
                    all.value, slow);
    }
}

}  // namespace

int main([[maybe_unused]] int count, [[maybe_unused]] char** arguments)
{
#ifdef EYES_FILE_BY_NAME
    static_assert(Effects::Built == 0, "this build has no effect of its own");
    need(count == 2, "it is given the file of a pack");
    std::ifstream file(arguments[1], std::ios::binary);
    const std::vector<char> bytes{std::istreambuf_iterator<char>(file), {}};
    need(!bytes.empty(), std::string("there is a file ") + arguments[1]);
    bytes_of_file.resize((bytes.size() + 3) / 4);
    std::memcpy(bytes_of_file.data(), bytes.data(), bytes.size());
#endif
    for (int eye = 0; eye < int(designs().size()); ++eye) life(eye), pictures(eye);
    return 0;
}
