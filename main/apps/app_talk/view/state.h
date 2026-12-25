/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>

namespace talk {

enum class Mode : uint8_t {
    Starting,      // The USB microphone is being set up.
    Failed,        // It could not be set up. The only way on is to leave.
    NotConnected,  // No computer.
    Ready,         // The button is up; the computer hears silence.
    Talking,       // The computer hears the microphone, from the cue vibration on.
    Tail,          // The button is up, but the last 0.2 s are still being sent.
    LetGo,         // Held for too long: the microphone is off until the button is released.
};

/**
 * @brief Everything the screen may know. AppTalk fills it in on every frame; components only read it.
 */
struct State {
    Mode mode       = Mode::Starting;
    bool leaving    = false;  // The app is closing. It waits for Stage::closed().
    bool connected  = false;  // USB is connected, so there is power.
    bool listening  = false;  // An app on the computer is reading the microphone.
    bool pressed    = false;  // The yellow button is down. In Ready, this means that no app is reading the microphone.
    float level     = 0.0f;   // Voice level, 0..1, linear in decibels. Raw: smooth it where it is used.
    int battery     = 0;      // Percent.
    int brightness  = 100;    // The owner's brightness setting, 0..100.
    uint32_t now    = 0;      // Milliseconds.
    uint32_t idleMs = 0;      // Time since the last button press, touch or change of mode.
};

}  // namespace talk
