/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "model/eye_input.h"
#include "view/eye_screen.h"
#include <apps/app_talk/view/stage/panel_brightness.h>
#include <hal/direct_display.h>
#include <mooncake.h>
#include <cstdint>
#include <memory>

/**
 * @brief Sharingan and Rinnegan: the round screen is the eye. The side keys go through them, a slide shows the name.
 *
 */
class AppEyes : public mooncake::AppAbility {
public:
    AppEyes();

    void onCreate() override;
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

private:
    std::unique_ptr<DirectDisplay> _display;
    std::unique_ptr<eyes::EyeScreen> _screen;
    eyes::EyeInput _input;
    talk::PanelBrightness _panel;
    int _eye              = 0;  // Stays while the watch is on.
    bool _leaving         = false;
    int _brightness       = 0;
    int _shown_brightness = 0;
    uint32_t _now         = 0;
    uint32_t _leave_time  = 0;
    uint32_t _last_active = 0;
    int _frames           = 0;
    int64_t _work_us      = 0;  // Calculating, without waiting for the panel.
    int64_t _opened       = 0;

    void draw();
    void setBrightness(int brightness);
};
