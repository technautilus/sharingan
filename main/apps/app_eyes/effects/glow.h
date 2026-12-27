/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/soft.h"
#include "effect.h"
#include <algorithm>

namespace eyes {

/**
 * @brief The eye glows. The light comes up fast, stays for a moment, and goes out slowly, the more slowly the
 * stronger the eye is.
 *
 * It only says how much the eye glows. Iris makes the iris lighter and hotter for it and lays its halo around it,
 * and Halo puts what goes on past the lids into the night: so a glow costs what that halo costs, in every picture in
 * which something of it is left.
 */
class Glow final : public Effect {
public:
    static constexpr float MostFrom = 0.80f;  // It glows this much at least, of all that an eye can,
    static constexpr float Pace     = 16.0f;  // and is there in a third of a second.
    static constexpr float HeldFrom = 1.0f;   // So many seconds after its beginning it begins to go out,
    static constexpr float HeldTo   = 1.9f;
    static constexpr float FadePace = 0.5f;   // at so many times the pace of the eye.
    static constexpr float FadeHeld = 2.0f;   // Times 1 / that: two fifths of it are left, and the lids let go;
    static constexpr float FadeOver = 3.9f;   // a tenth is left: something else may follow;
    static constexpr float FadeDone = 5.9f;   // and here it is as good as gone.
    static constexpr float Gone     = 0.02f;  // Less than this nobody sees.
    static constexpr float StopPace = 20.0f;  // Cut short, it goes out at this pace: as fast as a lid moves.

    const char* name() const override
    {
        return "glow";
    }
    bool fits(const EyeDesign&) const override
    {
        return true;
    }
    Times plan(const Cue& cue, Dice& dice) override
    {
        _most = dice.between(MostFrom, 1.0f);
        _hold = dice.between(HeldFrom, HeldTo);
        _fade = FadePace * cue.pace;
        return {_hold + FadeHeld / _fade, _hold + FadeOver / _fade};
    }
    void begin() override
    {
        _time = 0.0f;
        _to   = _most;
        _pace = Pace;
    }
    void stop() override
    {
        if (_to != 0.0f) _to = 0.0f, _pace = StopPace;
    }
    void update(float seconds) override
    {
        _time += seconds;
        if (_to != 0.0f && _time > _hold) _to = 0.0f, _pace = _fade;
        _light.go(_to, _pace, seconds);
        if (_to == 0.0f && _light.value < Gone) _light.set(0.0f);
    }
    bool over() const override
    {
        return _to == 0.0f && _light.value == 0.0f;
    }
    float left() const override
    {
        if (over()) return 0.0f;
        return _to != 0.0f ? std::max(_hold - _time, 0.0f) + FadeDone / _fade : FadeDone / _pace;
    }
    void show(Pose& pose) const override
    {
        pose.glow = std::max(pose.glow, _light.value);
    }

private:
    float _most = 0.0f;  // This time: so much,
    float _hold = 0.0f;  // for so long,
    float _fade = 1.0f;  // and out at this pace.
    float _time = 0.0f;  // Seconds since it began.
    float _to   = 0.0f;  // Where the light is going now,
    float _pace = 1.0f;  // and how fast.
    Soft _light;
};

}  // namespace eyes
