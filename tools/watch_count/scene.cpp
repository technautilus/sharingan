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
}

// A firmware with STOPWATCH_EYES_FROM_FILE asks for what the eyes wear while it runs. Here it gets what its pack says,
// from the slow memory, where the compiler does not know it: so it does the work that it does with the numbers of a
// file.
template <typename One, std::size_t count>
const One& from_memory(const std::array<One, count>& all, const One& one)
{
    static One* place = nullptr;
    if (!place) {
        place = static_cast<One*>(malloc(sizeof all));
        for (std::size_t i = 0; i < count; ++i) place[i] = all[i];
    }
    return place[&one - all.data()];
}
#ifdef EYES_STYLES_LIVE
const Style& styles::given(const EyeDesign& eye)
{
    return from_memory(All, built(eye));
}
const Style& styles::given_pack()
{
    return from_memory(All, All[0]);
}
#endif
#ifdef EYES_CHARACTERS_LIVE
const Habits& characters::given(const EyeDesign& eye)
{
    return from_memory(All, built(eye));
}
const Shares& characters::given_shares(const EyeDesign& eye)
{
    return built_shares(eye);
}
const Shares& characters::given_moves(const EyeDesign& eye)
{
    return built_moves(eye);
}
const Places& characters::given_ways(const EyeDesign& eye)
{
    return built_ways(eye);
}
#endif

int main()
{
    const int eye = sim_given(0), power = sim_given(1), pictures = sim_given(2), from = sim_given(3);
    EyeScreen& screen      = *new EyeScreen(eye);
    uint16_t* const pixels = static_cast<uint16_t*>(sim_room(ScreenSize * EyeRaster::StripRows * 2, 0));
    Night<EyeRaster::Strips> night;
    uint32_t now = 0;
    for (int picture = 0; picture < pictures; ++picture) {
        now += 17;
        if (picture == 90) {
            if (power >= 0)
                screen.cast(int8_t(power));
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
