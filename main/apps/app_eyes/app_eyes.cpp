/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_eyes.h"
#include "model/feel.h"
#include "profile.h"
#include <esp_timer.h>
#include <hal/hal.h>
#include <icon_eyes.h>
#include <mooncake_log.h>
#include <algorithm>
#include <array>

using namespace mooncake;
using eyes::EyeRaster;
using eyes::EyeScreen;
namespace feel = eyes::feel;

namespace {

constexpr uint32_t LeaveMs = 500;  // Leave even if the animation does not end.
constexpr uint32_t Refresh = DirectDisplay::RefreshUs;
// A picture that takes a little longer than a refresh only makes one of many late, and that one is not seen. Above
// this too many would be.
constexpr uint32_t TooMuch = Refresh * 9 / 8;
constexpr int MaxSteps     = 6;  // Refreshes that the movement goes on at once.
// So late in a refresh the first strip waits for the next one: the reading line is about to come back to it. A picture
// that is slower than the line in some places needs that much more time before it.
constexpr uint32_t LastChance = 600;

uint32_t clock_us()
{
    return uint32_t(esp_timer_get_time());
}

// Whole refreshes from one time to a later one, to the nearest.
int refreshes(uint32_t from, uint32_t to)
{
    return (int32_t(to - from) + int32_t(Refresh / 2)) / int32_t(Refresh);
}

static_assert(EyeRaster::StripRows == DirectDisplay::StripRows);

#ifdef STOPWATCH_EYES_PROFILE
eyes::Profile profile;
#endif

}  // namespace

AppEyes::AppEyes()
{
    setAppInfo().name = "Sharingan";
    setAppInfo().icon = const_cast<mcui::render::SurfaceView*>(&stopwatch_assets::icon_eyes);
}

void AppEyes::onCreate()
{
    mclog::tagInfo(getAppInfo().name, "on create");
}

void AppEyes::onOpen()
{
    mclog::tagInfo(getAppInfo().name, "on open");

    _brightness       = GetHAL().getBackLightBrightness();
    _shown_brightness = _brightness;
    _leaving          = false;
    _input            = {};
    _panel            = {};

    _display = GetHAL().openDirectDisplay();
    if (!_display) {
        close();
        return;
    }
    _screen  = std::make_unique<EyeScreen>(_eye);
    _partner = std::make_unique<eyes::Partner>();
    if (!_partner->start()) mclog::tagWarn(getAppInfo().name, "no task on the other core: one core draws alone");
    mclog::tagInfo(getAppInfo().name, "fast memory left: {}, {}", heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                   _screen->inFastMemory() ? "all parts in it" : "some parts are outside");
    _in_step  = false;
    _rhythm   = 1;
    _too_much = 0;
    _fast     = false;
    _lead     = 0;
    _behind   = 0;
    _frames  = 0;
    _work_us = 0;
    _opened  = esp_timer_get_time();
    _now         = GetHAL().millis();
    _last_active = _now;
    // What the finger did before has nothing to do with the eye.
    std::array<Hal::TouchMove, Hal::MaxTouchMoves> before;
    GetHAL().readTouchMoves(_touch_seen, before);
}

void AppEyes::onRunning()
{
    keepRhythm();

    // The usual click and vibration, and the state for the launcher.
    GetHAL().updateButtonStates();

    const uint32_t now   = GetHAL().millis();
    const auto touch     = GetHAL().getTouchPoint();
    const auto input     = _input.update({
            .now   = now,
            .left  = GetHAL().isButtonADown(),
            .right = GetHAL().isButtonBDown(),
    });
    const bool was_off = _panel.value() == 0 && now - _last_active > 1000;
    if (input.pressed || touch.num > 0) _last_active = now;
    if (input.leave && !_leaving) {
        _leaving    = true;
        _leave_time = now;
        _screen->leave();
    }
    // A press or a finger on a dark screen only wakes it.
    if (!was_off) _screen->step(input.step);
#ifdef STOPWATCH_EYES_PROFILE
    _last_active = now;
    _screen->step(profile.step(now));
    profile.done(now);
#endif
#ifdef STOPWATCH_EYES_PROFILE
    int x = 0, y = 0;
    const bool finger = profile.finger(now, x, y);
    _screen->touch(finger, x, y, now);
#else
    std::array<Hal::TouchMove, Hal::MaxTouchMoves> moves;
    const int count = GetHAL().readTouchMoves(_touch_seen, moves);
    if (!feel::Grip || (count == 0 && touch.num == 0)) {
        _screen->touch(touch.num > 0, touch.x, touch.y, now);
    } else {
        for (int i = 0; i < count; ++i) _screen->touch(moves[i].down, moves[i].x, moves[i].y, moves[i].time);
    }
#endif
    if (was_off) _screen->ignoreTouch();
    _eye = _screen->current();

    // Talk's rules, but the picture itself is what the owner looks at: no dimming before a minute on battery either.
    const uint32_t idle = now - _last_active;
    const bool powered  = idle < talk::PanelBrightness::ConnectedDimMs || GetHAL().isBatteryCharging();
    talk::State state;
    state.leaving    = _leaving;
    state.connected  = powered;
    state.brightness = _brightness;
    state.idleMs     = idle;
    _panel.update(state, now - _now);
    _now = now;
    setBrightness(_panel.value());

    if (_panel.value() > 0) {
        draw();
    } else {
        _in_step = false;
    }
    if (_leaving && (_screen->closed() || now - _leave_time >= LeaveMs)) close();
}

// Waits until it is time for the next picture, and chooses how many refreshes each one has.
void AppEyes::keepRhythm()
{
    if (!_in_step) {
        // Nothing is drawn: the dark screen is still looked at once in every refresh.
        _display->waitForRefresh();
        _began  = clock_us();
        _waited = 0;
        return;
    }
    // Two pictures in a row with too much work show that the fast part of this change needs the slower rhythm. It
    // keeps that until its end.
    const uint32_t cost = clock_us() - _began - _waited;
    _too_much           = _fast && cost > TooMuch ? _too_much + 1 : 0;
    _fast               = _screen->fastPart();
    _rhythm             = _fast && (_too_much >= 2 || _rhythm == 2) ? 2 : 1;

    // The work before the first strip takes a while: that strip is ready when its refresh begins.
    _slot   = _display->waitUntil(_shown + _rhythm * Refresh - _lead);
    _began  = clock_us();
    _waited = 0;
}

void AppEyes::draw()
{
    const uint32_t begin = clock_us();
#ifdef STOPWATCH_EYES_PROFILE
    profile.frame(_display->refreshStart());
#endif
    // The refresh that is going on at a time. Only the last signal is known, so later ones are counted from it.
    const auto refresh_at = [this](uint32_t time) {
        const uint32_t start = _display->refreshStart();
        return start + uint32_t(std::max<int32_t>(int32_t(time - start), 0)) / Refresh * Refresh;
    };

    // The movement goes on to the refresh in which this picture will be sent.
    uint32_t meant = refresh_at(begin + _lead);
    int steps      = 1;
    if (_in_step) {
        meant += uint32_t(std::max(_rhythm - refreshes(_shown, meant), 0)) * Refresh;
        steps = std::clamp(refreshes(_meant, meant), 1, MaxSteps);
    }
    _meant = meant;
    _screen->update(steps * (Refresh / 1e6f));
    _partner->both([this](int half) { _screen->prepare(half); });
    _screen->finish();
    _work_us += clock_us() - begin;
#ifdef STOPWATCH_EYES_PROFILE
    profile.prepared();
    uint32_t dma = 0;
#endif

    ++_frames;
    uint32_t start    = 0;
    const auto strips = _display->strips();
    // How far the strips fall behind a line that starts together with the first one, without the waiting.
    uint32_t first = 0, waiting = 0;
    int32_t behind = 0;
    _display->BeginFrame({0, 0, eyes::ScreenSize, eyes::ScreenSize});
    for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
        const auto& surface = strips[strip & 1];
#ifdef STOPWATCH_EYES_PROFILE
        const uint32_t ready_from = clock_us();
#endif
        _display->WaitSurfaceReady(surface);
        auto* pixels         = reinterpret_cast<uint16_t*>(surface.BytesData());
        const uint32_t from  = clock_us();
        _partner->both([&](int half) { _screen->draw(strip, half, pixels); });
        _screen->drawName(strip, pixels);
        const uint32_t drawn = clock_us();
        _work_us += drawn - from;

        if (strip == 0) {
            // Now it is known in which refresh the picture goes out: a later one if the work took too long.
            _lead += (int32_t(drawn - begin) - int32_t(_lead)) / 4;
            start = refresh_at(drawn + LastChance + _behind);
            if (const int early = refreshes(start, meant); early > 0) start += early * Refresh;
            _shown   = start;
            _in_step = true;
            first    = drawn;
        }
        const int16_t left  = int16_t(EyeScreen::border(strip));
        const int16_t top   = int16_t(strip * EyeRaster::StripRows);
        const int16_t rows  = int16_t(std::min<int>(EyeRaster::StripRows, eyes::ScreenSize - top));
        const int16_t width = int16_t(eyes::ScreenSize - 2 * left);
        const uint32_t line = _display->waitForLine(top + rows, start);
        _waited += line;
        waiting += line;
#ifdef STOPWATCH_EYES_PROFILE
        const uint32_t push = clock_us();
#endif
        _display->Present({left, top, width, rows}, {pixels, width, rows, width, surface.format});
        behind = std::max(behind, int32_t(clock_us() - first - waiting) - top * DirectDisplay::LineNs / 1000);
#ifdef STOPWATCH_EYES_PROFILE
        const uint32_t sent = clock_us();
        dma += (from - ready_from) + (sent - push);
        profile.drawn(drawn - from);
        profile.waited(line);
        profile.sent(top, rows, sent, sent + width * rows * 2 / 40);
#endif
    }
    _display->EndFrame();
    _behind = uint32_t(behind);
#ifdef STOPWATCH_EYES_PROFILE
    const auto times = _partner->takeTimes();
    profile.finish({.parts   = _screen->takeTimes(),
                    .speed   = _screen->speed(),
                    .copies  = _screen->copies(),
                    .steps   = steps,
                    .rhythm  = _rhythm,
                    .here    = times.here,
                    .there   = times.there,
                    .partner = times.waiting,
                    .dma     = dma,
                    .slot    = _slot});
#endif
}

void AppEyes::onClose()
{
    const int frames = std::max(_frames, 1);
    mclog::tagInfo(getAppInfo().name, "on close: {:.1f} frames per second, {:.1f} ms each to draw",
                   frames * 1e6f / std::max<int64_t>(esp_timer_get_time() - _opened, 1), _work_us / 1000.0f / frames);

    _partner.reset();
    _screen.reset();
    _display.reset();
    setBrightness(_brightness);

    // The launcher must repaint the pixels drawn here.
    GetHAL().invalidateMooncakeFrame();
}

void AppEyes::setBrightness(int brightness)
{
    if (_shown_brightness == brightness) return;
    _shown_brightness = brightness;
    GetHAL().setBackLightBrightness(brightness);
}
