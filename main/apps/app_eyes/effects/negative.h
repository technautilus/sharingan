/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "effect.h"
#include <algorithm>

namespace eyes {

/**
 * @brief The power has struck: for a moment the picture is its negative. It begins as a point in the pupil and bursts
 * out to the rim of the screen, stays, and the picture comes back the same way, from the middle.
 *
 * It closes a use of the power, and only now and then: see Effect::closes(). A place of the screen turns over once
 * and back once, never more: this is no flicker. Inversion draws it, and tones it down. Its edges go as
 * Zone::burst() says, and their times here fit the refresh of the panel: so each of them sends the whole screen in
 * one picture only.
 */
class Negative final : public Effect {
public:
    static constexpr int Of = 6;  // One time in so many it closes a use of the power.
    // Seconds until the negative has reached the rim of the screen: six refreshes of the panel, less a little. So
    // its edge is at the rim in the sixth picture, and at half of the way in the fifth: see Zone::burst().
    static constexpr float OutTime  = 0.10f;
    static constexpr float HeldFrom = 0.22f;  // It stays for so long,
    static constexpr float HeldTo   = 0.40f;
    // and the picture is back in so long: three refreshes, less a little. It is the end of the same burst, without
    // the beginning that is too small to be seen. Cut short, it comes back in the same way, only sooner.
    static constexpr float BackTime = 0.05f;

    const char* name() const override
    {
        return "negative";
    }
    bool fits(const EyeDesign&) const override
    {
        return true;
    }
    int closes() const override
    {
        return Of;
    }
    Times plan(const Cue&, Dice& dice) override
    {
        _hold = dice.between(HeldFrom, HeldTo);
        // The lids let go when the picture begins to come back.
        return {OutTime + _hold, OutTime + _hold + BackTime};
    }
    void begin() override
    {
        _time      = 0.0f;
        _return    = OutTime + _hold;
        _returning = false;
        _zone      = {0.0f, 0.0f};
        _on        = true;
    }
    void stop() override
    {
        if (_on && !_returning) _returning = true, _back = _time + BackTime;
    }
    void update(float seconds) override
    {
        if (!_on) return;
        // The picture begins to come back with the first picture after its time, and from the one before it: so
        // this edge too is at the rim in a picture, and at half of the way in the one before that.
        if (!_returning && _time + seconds > _return) _returning = true, _back = _time + BackTime;
        _time += seconds;
        _zone = {_returning ? Zone::burst(_back - _time) : 0.0f, Zone::burst(OutTime - _time)};
        // The picture has caught up with its negative: nothing is left of it.
        if (_zone.from >= _zone.to) _on = false, _zone = {0.0f, 0.0f};
    }
    bool over() const override
    {
        return !_on;
    }
    float left() const override
    {
        return _on ? std::max((_returning ? _back : _return + BackTime) - _time, 0.0f) : 0.0f;
    }
    void show(Pose& pose) const override
    {
        pose.negative = _zone;
    }

private:
    float _hold   = 0.0f;  // This time it stays for so long.
    float _time   = 0.0f;  // Seconds since it began,
    float _return = 0.0f;  // when the picture is to come back,
    float _back   = 0.0f;  // and, once it does, when all of it is back.
    bool _returning = false;
    Zone _zone{0.0f, 0.0f};
    bool _on = false;
};

}  // namespace eyes
