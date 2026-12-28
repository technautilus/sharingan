/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "engine/model/eye_input.h"
#include "engine/model/night.h"
#include "engine/model/rhythm.h"
#include "engine/model/shaking.h"
#include "partner.h"
#include "engine/view/eye_screen.h"
#include <apps/common/panel_brightness.h>
#include <hal/direct_display.h>
#include <mooncake.h>
#include <cstdint>
#include <memory>

/**
 * @brief The app Irisling: the round screen is the eye. The side keys go through them, a tap asks the eye for
 * its power, and a slide turns it like a wheel. Left alone it blinks and glances, and shaking the watch makes it fight.
 *
 * A picture is drawn and sent in strips behind the line that the panel is reading, so that all of it is first seen in
 * the same refresh. Strips of the night that the panel shows already are left out. The movement goes on by whole
 * refreshes: one for each picture. Only the fast part of a change
 * that has shown to be too much work gets two, from its beginning to its end, as a steady slower rhythm looks better
 * than an uneven one.
 */
class AppEyes : public mooncake::AppAbility {
public:
    AppEyes();

    void onCreate() override;
    void onOpen() override;
    void onRunning() override;
    void onClose() override;

#ifdef STOPWATCH_EYES_SOAK
    static bool soakOpens();  // Asked by the launcher: the test opens the app again.
#endif

private:
    std::unique_ptr<DirectDisplay> _display;
    eyes::Fast<eyes::EyeScreen> _screen;
    std::unique_ptr<eyes::Partner> _partner;
    eyes::EyeInput _input;
    eyes::Shaking _shaking;
    app::PanelBrightness _panel;
    int _eye              = -1;  // Stays while the watch is on. Before the first time it is none.
    bool _leaving         = false;
    int _brightness       = 0;
    int _shown_brightness = 0;
    uint32_t _now         = 0;
    uint32_t _leave_time  = 0;
    uint32_t _last_active = 0;
    uint32_t _touch_seen  = 0;
    int _frames           = 0;
    int64_t _work_us      = 0;  // Calculating, without waiting for the panel.
    int64_t _opened       = 0;

    eyes::Rhythm _rhythm;
    eyes::Night<eyes::EyeRaster::Strips> _night;
    uint32_t _slot           = 0;  // How long the last picture waited for its turn, in microseconds.
    int _no_power            = 0;  // Answers in a row that the watch gets no power. A failed one looks the same.
    uint32_t _charging_asked = 0;  // When the last one came.

    void keepRhythm();
    void shake(uint32_t now, bool touched);
    void draw();
    void setBrightness(int brightness);
    void logStacks();
};
