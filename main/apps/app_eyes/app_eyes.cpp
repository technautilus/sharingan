/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_eyes.h"
#include <esp_timer.h>
#include <hal/hal.h>
#include <icon_eyes.h>
#include <mooncake_log.h>
#include <algorithm>

using namespace mooncake;
using eyes::EyeRaster;
using eyes::EyeScreen;

namespace {

constexpr uint32_t LeaveMs = 500;  // Leave even if the animation does not end.

static_assert(EyeRaster::StripRows == DirectDisplay::StripRows);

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
    _screen = std::make_unique<EyeScreen>(_eye);
    mclog::tagInfo(getAppInfo().name, "fast memory left: {}, {}", heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
                   _screen->inFastMemory() ? "all parts in it" : "some parts are outside");
    _frames  = 0;
    _work_us = 0;
    _opened  = esp_timer_get_time();
    _now         = GetHAL().millis();
    _last_active = _now;
}

void AppEyes::onRunning()
{
    _display->waitForRefresh();

    // The usual click and vibration, and the state for the launcher.
    GetHAL().updateButtonStates();

    const uint32_t now   = GetHAL().millis();
    const auto touch     = GetHAL().getTouchPoint();
    const auto input     = _input.update({
            .now   = now,
            .left  = GetHAL().isButtonADown(),
            .right = GetHAL().isButtonBDown(),
            .touch = touch.num > 0,
            .x     = touch.x,
            .y     = touch.y,
    });
    const bool was_off = _panel.value() == 0 && now - _last_active > 1000;
    if (input.pressed || input.slides || touch.num > 0) _last_active = now;
    if (input.leave && !_leaving) {
        _leaving    = true;
        _leave_time = now;
        _screen->leave();
    }
    // A press on a dark screen only wakes it.
    if (!was_off) _screen->step(input.step);
    if (input.slides) _screen->showName(now);
    _eye = _screen->current();

    // Talk's rules, but the picture itself is what the owner looks at: no dimming before a minute on battery either.
    const uint32_t idle = now - _last_active;
    const bool powered  = GetHAL().isBatteryCharging() || idle < talk::PanelBrightness::ConnectedDimMs;
    talk::State state;
    state.leaving    = _leaving;
    state.connected  = powered;
    state.brightness = _brightness;
    state.idleMs     = idle;
    _panel.update(state, now - _now);
    _now = now;
    setBrightness(_panel.value());

    if (_panel.value() > 0) draw();
    if (_leaving && (_screen->closed() || now - _leave_time >= LeaveMs)) close();
}

void AppEyes::draw()
{
    const int64_t start = esp_timer_get_time();
    _screen->update(_now);
    _work_us += esp_timer_get_time() - start;
    ++_frames;
    const auto strips = _display->strips();
    _display->BeginFrame({0, 0, eyes::ScreenSize, eyes::ScreenSize});
    for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
        const auto& surface = strips[strip & 1];
        _display->WaitSurfaceReady(surface);
        auto* pixels        = reinterpret_cast<uint16_t*>(surface.BytesData());
        const int64_t begin = esp_timer_get_time();
        const int16_t left  = int16_t(_screen->draw(strip, pixels));
        _work_us += esp_timer_get_time() - begin;
        const int16_t top   = int16_t(strip * EyeRaster::StripRows);
        const int16_t rows  = int16_t(std::min<int>(EyeRaster::StripRows, eyes::ScreenSize - top));
        const int16_t width = int16_t(eyes::ScreenSize - 2 * left);
        _display->waitForLine(top + rows);
        _display->Present({left, top, width, rows}, {pixels, width, rows, width, surface.format});
    }
    _display->EndFrame();
}

void AppEyes::onClose()
{
    const int frames = std::max(_frames, 1);
    mclog::tagInfo(getAppInfo().name, "on close: {:.1f} frames per second, {:.1f} ms each to draw",
                   frames * 1e6f / std::max<int64_t>(esp_timer_get_time() - _opened, 1), _work_us / 1000.0f / frames);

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
