/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Plays a fixed script through the Talk screen at 60 frames per second and saves some of the frames.
// Usage: talk_preview <output directory> [milliseconds between saved frames]
#include <headless_backend.h>
#include <view/talk_ui.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>

using talk::Mode;

namespace {

struct Step {
    uint32_t at;
    Mode mode;
    bool listening;
    bool leaving;
};

constexpr Step Script[] = {
    {0, Mode::Starting, false, false},   {600, Mode::NotConnected, false, false}, {1600, Mode::Ready, false, false},
    {2600, Mode::Ready, true, false},    {4000, Mode::Talking, true, false},      {7000, Mode::Tail, true, false},
    {7200, Mode::Ready, true, false},    {8500, Mode::Talking, true, false},      {9500, Mode::LetGo, true, false},
    {10500, Mode::Failed, false, false}, {11500, Mode::Ready, true, false},       {12500, Mode::Ready, true, true},
};
constexpr uint32_t EndMs = 13000;

// Speech-like: syllables with short pauses.
float voice(uint32_t ms)
{
    const float t = ms / 1000.0f;
    return std::fmax(0.0f, 0.55f + 0.35f * std::sin(t * 23.0f) * std::sin(t * 5.1f) - (std::sin(t * 2.3f) > 0.8f));
}

}  // namespace

int main(int argc, char** argv)
{
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s <output directory> [milliseconds between saved frames]\n", argv[0]);
        return 1;
    }
    const std::filesystem::path output = argv[1];
    const uint32_t interval            = argc > 2 ? std::atoi(argv[2]) : 100;
    std::filesystem::create_directories(output);

    mcui::backend::HeadlessBackend display(
        {.width = talk::theme::ScreenSize, .height = talk::theme::ScreenSize, .align_x = 2, .align_y = 2});
    talk::TalkUi ui(display);
    talk::State state{.battery = 80, .brightness = 60};
    uint32_t next_save = 0;
    std::size_t step   = 0;
    for (uint32_t frame = 0;; ++frame) {
        state.now = frame * 1000 / 60;
        if (state.now >= EndMs) break;
        while (step < std::size(Script) && Script[step].at <= state.now) {
            state.mode      = Script[step].mode;
            state.listening = Script[step].listening;
            state.pressed   = state.mode == Mode::Talking || state.mode == Mode::LetGo;
            state.leaving   = Script[step].leaving;
            state.connected = state.mode != Mode::NotConnected && state.mode != Mode::Starting;
            ++step;
        }
        state.level = state.mode == Mode::Talking ? voice(state.now) : 0.0f;
        ui.update(state);
        if (state.now >= next_save) {
            char name[32];
            std::snprintf(name, sizeof(name), "%05u.png", unsigned(state.now));
            if (!display.SavePng((output / name).c_str())) return 1;
            next_save += interval;
        }
    }
    return 0;
}
