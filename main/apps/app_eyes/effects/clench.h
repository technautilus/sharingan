/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/feel.h"
#include "effect.h"
#include <algorithm>
#include <cmath>

namespace eyes {

/**
 * @brief The eye clenches: its iris shrinks, slower and slower, until it stands small in the white, its pattern drawn
 * close around a narrow pupil, and trembles under the strain, harder and harder. Then it gives way: the iris springs
 * open, larger than it was, and quivers until it is as it was.
 *
 * Nothing here is fast along the circle: the tremble goes no further in a picture than the drawing shows without a
 * blur. So a picture of it draws the shapes once, and not twice as in a turn or an afterimage.
 */
class Clench final : public Effect {
public:
    static constexpr float Small = 0.25f;     // The iris gets this part smaller at most, with the stare. What it leaves
                                              // is the even white, which is the cheapest part of the eye to draw.
    static constexpr float Tight = 0.165f;    // The pattern is drawn together by this part then, with the stare. The
                                              // drawing is right to a fifth of a pixel up to 0.2, and not beyond.
    static constexpr float Least    = 0.80f;  // This part of both at least.
    static constexpr float PullFrom = 0.9f;   // It takes so many seconds,
    static constexpr float PullTo   = 1.7f;
    static constexpr float HeldTime = 0.25f;  // and holds for a moment.
    // At last it trembles so many radians to each side: two swings that are not in step, so that it never looks like a
    // machine. The first has this share of it, and each goes so many times a second.
    static constexpr float Shake      = 0.024f;
    static constexpr float ShakeShare = 0.65f;
    static constexpr float ShakeFast  = 12.0f;
    static constexpr float ShakeSlow  = 8.3f;
    static constexpr float SpringRate = 5.2f;   // It springs open, and quivers so many times a second,
    static constexpr float SpringFade = 8.0f;   // at this pace less and less.
    static constexpr float SpringHeld = 0.30f;  // The lids let go after so many seconds of that,
    static constexpr float SpringTime = 0.72f;  // and here nothing of it can be seen any more.
    static constexpr float StopPace   = 20.0f;  // Cut short, it lets go at this pace, without a spring.
    static constexpr float StopTime   = 0.35f;

    const char* name() const override
    {
        return "clench";
    }
    // The last eyes have no white in which their iris could be small: their rings go on to the corners.
    bool fits(const EyeDesign& eye) const override
    {
        return !eye.contours.empty() && eye.level != Level::Rinnegan;
    }
    Times plan(const Cue&, Dice& dice) override
    {
        _most = dice.between(Least, 1.0f);
        _pull = dice.between(PullFrom, PullTo);
        return {_pull + HeldTime + SpringHeld, _pull + HeldTime + SpringTime};
    }
    void begin() override
    {
        _time    = 0.0f;
        _stopped = false;
        _grip = _side = _step = 0.0f;
    }
    void stop() override
    {
        // When it springs open already it ends by itself as soon.
        if (_time >= 0.0f && _time < _pull + HeldTime && !_stopped) _stopped = true, _from = _grip, _time = 0.0f;
    }
    void update(float seconds) override
    {
        _step = 0.0f;
        if (_time < 0.0f) return;
        _time += seconds;
        float side = 0.0f;
        if (_stopped) {
            _grip = _from * (1.0f + StopPace * _time) * std::exp(-StopPace * _time);
            if (_time >= StopTime) _time = -1.0f;
        } else if (_time < _pull + HeldTime) {
            const float part = std::min(_time / _pull, 1.0f);
            _grip            = _most * part * (2.0f - part);
            side             = Shake * part * part *
                               (ShakeShare * std::sin(Circle * ShakeFast * _time) +
                                (1.0f - ShakeShare) * std::sin(Circle * ShakeSlow * _time));
        } else {
            const float open = _time - _pull - HeldTime;
            _grip            = _most * std::exp(-SpringFade * open) * std::cos(Circle * SpringRate * open);
            if (open >= SpringTime) _time = -1.0f;
        }
        if (_time < 0.0f) _grip = 0.0f;
        // The tremble is an angle, and the pose wants what is added to it: so it always comes back to where it was.
        _step = side - _side;
        _side = side;
    }
    // The way back from the tremble is still in the picture in which it ends.
    bool over() const override
    {
        return _time < 0.0f && _step == 0.0f;
    }
    float left() const override
    {
        if (_time < 0.0f) return 0.0f;
        return std::max((_stopped ? StopTime : _pull + HeldTime + SpringTime) - _time, 0.0f);
    }
    void show(Pose& pose) const override
    {
        // The stare has brought the ball nearer and drawn its pattern together: this is what is missing.
        pose.near -= (Small + feel::StareNear) * _grip;
        pose.tight += (Tight - feel::StareTight) * _grip;
        pose.turn += _step;
    }

private:
    static constexpr float Circle = 2.0f * 3.14159265f;

    float _most   = 0.0f;   // This time: it clenches so hard, 0..1,
    float _pull   = 1.0f;   // in so many seconds.
    float _time   = -1.0f;  // Seconds since it began, or since it was cut short. Below zero when it is over.
    bool _stopped = false;
    float _from   = 0.0f;  // Cut short, it lets go from here.
    float _grip   = 0.0f;  // How hard it clenches in this picture. Below zero it is wider open than it was.
    float _side   = 0.0f;  // The angle at which the tremble has the pattern,
    float _step   = 0.0f;  // and the angle of this picture.
};

}  // namespace eyes
