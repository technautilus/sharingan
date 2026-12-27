/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>

namespace app {

/**
 * @brief Chooses the panel brightness from the idle time and the power source, and fades to it.
 */
class PanelBrightness {
public:
    static constexpr uint32_t ConnectedDimMs = 60 * 1000;
    static constexpr uint32_t BatteryDimMs   = 20 * 1000;
    static constexpr uint32_t BatteryOffMs   = 120 * 1000;
    static constexpr uint32_t FadeMs         = 3000;  // Every fade down, however far.

    struct State {
        bool leaving    = false;  // The app is closing.
        bool connected  = false;  // There is power.
        int brightness  = 100;    // The owner's brightness setting, 0..100.
        uint32_t idleMs = 0;      // Time since the last use.
    };

    void update(const State& state, uint32_t dtMs);

    // Whole percent, never above the owner's setting.
    int value() const
    {
        return _shown;
    }
    // Where the brightness should go while nothing is closing.
    static int choose(const State& state);

private:
    // The eye sees about the square root of the light, so the fade runs on that: 0..1.
    float _sight = 0.0f;
    float _speed = 0.0f;  // Of a fade down, per millisecond.
    int _target  = -1;    // -1: not started.
    int _shown   = 0;
};

}  // namespace app
