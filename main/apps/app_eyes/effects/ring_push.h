/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/feel.h"
#include "../model/soft.h"
#include "effect.h"
#include <algorithm>
#include <cmath>

namespace eyes {

/**
 * @brief The power of the last eyes. They are rings from corner to corner, and their lids hardly move: a turn alone,
 * of the little that turns in them, would not be seen. The rings around the pupil draw together slowly, like a
 * breath that is taken. Then all of them are pushed out at once, as far as the corners, and come back.
 *
 * It adds to what the stare does to the ball already: its pattern is drawn together more, and then the ball is
 * nearer.
 */
class RingPush final : public Effect {
public:
    static constexpr float GatherTight = 0.16f;  // The rings around the pupil draw together by this part,
    static constexpr float GatherPace  = 3.5f;   // slowly,
    static constexpr float GatherTime  = 1.3f;   // for so many seconds, a little more or less.
    static constexpr float GatherFrom  = 0.80f;
    static constexpr float GatherTo    = 1.15f;
    static constexpr float PushNear    = 0.12f;  // Then all rings are this part further out, as if the ball came nearer,
    static constexpr float PushFrom    = 0.75f;  // or this part of it at least,
    static constexpr float PushPace    = 40.0f;  // fast,
    static constexpr float PushHeld    = 0.15f;  // stay there for so long,
    static constexpr float PushTime    = 0.6f;   // and come back in this time, before the lids let go.
    static constexpr float Gone        = 0.0005f;  // Of the ball's size: less than this is not seen.

    const char* name() const override
    {
        return "ring_push";
    }
    bool fits(const EyeDesign& eye) const override
    {
        return eye.level == Level::Rinnegan;
    }
    Times plan(const Cue&, Dice& dice) override
    {
        _gather = GatherTime * dice.between(GatherFrom, GatherTo);
        _push   = PushNear * dice.between(PushFrom, 1.0f) - feel::StareNear;
        const float all = _gather + PushHeld + PushTime;
        return {all, all};
    }
    void begin() override
    {
        _time = 0.0f;
    }
    void stop() override
    {
        if (_time >= 0.0f) _time = std::max(_time, _gather + PushHeld);  // Back at once, softly.
    }
    void update(float seconds) override
    {
        if (_time < 0.0f) return;
        _time += seconds;
        const bool gathers = _time <= _gather, pushes = !gathers && _time <= _gather + PushHeld;
        const float pace   = gathers ? GatherPace : pushes ? PushPace : feel::SettlePace;
        _near.go(pushes ? _push : 0.0f, pace, seconds);
        _tight.go(gathers ? GatherTight - feel::StareTight : 0.0f, pace, seconds);
        // Back, and nothing left of it that could be seen.
        if (!gathers && !pushes && std::fabs(_near.value) < Gone && std::fabs(_tight.value) < Gone) {
            _near.set(0.0f), _tight.set(0.0f);
            _time = -1.0f;
        }
    }
    bool over() const override
    {
        return _time < 0.0f;
    }
    float left() const override
    {
        return _time < 0.0f ? 0.0f : std::max(_gather + PushHeld + PushTime - _time, 0.0f);
    }
    void show(Pose& pose) const override
    {
        pose.near += _near.value;
        pose.tight += _tight.value;
    }

private:
    float _gather = 0.0f;   // This time: it draws together for so long,
    float _push   = 0.0f;   // and is pushed out by so much more than the stare brings the ball nearer.
    float _time   = -1.0f;  // Seconds since it began, below zero when it is over.
    Soft _near, _tight;     // What it adds to the ball.
};

}  // namespace eyes
