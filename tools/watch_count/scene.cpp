/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What runs on the machine of machine.cpp: one eye uses one power, picture by picture as app_eyes.cpp makes them, but
// one half after the other. It is linked with the objects of a firmware. The functions that nobody writes here,
// sim_..., are done by the machine.
#include "../../main/apps/app_eyes/engine/model/night.h"
#include "../../main/apps/app_eyes/engine/view/eye_screen.h"
#include "../../main/apps/app_eyes/pack_file.h"
#include <cstdlib>

using namespace eyes;

extern "C" {
int sim_given(int place);  // The numbers of the command line.
void sim_drawn(const uint16_t* pixels, int count);
void sim_picture(const uint32_t* parts, int count, int drawn);
void* sim_room(size_t bytes, int slow);
int64_t esp_timer_get_time();

void* heap_caps_malloc(size_t bytes, uint32_t)
{
    return sim_room(bytes, 0);
}
void* heap_caps_malloc_prefer(size_t bytes, size_t, ...)
{
    return sim_room(bytes, 1);
}
void heap_caps_free(void*)
{
}
void* malloc(size_t bytes)
{
    return sim_room(bytes, 1);
}
void free(void*)
{
}
// Only what is wrong with a file is written with it, and nobody reads that here.
int snprintf(char*, size_t, const char*, ...)
{
    return 0;
}
}

// The library has a check in it that no sound file comes to.
void std::__throw_out_of_range_fmt(const char*, ...)
{
    __builtin_trap();
}

// The eyes and all that they wear and do are those of the file that is in the firmware, as watch_pack.cpp has them: its
// table lies in the slow memory.
namespace {
pack::Table table;
struct Lists {
    std::array<Shares, pack::MostCharacters> shares, moves;
    std::array<Places, pack::MostCharacters> ways;
};
Lists* lists = nullptr;

bool open_pack()
{
    char why[4];
    const auto room = [](std::size_t size) { return static_cast<std::byte*>(malloc(size)); };
    if (!pack::take(pack_bytes(), room, table, why, sizeof why)) return false;
    lists = new (malloc(sizeof(Lists))) Lists;
    for (std::size_t i = 0; i < table.characters().size(); ++i) {
        lists->shares[i] = play::shares_given(table.characters()[i].effects);
        lists->moves[i]  = play::shares_given(table.characters()[i].gestures);
        lists->ways[i]   = places_given(table.characters()[i].changes);
    }
    return true;
}
std::size_t place_in_table(const EyeDesign& eye)
{
    return std::size_t(table.character(eye) - table.characters().data());
}
}  // namespace

std::span<const EyeDesign> eyes::designs()
{
    return table.eyes();
}
const Style& styles::given(const EyeDesign& eye)
{
    return *table.look(eye);
}
const Style& styles::given_pack()
{
    return table.looks()[0];
}
const Habits& characters::given(const EyeDesign& eye)
{
    return table.character(eye)->habits;
}
const Shares& characters::given_shares(const EyeDesign& eye)
{
    return lists->shares[place_in_table(eye)];
}
const Shares& characters::given_moves(const EyeDesign& eye)
{
    return lists->moves[place_in_table(eye)];
}
const Places& characters::given_ways(const EyeDesign& eye)
{
    return lists->ways[place_in_table(eye)];
}

int main()
{
    const int eye = sim_given(0), pictures = sim_given(1), from = sim_given(2);
    if (!open_pack()) return 1;
    // POWER is the name of an effect, or empty for a fight: count.py.
    const int power = play::own_effects().place(POWER);
    if (POWER[0] != 0 && power < 0) return 2;
    EyeScreen& screen      = *new EyeScreen(eye);
    uint16_t* const pixels = static_cast<uint16_t*>(sim_room(ScreenSize * EyeRaster::StripRows * 2, 0));
    Night<EyeRaster::Strips> night;
    uint32_t now = 0;
    for (int picture = 0; picture < pictures; ++picture) {
        now += 17;
        if (picture == 90) {
            if (power >= 0)
                screen.cast(int8_t(Effects::Built + power));
            else
                screen.shake(0.8f);
        }
        screen.touch(false, 0, 0, now);
        screen.move(0.016822f);
        for (int job = 0; job < EyeScreen::TintJobs; ++job) screen.tint(job);
        screen.pose();
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.outline(half);
        screen.finish();
        const bool draws = picture >= from;
        night.begin();
        for (int strip = 0; strip < EyeRaster::Strips && draws; ++strip) {
            if (night.needed(strip, screen.ground(strip)) == Sending::None) continue;
            for (int half = 0; half < EyeScreen::Halves; ++half) screen.draw(strip, half, pixels);
            const int rows = std::min(EyeRaster::StripRows, ScreenSize - strip * EyeRaster::StripRows);
            sim_drawn(pixels, rows * (ScreenSize - 2 * EyeScreen::border(strip)));
        }
        const PartTimes times  = screen.takeTimes();
        const uint32_t parts[] = {times.figure,
                                  times.pose,
                                  times.iris,
                                  times.outlines,
                                  times.sort,
                                  times.fill,
                                  times.edges,
                                  times.lay,
                                  times.lids,
                                  times.halo,
                                  times.table + times.blur + times.lookup + times.dim};
        sim_picture(parts, int(sizeof(parts) / sizeof(parts[0])), draws);
    }
    return 0;
}
