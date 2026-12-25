/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "app_talk.h"
#include <icon_talk.h>
#include <hal/hal.h>
#include <mooncake_log.h>
#include <algorithm>

using namespace mooncake;
using view::TalkScreen;

namespace {

constexpr uint32_t MeterMs     = 33;
constexpr uint32_t DimAfterMs  = 20000;
constexpr uint32_t OffAfterMs  = 120000;
constexpr int DimBrightness    = 10;
constexpr uint32_t TalkLimitMs = 3 * 60 * 1000;  // A stuck button must not leave the microphone open.
constexpr uint32_t CueMs       = 30;
constexpr uint8_t CueStrength  = 60;
constexpr uint32_t CueSettleMs = 55;   // Measured: by then the motor has stopped being audible.
constexpr uint32_t TailMs      = 200;  // Keeps the end of the last word.
constexpr uint32_t StallMs     = 300;  // Another screen, such as a ringing alarm, had control for longer than this.

}  // namespace

AppTalk::AppTalk()
{
    setAppInfo().name = "Talk";
    setAppInfo().icon = const_cast<mcui::render::SurfaceView*>(&stopwatch_assets::icon_talk);
}

void AppTalk::onCreate()
{
    mclog::tagInfo(getAppInfo().name, "on create");
}

void AppTalk::onOpen()
{
    mclog::tagInfo(getAppInfo().name, "on open");

    _key_manager = std::make_unique<input::KeyManager>();
    _view        = std::make_unique<view::TalkView>(GetHAL().getDisplay());
    _mic         = std::make_unique<usb::UsbMic>();

    // The usual click and vibration of a button press would be heard in the recording.
    _button_config = GetHAL().getButtonConfig();
    GetHAL().setButtonConfig({.sfxEnabled = false, .vibrateEnabled = false});

    _brightness       = GetHAL().getBackLightBrightness();
    _shown_brightness = _brightness;
    _held             = false;
    _live             = false;
    _let_go           = false;
    _listening        = false;
    showScreen(TalkScreen::Starting);

    _failed        = !_mic->start();
    _last_loop     = GetHAL().millis();
    _last_activity = _last_loop;
}

void AppTalk::onRunning()
{
    GetHAL().updateButtonStates();
    if (_key_manager->update(false) == input::KeyEvent::GoHome) {
        close();
        return;
    }

    const auto now     = GetHAL().millis();
    const bool stalled = now - _last_loop > StallMs;
    const auto status  = _mic->status();
    _last_loop         = now;

    if (stalled) _held = _live = false;
    updateTalk(status, now);
    updateScreen(status, stalled, now);
    updateBrightness(now);
}

void AppTalk::onClose()
{
    mclog::tagInfo(getAppInfo().name, "on close");

    _mic.reset();
    _view.reset();
    _key_manager.reset();
    GetHAL().setButtonConfig(_button_config);
    setBrightness(_brightness);

    // The launcher must repaint the pixels drawn here.
    GetHAL().invalidateMooncakeFrame();
}

void AppTalk::updateTalk(const usb::UsbMic::Status& status, uint32_t now)
{
    const auto& button = GetHAL().btnA;
    if (button.wasPressed()) {
        _held       = status.connected;
        _press_time = now;
    } else if (!button.isPressed()) {
        if (_held) _release_time = now;
        _held   = false;
        _let_go = false;
    } else if (_held && now - _press_time >= TalkLimitMs) {
        _held   = false;
        _live   = false;
        _let_go = true;
    }

    if (!status.connected) _held = false;
    if (!status.listening) _live = false;

    if (_held && !_live && status.listening) {
        // The pulse promises that everything said after it is heard, so it waits until the computer is reading the
        // microphone. The microphone opens as the motor stops. Pressing again during the tail just continues.
        _live = true;
        GetHAL().vibrate(CueMs, CueStrength);
        _mic->startTalk(CueMs + CueSettleMs);
    } else if (_live && !_held && now - _release_time >= TailMs) {
        _live = false;
    }

    if (_live) {
        _mic->holdTalk();
    } else {
        _mic->releaseTalk();
    }
}

void AppTalk::updateScreen(const usb::UsbMic::Status& status, bool redraw, uint32_t now)
{
    TalkScreen screen = TalkScreen::Ready;
    if (_failed) {
        screen = TalkScreen::Failed;
    } else if (!status.connected) {
        screen = TalkScreen::NotConnected;
    } else if (_let_go) {
        screen = TalkScreen::LetGo;
    } else if (_live) {
        screen = TalkScreen::Talking;
    }

    if (screen != _screen) _last_activity = now;
    if (redraw || screen != _screen || status.listening != _listening) {
        _listening = status.listening;
        showScreen(screen);
    } else if (screen == TalkScreen::Talking && now - _last_meter >= MeterMs) {
        _last_meter = now;
        GetHAL().beginDisplayFrame();
        _view->drawMeter(_mic->level());
        GetHAL().presentDisplayFrame();
    }
}

void AppTalk::updateBrightness(uint32_t now)
{
    if (GetHAL().btnA.isPressed() || GetHAL().btnB.isPressed() || GetHAL().getTouchPoint().num > 0) {
        _last_activity = now;
    }

    const uint32_t idle = now - _last_activity;
    setBrightness(idle >= OffAfterMs ? 0 : idle >= DimAfterMs ? std::min(DimBrightness, _brightness) : _brightness);
}

void AppTalk::showScreen(TalkScreen screen)
{
    _screen = screen;
    GetHAL().beginDisplayFrame();
    _view->drawScreen(screen, _listening, GetHAL().getBatteryLevel());
    GetHAL().presentDisplayFrame();
}

void AppTalk::setBrightness(int brightness)
{
    if (_shown_brightness == brightness) return;
    _shown_brightness = brightness;
    GetHAL().setBackLightBrightness(brightness);
}
