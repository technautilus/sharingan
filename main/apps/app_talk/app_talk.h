/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "usb/usb_mic.h"
#include "view/talk_ui.h"
#include <apps/common/key_manager/key_manager.h>
#include <mooncake.h>
#include <cstdint>
#include <memory>

/**
 * @brief Push-to-talk USB microphone: the computer hears the watch only while the yellow button is held.
 *
 */
class AppTalk : public mooncake::AppAbility {
public:
    AppTalk();

    void onCreate() override;
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    std::unique_ptr<input::KeyManager> _key_manager;
    std::unique_ptr<usb::UsbMic> _mic;
    std::unique_ptr<talk::TalkUi> _ui;
    Hal::ButtonConfig _button_config;
    talk::State _state;
    bool _failed           = false;
    bool _held             = false;  // The button is held and the press counts.
    bool _live             = false;  // The computer hears the microphone: cue, speech and tail.
    bool _let_go           = false;
    bool _leaving          = false;
    int _brightness        = 0;
    int _shown_brightness  = 0;
    uint32_t _open_time    = 0;
    uint32_t _leave_time   = 0;
    uint32_t _last_loop    = 0;
    uint32_t _last_active  = 0;
    uint32_t _last_frame   = 0;
    uint32_t _press_time   = 0;
    uint32_t _release_time = 0;

    void updateTalk(const usb::UsbMic::Status& status, uint32_t now);
    void updateScreen(const usb::UsbMic::Status& status, uint32_t now);
    void setBrightness(int brightness);
};
