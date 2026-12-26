/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "effect.h"
#include <algorithm>
#include <array>
#include <string_view>

namespace eyes {

/**
 * @brief The power has cost the eye blood. It wells up along the lower lid and runs down in two streaks, as far as
 * the rim of the screen; there it hangs for a while, and then it runs off.
 *
 * Only the eyes bleed that have Amaterasu, the black flames that burn what the eye looks at: that is the power which
 * makes an eye bleed. It closes a use of the power, and only now and then: see Effect::closes(). Tears draws it.
 */
class Blood final : public Effect {
public:
    static constexpr int Of         = 4;     // One time in so many it closes a use of the power.
    static constexpr float RunTime  = 1.8f;  // Seconds until the last of it is at the rim.
    static constexpr float HeldFrom = 0.9f;  // There it hangs for so long,
    static constexpr float HeldTo   = 2.0f;
    static constexpr float OffTime  = 1.0f;  // and it has run off in so long: also when something cuts it short.
    // The eyes that have Amaterasu, by their names: Itachi's, and the two of Sasuke.
    static constexpr std::array<std::string_view, 3> Eyes = {"宇智波鼬", "宇智波佐助", "佐助 · 永恒"};

    const char* name() const override
    {
        return "blood";
    }
    bool fits(const EyeDesign& eye) const override
    {
        return std::find(Eyes.begin(), Eyes.end(), std::string_view(eye.name)) != Eyes.end();
    }
    int closes() const override
    {
        return Of;
    }
    Times plan(const Cue&, Dice& dice) override
    {
        _hold = dice.between(HeldFrom, HeldTo);
        // The lids hold their pose until it begins to run off.
        return {RunTime + _hold, RunTime + _hold + OffTime};
    }
    void begin() override
    {
        _time  = 0.0f;
        _blood = {0.0f, 0.0f};
        _off   = false;
        _on    = true;
    }
    void stop() override
    {
        _off = true;
    }
    void update(float seconds) override
    {
        if (!_on) return;
        _time += seconds;
        if (_time > RunTime + _hold) _off = true;
        // What is under way runs on while the first of it runs off behind it, and faster.
        _blood.to = std::min(_blood.to + seconds / RunTime, 1.0f);
        if (_off) _blood.from += seconds / OffTime;
        if (_blood.from >= _blood.to) _on = false, _blood = {0.0f, 0.0f};
    }
    bool over() const override
    {
        return !_on;
    }
    float left() const override
    {
        if (!_on) return 0.0f;
        // The end catches up with the head, or the head is at the rim before that and the end comes after it.
        const float behind = _blood.to - _blood.from;
        const float running =
            _off ? std::min(behind / (1.0f / OffTime - 1.0f / RunTime), (1.0f - _blood.from) * OffTime) : OffTime;
        return (_off ? 0.0f : std::max(RunTime + _hold - _time, 0.0f)) + running;
    }
    void show(Pose& pose) const override
    {
        pose.blood = _blood;
    }

private:
    float _hold = 0.0f;  // This time it hangs for so long.
    float _time = 0.0f;  // Seconds since it began.
    Flow _blood{0.0f, 0.0f};
    bool _off = false;  // It runs off.
    bool _on  = false;
};

}  // namespace eyes
