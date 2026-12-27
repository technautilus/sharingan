/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The brightness of the panel while nobody touches the watch, and when somebody does again. Runs on the computer:
//   cmake -S tests -B build/tests -G Ninja && cmake --build build/tests && ctest --test-dir build/tests -R panel
#include <apps/common/panel_brightness.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

using app::PanelBrightness;

namespace {

constexpr uint32_t FrameMs = 16;
constexpr uint32_t Minute  = 60 * 1000;
constexpr uint32_t Hour    = 60 * Minute;

#define CHECK(condition)                                               \
    do {                                                               \
        if (!(condition)) {                                            \
            std::printf("FAILED line %d: %s\n", __LINE__, #condition); \
            std::exit(1);                                              \
        }                                                              \
    } while (0)

// An app that does nothing but wait.
struct Screen {
    PanelBrightness::State state;
    PanelBrightness panel;
    int commands = 0;  // Changes of brightness.

    Screen(bool connected, int brightness)
    {
        state.connected  = connected;
        state.brightness = brightness;
        panel.update(state, 0);
        CHECK(panel.value() == brightness);  // As the launcher left it.
    }
    void frame()
    {
        const int last = panel.value();
        state.idleMs += FrameMs;
        panel.update(state, FrameMs);
        CHECK(panel.value() >= 0 && panel.value() <= state.brightness);
        if (panel.value() != last) ++commands;
    }
    void run(uint32_t ms)
    {
        for (uint32_t at = 0; at < ms; at += FrameMs) frame();
    }
    void idle(uint32_t ms)
    {
        while (state.idleMs + FrameMs < ms) frame();
    }
};

void checkFadeDown(Screen& screen, int from, int to)
{
    std::vector<int> frames(101);  // For how many frames each percent was shown.
    CHECK(screen.panel.value() == from);
    screen.commands = 0;
    int last        = from;
    for (uint32_t at = 0; at < PanelBrightness::FadeMs + 3 * FrameMs; at += FrameMs) {
        screen.frame();
        const int now = screen.panel.value();
        CHECK(now <= last);
        // Never more than a small step for the eye, apart from the last one, which is as small as it can be.
        if (now < last && now > 0) CHECK(std::sqrt(last / 100.0f) - std::sqrt(now / 100.0f) < 0.05f);
        ++frames[now];
        last = now;
    }
    CHECK(last == to);
    CHECK(screen.commands <= from - to);  // No percent twice.
    if (to == 0) {
        // The larger the next step looks, the longer the wait before it.
        for (int percent = 1; percent + 1 < std::min(from, 5); ++percent) {
            CHECK(frames[percent] > 0 && frames[percent] >= frames[percent + 1]);
        }
    }
}

void checkWakeUp(Screen& screen)
{
    const int to        = screen.state.brightness;
    int last            = screen.panel.value();
    screen.commands     = 0;
    screen.state.idleMs = 0;
    screen.panel.update(screen.state, FrameMs);
    if (to > 0) CHECK(screen.panel.value() > 0);  // In the first frame.
    for (uint32_t at = FrameMs; at < 150; at += FrameMs) {
        CHECK(screen.panel.value() >= last);
        last = screen.panel.value();
        screen.frame();
    }
    CHECK(screen.panel.value() >= to * 0.9f);
    screen.run(80);
    CHECK(screen.panel.value() == to);
    CHECK(screen.commands <= 14);
}

void savesPower()
{
    for (int brightness = 0; brightness <= 100; ++brightness) {
        Screen plugged(true, brightness);
        plugged.idle(PanelBrightness::ConnectedDimMs);
        const int readable = PanelBrightness::choose({.connected = true, .brightness = brightness, .idleMs = Hour});
        CHECK(readable >= std::min(brightness, 15) && readable <= std::max(15, brightness / 2));
        checkFadeDown(plugged, brightness, readable);
        plugged.commands = 0;
        plugged.run(10 * Minute);
        CHECK(plugged.panel.value() == readable && plugged.commands == 0);
        checkWakeUp(plugged);

        Screen battery(false, brightness);
        battery.idle(PanelBrightness::BatteryDimMs);
        const int low = PanelBrightness::choose({.brightness = brightness, .idleMs = PanelBrightness::BatteryDimMs});
        CHECK(low <= 10 && low <= readable);
        if (brightness > 1) CHECK(low > 0 && low < brightness);
        checkFadeDown(battery, brightness, low);
        battery.idle(PanelBrightness::BatteryOffMs);
        checkFadeDown(battery, low, 0);
        battery.run(Minute);
        CHECK(battery.panel.value() == 0);
        checkWakeUp(battery);
    }
}

void wakesFromTheMiddleOfAFade()
{
    for (uint32_t late = 0; late < PanelBrightness::FadeMs + 200; late += 100) {
        for (const uint32_t start : {PanelBrightness::BatteryDimMs, PanelBrightness::BatteryOffMs}) {
            Screen screen(false, 80);
            screen.idle(start + late);
            checkWakeUp(screen);
        }
    }
}

void followsThePowerSource()
{
    Screen screen(true, 80);
    screen.run(Hour);
    CHECK(screen.panel.value() == 32);
    screen.state.connected = false;  // The idle time stays long. Off, but still as a fade.
    checkFadeDown(screen, 32, 0);
    screen.state.connected = true;
    screen.frame();
    CHECK(screen.panel.value() > 0);
    screen.run(300);
    CHECK(screen.panel.value() == 32);
}

// A panel that closes does not light up again, but a dark one gets some light for the last, black picture.
void closesWithoutAFlash()
{
    for (const uint32_t idle : {uint32_t(0), PanelBrightness::BatteryDimMs + 1500, Minute, 3 * Minute}) {
        Screen screen(false, 80);
        screen.idle(idle);
        const int before     = screen.panel.value();
        screen.state.leaving = true;
        screen.state.idleMs  = 0;  // The press that closes the app.
        for (int i = 0; i < 60; ++i) {
            screen.frame();
            CHECK(screen.panel.value() == std::max(before, 1));
        }
    }
}

}  // namespace

int main()
{
    savesPower();
    wakesFromTheMiddleOfAFade();
    followsThePowerSource();
    closesWithoutAFlash();
    std::printf("The panel saves power and wakes up as it should.\n");
}
