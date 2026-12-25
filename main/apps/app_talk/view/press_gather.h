/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "state.h"
#include "theme.h"
#include <algorithm>

namespace talk {

/**
 * @brief How far the picture has gathered towards its centre under a press that is not yet a tap or a hold: 0 at rest,
 * 1 when the press is about to become a hold.
 *
 * Only the target of one spring ever changes. So the picture flows on from its place and speed, whatever becomes of the
 * press: a tap lets go, a hold gathers a little further first, a cancelled press sinks back.
 */
class PressGather {
public:
    // How much of the movement is left while listening, where the voice moves the picture too.
    explicit PressGather(float listening) : _listening(listening)
    {
    }

    // Tells whether the press has moved the picture already, so that a change of mode needs no knock of its own.
    bool visible() const
    {
        return _spring.value > 0.05f;
    }
    float value() const
    {
        return _spring.value;
    }

    void update(const State& state, uint32_t dtMs)
    {
        if (state.mode == Mode::Talking && _mode != Mode::Talking && visible()) _carry = CarryMs;
        _mode  = state.mode;
        _carry = state.mode == Mode::Talking ? _carry - std::min(_carry, dtMs) : 0;

        const bool resting = state.mode == Mode::Ready || state.mode == Mode::Tail;
        const float share  = resting ? 1.0f : state.mode == Mode::HandsFree ? _listening : 0.0f;
        const bool pressed = state.pressing && !state.leaving && share > 0.0f;
        _pressed           = pressed ? _pressed + dtMs : 0;

        float target = 0.0f;
        if (pressed) target = share * (Start + (1.0f - Start) * std::min(1.0f, _pressed / FillMs));
        if (_carry > 0) target = Carry;
        _spring.SetTarget(target);
        _spring.Step(dtMs, theme::PressSpring);
    }

private:
    static constexpr float FillMs     = 300.0f;  // As long as the watch waits for a tap.
    static constexpr float Start      = 0.55f;   // The first pull, so that the picture answers in the next frame.
    static constexpr float Carry      = 1.25f;   // A hold gathers further,
    static constexpr uint32_t CarryMs = 100;     // for this long, and then opens with the voice.

    float _listening;
    mcui::core::SpringState _spring;
    Mode _mode        = Mode::Starting;
    uint32_t _pressed = 0;
    uint32_t _carry   = 0;
};

}  // namespace talk
