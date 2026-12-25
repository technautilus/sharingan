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
#include <cmath>

using namespace mooncake;
using talk::Mode;

namespace {

constexpr uint32_t FrameMs     = 16;
constexpr uint32_t ConnectMs   = 1500;  // A connected computer needs about 0.8 s to find the microphone.
constexpr uint32_t LeaveMs     = 1000;  // Leave even if the animation does not end.
constexpr float LevelMinDb     = -48.0f;
constexpr float LevelMaxDb     = -6.0f;
constexpr uint32_t TalkLimitMs = 3 * 60 * 1000;  // A stuck button must not leave the microphone open.
constexpr uint32_t CueMs       = 30;
constexpr uint8_t CueStrength  = 60;
constexpr uint32_t CueSettleMs = 55;   // Measured: by then the motor has stopped being audible.
constexpr uint32_t TailMs      = 200;  // Keeps the end of the last word.
constexpr uint32_t StallMs     = 300;  // Another screen, such as a ringing alarm, had control for longer than this.

float level_to_unit(int level)
{
    if (level <= 0) return 0.0f;
    const float db = 20.0f * std::log10(level / 32768.0f);
    return std::clamp((db - LevelMinDb) / (LevelMaxDb - LevelMinDb), 0.0f, 1.0f);
}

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
    _ui          = std::make_unique<talk::TalkUi>(GetHAL().getMooncakeDisplay());
    _mic         = std::make_unique<usb::UsbMic>();

    // The usual click and vibration of a button press would be heard in the recording.
    _button_config = GetHAL().getButtonConfig();
    GetHAL().setButtonConfig({.sfxEnabled = false, .vibrateEnabled = false});

    _brightness       = GetHAL().getBackLightBrightness();
    _shown_brightness = _brightness;
    _held             = false;
    _live             = false;
    _let_go           = false;
    _leaving          = false;
    _state            = {};

    _failed      = !_mic->start();
    _last_loop   = GetHAL().millis();
    _last_active = _last_loop;
    _open_time   = _last_loop;
    _last_frame  = _last_loop - FrameMs;
}

void AppTalk::onRunning()
{
    GetHAL().updateButtonStates();
    const bool go_home = _key_manager->update(false) == input::KeyEvent::GoHome;

    const auto now     = GetHAL().millis();
    const bool stalled = now - _last_loop > StallMs;
    const auto status  = _mic->status();
    _last_loop         = now;

    if (go_home && !_leaving) {
        _leaving    = true;
        _leave_time = now;
    }
    if (stalled) _held = _live = false;
    updateTalk(status, now);
    updateScreen(status, now);
    if (_leaving && (_ui->closed() || now - _leave_time >= LeaveMs)) close();
}

void AppTalk::onClose()
{
    mclog::tagInfo(getAppInfo().name, "on close");

    _mic.reset();
    _ui.reset();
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

    if (!status.connected || _leaving) _held = false;
    if (!status.listening || _leaving) _live = false;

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

void AppTalk::updateScreen(const usb::UsbMic::Status& status, uint32_t now)
{
    if (GetHAL().btnA.isPressed() || GetHAL().btnB.isPressed() || GetHAL().getTouchPoint().num > 0) {
        _last_active = now;
    }
    if (now - _last_frame < FrameMs) return;
    _last_frame = now;

    Mode mode = Mode::Ready;
    if (_failed) {
        mode = Mode::Failed;
    } else if (!status.connected) {
        mode = now - _open_time < ConnectMs ? Mode::Starting : Mode::NotConnected;
    } else if (_let_go) {
        mode = Mode::LetGo;
    } else if (_live) {
        mode = _held ? Mode::Talking : Mode::Tail;
    }
    if (mode != _state.mode) _last_active = now;

    _state = {
        .mode       = mode,
        .leaving    = _leaving,
        .connected  = status.connected,
        .listening  = status.listening,
        .pressed    = GetHAL().btnA.isPressed(),
        .level      = _live ? level_to_unit(_mic->level()) : 0.0f,
        .battery    = GetHAL().getBatteryLevel(),
        .brightness = _brightness,
        .now        = now,
        .idleMs     = now - _last_active,
    };

    GetHAL().refreshMooncakeFrameIfNeeded(_ui->compositor());
    _ui->update(_state);
    setBrightness(_ui->brightness());
}

void AppTalk::setBrightness(int brightness)
{
    if (_shown_brightness == brightness) return;
    _shown_brightness = brightness;
    GetHAL().setBackLightBrightness(brightness);
}
