/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_eyes.h"
#include "by_itself.h"
#include "engine/model/feel.h"
#include "engine/model/opening.h"
#include "profile.h"
#include "soak.h"
#include "watch_pack.h"
#include <esp_timer.h>
#include <hal/hal.h>
#include <icon_eyes.h>
#include <mooncake_log.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <string>

using namespace mooncake;
using eyes::EyeRaster;
using eyes::EyeScreen;
using eyes::Rhythm;
namespace feel = eyes::feel;

namespace {

constexpr uint32_t LeaveMs    = 500;   // Leave even if the animation does not end.
constexpr uint32_t ChargingMs = 1000;  // So often it is asked whether the watch gets power: that takes a while.

uint32_t clock_us()
{
    return uint32_t(esp_timer_get_time());
}

static_assert(EyeRaster::StripRows == DirectDisplay::StripRows);
static_assert(Rhythm::Refresh == DirectDisplay::RefreshUs);
static_assert(Rhythm::MaxSteps * Rhythm::Refresh <= EyeScreen::LongestStep * 1e6f);

#ifdef STOPWATCH_EYES_SOAK
eyes::Soak profile;
#elifdef STOPWATCH_EYES_PROFILE
eyes::Profile profile;
eyes::ShakingLog shaking_log;
#endif

// The tools that read what a watch has measured look for this name in the log.
constexpr const char* LogTag = "Irisling";

}  // namespace

AppEyes::AppEyes()
{
    setAppInfo().name = "Irisling";
    setAppInfo().icon = const_cast<mcui::render::SurfaceView*>(&stopwatch_assets::icon_eyes);
}

void AppEyes::onCreate()
{
    mclog::tagInfo(LogTag, "on create");
}

void AppEyes::onOpen()
{
    mclog::tagInfo(LogTag, "on open");

    _brightness       = GetHAL().getBackLightBrightness();
    _shown_brightness = _brightness;
    _leaving          = false;
    _input            = {};
    _panel            = {};
    _shaking          = {};

    // Without its eyes there is nothing to show: back to the launcher, as often as the app is opened.
    if (!eyes::open_pack()) {
        close();
        return;
    }
    if (_eye < 0) _eye = eyes::first_eye();
#ifdef STOPWATCH_EYES_PROFILE_FROM
    eyes::ProfilePart::tell();
    _eye = eyes::ProfilePart::First;
#endif
#ifdef STOPWATCH_EYES_SOAK
    profile.memory("on open");
#endif
    // The task of the other core comes first: its stack must lie in the fast memory, and now that memory is at its
    // emptiest. After the picture there may be no piece of that size, and then the chip gives the stack the slow
    // memory of its clock, and says nothing.
    _partner = std::make_unique<eyes::Partner>();
    if (!_partner->start()) mclog::tagWarn(LogTag, "no task on the other core: one core draws alone");
    // The screen itself lies in the other memory, and only its tables in the fast one. The watch has measured both:
    // from there a picture took less than 0.1 ms longer, and 15 KB more of the fast memory stay free.
    const bool opened = eyes::openBoth(
        _screen, _display, [this] { return eyes::make_slow<EyeScreen>(_eye); },
        [] { return GetHAL().openDirectDisplay(); });
#ifdef STOPWATCH_EYES_SOAK
    profile.memory("after the display");
#endif
    if (!opened) {
        close();
        return;
    }
    std::string outside;
    const auto note = [&](const char* name, const void* part) { eyes::note_outside(outside, name, part); };
    if (_partner->stack()) note("stack", _partner->stack());
    _screen->parts(note);
    mclog::tagInfo(LogTag, "fast memory left: {}, largest piece {}, parts outside: {}",
                   eyes::fast_memory_left(), eyes::fast_memory_piece(), outside.empty() ? "none" : outside.c_str());
#ifdef STOPWATCH_EYES_PROFILE
    // Where each of them lies: the line above only says which of them are in the wrong place.
    std::string places;
    const auto place = [&](const char* name, const void* part) {
        char text[40];
        std::snprintf(text, sizeof text, " %s=%p", name, part);
        places += text;
    };
    place("stack", _partner->stack());
    place("screen", _screen.get());
    _screen->parts(place);
    mclog::tagInfo(LogTag, "places:{}", places);
#endif
    _rhythm         = {};
    _night.forget();
    _frames         = 0;
    _work_us        = 0;
    _opened         = esp_timer_get_time();
    _now            = GetHAL().millis();
    _last_active    = _now;
    _charging_asked = _now - ChargingMs;
    _no_power       = 0;
    // What the finger did before has nothing to do with the eye.
    std::array<Hal::TouchMove, Hal::MaxTouchMoves> before;
    GetHAL().readTouchMoves(_touch_seen, before);
#ifdef STOPWATCH_EYES_SOAK
    profile.open(_now);
#endif
#ifdef STOPWATCH_EYES_OPENS
    eyes::by_itself.open(_now, int(eyes::designs().size()));
#endif
}

#ifdef STOPWATCH_EYES_SOAK
bool AppEyes::soakOpens()
{
    return profile.closed(GetHAL().millis());
}
#endif

void AppEyes::onRunning()
{
#ifdef STOPWATCH_EYES_PROFILE
    profile.entered();
#endif
    keepRhythm();

    // The usual click and vibration, and the state for the launcher.
    GetHAL().updateButtonStates();

    const uint32_t now = GetHAL().millis();
    // A press or a finger on a dark screen only wakes it: the keys know that themselves, the finger is told below.
    const bool was_off = _panel.value() == 0 && now - _last_active > 1000;
#ifdef STOPWATCH_EYES_SOAK
    profile.begin(now);
    const auto touch = profile.point();
    const auto input = _input.update({.now = now, .left = profile.left(), .right = profile.right(), .dark = was_off});
#else
    auto touch = GetHAL().getTouchPoint();
    bool left = GetHAL().isButtonADown(), right = GetHAL().isButtonBDown();
#ifdef STOPWATCH_EYES_OPENS
    left |= eyes::by_itself.left(now), right |= eyes::by_itself.right(now);
    if (eyes::by_itself.taps(now)) touch = {.num = 1, .x = eyes::ScreenSize / 2, .y = eyes::ScreenSize / 2};
#endif
    const auto input = _input.update({
        .now   = now,
        .left  = left,
        .right = right,
        .dark  = was_off,
    });
#ifdef STOPWATCH_EYES_OPENS
    // Before the eye changes: how deep the stacks have been until now.
    if (input.step != 0) logStacks();
#endif
#endif
    if (input.pressed || touch.num > 0) _last_active = now;
    if (input.leave && !_leaving) {
        _leaving    = true;
        _leave_time = now;
        _screen->leave();
    }
    _screen->step(input.step);
#if defined(STOPWATCH_EYES_PROFILE) && !defined(STOPWATCH_EYES_SOAK)
    _last_active = now;
    _screen->step(profile.step(now));
    profile.done(now, _partner->stackLeft(), [] { return uxTaskGetStackHighWaterMark(nullptr); });
#endif
#if defined(STOPWATCH_EYES_PROFILE) && !defined(STOPWATCH_EYES_SOAK)
    int x = 0, y = 0;
    const bool finger = profile.finger(now, x, y);
    _screen->touch(finger, x, y, now);
#else
    std::array<Hal::TouchMove, Hal::MaxTouchMoves> moves;
#ifdef STOPWATCH_EYES_SOAK
    const int count = profile.moves(moves);
#else
    const int count = GetHAL().readTouchMoves(_touch_seen, moves);
#endif
    if (!feel::Grip || (count == 0 && touch.num == 0)) {
        _screen->touch(touch.num > 0, touch.x, touch.y, now);
    } else {
        for (int i = 0; i < count; ++i) _screen->touch(moves[i].down, moves[i].x, moves[i].y, moves[i].time);
    }
#endif
    if (was_off) _screen->ignoreTouch();
    if (feel::Alive) shake(now, input.pressed || touch.num > 0);
#if defined(STOPWATCH_EYES_PROFILE) && !defined(STOPWATCH_EYES_SOAK)
    profile.power(now, *_screen);
#endif
    _eye = _screen->current();

    // The picture itself is what one looks at: no dimming before a minute on battery either.
    const uint32_t idle = now - _last_active;
    const bool lately   = idle < app::PanelBrightness::ConnectedDimMs;
    if (lately) {
        _no_power = 0;
    } else if (now - _charging_asked >= ChargingMs) {
        _charging_asked = now;
#ifdef STOPWATCH_EYES_SOAK
        const bool power = profile.power();
#else
        const bool power = GetHAL().isBatteryCharging();
#endif
        _no_power = power ? 0 : std::min(_no_power + 1, 2);
    }
    app::PanelBrightness::State state;
    state.leaving    = _leaving;
    state.connected  = _no_power < 2;
    state.brightness = _brightness;
    state.idleMs     = idle;
    _panel.update(state, now - _now);
    _now = now;
    setBrightness(_panel.value());

    if (_panel.value() > 0) {
        draw();
        // The main loop sleeps until its next tick before it comes back here. A picture that must begin sooner than
        // that would begin late by the rest of the tick, and it is the pictures without time that have none to lose.
        if (_rhythm.due(clock_us(), portTICK_PERIOD_MS * 1000)) GetHAL().skipLoopRest();
    } else {
        _rhythm.stop();
        _night.forget();
    }
#ifdef STOPWATCH_EYES_SOAK
    profile.end(_eye);
#endif
    if (_leaving && (_screen->closed() || now - _leave_time >= LeaveMs)) close();
}

// Whoever shakes the watch wants to see the eye: that counts as use.
void AppEyes::shake(uint32_t now, bool touched)
{
    const auto moved = GetHAL().getImuData();
    GetHAL().updateImuData();  // For the next picture. It is read between two looks at the touch panel.
    _shaking.update((now - _now) * 0.001f,
                    {{moved.accelX, moved.accelY, moved.accelZ}, {moved.gyroX, moved.gyroY, moved.gyroZ}},
                    touched || !_screen->still());
    if (_shaking.shaken()) _last_active = now;
    _screen->shake(_shaking.strength());
#if defined(STOPWATCH_EYES_PROFILE) && !defined(STOPWATCH_EYES_SOAK)
    shaking_log.add((now - _now) * 0.001f, _shaking.shaken(), _shaking.strength());
#endif
}

// Waits until it is time for the next picture.
void AppEyes::keepRhythm()
{
    if (_rhythm.inStep()) {
        _slot = _display->waitUntil(_rhythm.next(clock_us(), _screen->scene()));
    } else {
        // Nothing is drawn: the dark screen is still looked at once in every refresh.
        _display->waitForRefresh();
    }
    _rhythm.woke(clock_us());
}

void AppEyes::draw()
{
    const uint32_t begin = clock_us();
#ifdef STOPWATCH_EYES_PROFILE
    profile.frame(_display->refreshStart());
#endif
    const int steps = _rhythm.begin(begin, _display->refreshStart());
    _screen->move(steps * (Rhythm::Refresh / 1e6f));
    // The tables of the colours are the most work before the first strip, and need nothing of what this core works
    // out next. So the other core begins with them at once, and this one takes what is left of them when it comes.
    const auto tint = [this](int job) { _screen->tint(job); };
    _partner->start(EyeScreen::TintJobs, tint);
    _screen->pose();
    _partner->join();
    _partner->both([this](int half) { _screen->outline(half); });
    _screen->finish();
    _work_us += clock_us() - begin;
#ifdef STOPWATCH_EYES_PROFILE
    profile.prepared();
    uint32_t dma = 0;
#endif

    ++_frames;
    uint32_t start    = 0;
    const auto strips = _display->strips();
    // How far the strips fall behind a line that starts at the top together with the first one, without the waiting.
    uint32_t first = 0, waiting = 0;
    int32_t behind = 0;
    int sent       = 0;
    _night.begin();
    _display->BeginFrame({0, 0, eyes::ScreenSize, eyes::ScreenSize});
    for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
        // The night above and below the eye is on the panel already.
        const eyes::Sending sending = _night.needed(strip, _screen->ground(strip));
        if (sending == eyes::Sending::None) continue;
        // One of the two strips may still be on its way to the panel: the next one is drawn into the other.
        const auto& surface = strips[sent & 1];
#ifdef STOPWATCH_EYES_PROFILE
        const uint32_t ready_from = clock_us();
#endif
        _display->WaitSurfaceReady(surface);
        auto* pixels         = reinterpret_cast<uint16_t*>(surface.BytesData());
        const uint32_t from  = clock_us();
        _partner->both([&](int half) { _screen->draw(strip, half, pixels); });
        const uint32_t drawn = clock_us();
        _work_us += drawn - from;

        if (sent++ == 0) {
            start = _rhythm.ready(drawn, _display->refreshStart());
            first = drawn;
        }
        const int16_t left  = int16_t(EyeScreen::border(strip));
        const int16_t top   = int16_t(strip * EyeRaster::StripRows);
        const int16_t rows  = int16_t(std::min<int>(EyeRaster::StripRows, eyes::ScreenSize - top));
        const int16_t width = int16_t(eyes::ScreenSize - 2 * left);
        // A strip that changes the picture stays behind the line that the panel is reading, as all of its picture
        // does. One tone over the same tone shows no seam: such a strip would only make the picture wait for the line.
        const bool change   = sending == eyes::Sending::Change;
        const uint32_t line = change ? _display->waitForLine(top + rows, start) : 0;
        _rhythm.waited(line);
        waiting += line;
#ifdef STOPWATCH_EYES_PROFILE
        const uint32_t push = clock_us();
#endif
        _display->Present({left, top, width, rows}, {pixels, width, rows, width, surface.format});
        if (change)
            behind = std::max(behind, int32_t(clock_us() - first - waiting) - top * DirectDisplay::LineNs / 1000);
#ifdef STOPWATCH_EYES_PROFILE
        const uint32_t pushed = clock_us();
        dma += (from - ready_from) + (pushed - push);
        profile.drawn(drawn - from);
        profile.waited(line, push);
        profile.sent(top, rows, pushed, pushed + width * rows * 2 / 40, change);
#endif
    }
    _display->EndFrame();
    // A picture that is all night, on a panel that shows it: there was nothing to send.
    if (sent == 0) {
        first = clock_us();
        start = _rhythm.ready(first, _display->refreshStart());
    }
    _rhythm.sent(behind);
#ifdef STOPWATCH_EYES_PROFILE
    const auto times = _partner->takeTimes();
    const eyes::Meter::Shown shown{.parts   = _screen->takeTimes(),
                                   .speed   = _screen->speed(),
                                   .copies  = _screen->copies(),
                                   .steps   = steps,
                                   .rhythm  = _rhythm.refreshes(),
                                   .here    = times.here,
                                   .there   = times.there,
                                   .partner = times.waiting,
                                   .dma     = dma,
                                   .strips  = sent,
                                   .slot    = _slot,
                                   .start   = start,
                                   .left    = int32_t(start + Rhythm::Refresh - first),
                                   .behind  = behind};
#ifdef STOPWATCH_EYES_SOAK
    profile.finish(shown, *_screen, _panel.value(), _partner->stackLeft());
#else
    profile.finish(shown);
#endif
#endif
}

void AppEyes::onClose()
{
    const int frames = std::max(_frames, 1);
    mclog::tagInfo(LogTag, "on close: {:.1f} frames per second, {:.1f} ms each to draw",
                   frames * 1e6f / std::max<int64_t>(esp_timer_get_time() - _opened, 1), _work_us / 1000.0f / frames);
    logStacks();
#ifdef STOPWATCH_EYES_OPENS
    if (eyes::by_itself.close()) mclog::tagInfo(LogTag, "opened by itself: done");
#endif

    _partner.reset();
    _screen.reset();
    _display.reset();
    setBrightness(_brightness);

    // The launcher must repaint the pixels drawn here.
    GetHAL().invalidateMooncakeFrame();
}

// The least that each stack has had left since the watch is on. The main task draws the launcher too.
void AppEyes::logStacks()
{
    mclog::tagInfo(LogTag, "eye {}: stack left: {} of the main task, {} of the other core", _eye,
                   uxTaskGetStackHighWaterMark(nullptr), _partner ? _partner->stackLeft() : 0);
}

void AppEyes::setBrightness(int brightness)
{
    if (_shown_brightness == brightness) return;
    _shown_brightness = brightness;
    GetHAL().setBackLightBrightness(brightness);
}

// How large the tables are that the eye puts into the fast memory, for tools/fast_memory.py: it reads the sizes of
// these in the map file of the build. Nobody uses them, so the linker leaves them out, and the watch has nothing of
// them. One byte stands for a table that this build does not have there.
#define EYES_FAST_TABLE(name, table) \
    char eyes_fast_table_##name[EyeScreen::TableSizes[table] > 0 ? EyeScreen::TableSizes[table] : 1]
EYES_FAST_TABLE(iris, EyeScreen::IrisTable);
EYES_FAST_TABLE(outlines, EyeScreen::OutlinesTable);
EYES_FAST_TABLE(places, EyeScreen::PlacesTable);
EYES_FAST_TABLE(shades, EyeScreen::ShadesTable);
EYES_FAST_TABLE(figure, EyeScreen::FigureTable);
EYES_FAST_TABLE(lids, EyeScreen::LidsTable);
EYES_FAST_TABLE(halo, EyeScreen::HaloTable);
EYES_FAST_TABLE(skin, EyeScreen::SkinTable);
#undef EYES_FAST_TABLE
static_assert(EyeScreen::Tables == 8, "A new table in the fast memory needs a line above");
