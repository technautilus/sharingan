/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "model/eye_input.h"
#include "partner.h"
#include "view/eye_screen.h"
#include <apps/app_talk/view/stage/panel_brightness.h>
#include <hal/direct_display.h>
#include <mooncake.h>
#include <cstdint>
#include <memory>

/**
 * @brief Sharingan and Rinnegan: the round screen is the eye. The side keys go through them, a tap shows the
 * name, and a slide turns the eye like a wheel.
 *
 * A picture is drawn and sent in strips behind the line that the panel is reading, so that all of it is first seen in
 * the same refresh. The movement goes on by whole refreshes: one for each picture. Only the fast part of a change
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

private:
    std::unique_ptr<DirectDisplay> _display;
    std::unique_ptr<eyes::EyeScreen> _screen;
    std::unique_ptr<eyes::Partner> _partner;
    eyes::EyeInput _input;
    talk::PanelBrightness _panel;
    int _eye              = 0;  // Stays while the watch is on.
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

    // The rhythm of the pictures. Times are in microseconds.
    bool _in_step     = false;  // The last picture is on the panel, and the next one follows it.
    int _rhythm       = 1;      // Refreshes for each picture.
    uint32_t _slow    = 0;      // One bit for each eye whose change has been too much work for one refresh.
    int _too_much     = 0;      // Pictures in a row of the fast part of a change that were.
    bool _fast        = false;  // The last picture belonged to such a part.
    uint32_t _shown   = 0;      // When the refresh began in which the last picture was sent,
    uint32_t _meant   = 0;      // and the one that its movement was calculated for.
    uint32_t _began   = 0;      // The work on it,
    uint32_t _waited  = 0;      // and how much of the time since then was only waiting for the panel.
    uint32_t _lead    = 0;      // From the beginning of the work to the first strip, smoothed.
    uint32_t _slot    = 0;      // How long the last picture waited for its turn.

    void keepRhythm();
    void draw();
    void setBrightness(int brightness);
};
