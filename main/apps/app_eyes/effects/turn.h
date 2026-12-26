/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "effect.h"
#include <algorithm>
#include <cmath>

namespace eyes {

/**
 * @brief The pattern turns by itself, once around: pushed once, like a weight that comes to rest by itself. It is
 * fastest early and slower and slower after that, and then it lies exactly a whole turn further on, as it lay.
 *
 * The stronger the eye, the more slowly it turns. Nothing stops it: cut short, it still runs out.
 */
class Turn final : public Effect {
public:
    static constexpr float Angle   = -2.0f * 3.14159265f;  // Against the clock: the heads of the tomoe lead.
    static constexpr int BackwardOf = 4;     // One of so many turns goes with the clock.
    static constexpr float End     = 8.0f;   // Times 1 / pace: then a hair's breadth is left, which is done at once.
    static constexpr float Held    = 4.5f;   // The lids hold their pose until here: the last sixteenth runs out slowly.

    const char* name() const override
    {
        return "turn";
    }
    // Rings alone would not be seen to turn.
    bool fits(const EyeDesign& eye) const override
    {
        return !eye.contours.empty();
    }
    Times plan(const Cue& cue, Dice& dice) override
    {
        _all  = dice.next() % BackwardOf == 0 ? -Angle : Angle;
        _pace = cue.pace;
        return {Held / _pace, End / _pace};
    }
    void begin() override
    {
        _time = _gone = 0.0f;
    }
    void stop() override {}
    void update(float seconds) override
    {
        _step = 0.0f;
        if (_time < 0.0f) return;
        constexpr float Whole = 0.99698084f;  // Of the way, when End is reached.
        _time += seconds;
        const float x    = _time * _pace;
        const bool done  = x >= End;
        const float gone = done ? 1.0f : (1.0f - (1.0f + x) * std::exp(-x)) * (1.0f / Whole);
        _step = _all * (gone - _gone);
        _gone = gone;
        if (done) _time = -1.0f;
    }
    // The last of the way is still in the picture in which the turn ends.
    bool over() const override
    {
        return _time < 0.0f && _step == 0.0f;
    }
    float left() const override
    {
        return _time < 0.0f ? 0.0f : std::max(End / _pace - _time, 0.0f);
    }
    void show(Pose& pose) const override
    {
        pose.turn += _step;
    }

private:
    float _time = -1.0f;  // Seconds that it turns already, below zero if it does not.
    float _pace = 1.0f;
    float _all  = 0.0f;   // The whole angle,
    float _gone = 0.0f;   // the part of it that is done,
    float _step = 0.0f;   // and the angle of this picture.
};

}  // namespace eyes
