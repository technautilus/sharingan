/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../kinds/effect.h"
#include "track.h"
#include <algorithm>

namespace eyes::play {

/**
 * @brief Carries the description of an effect out that names a motion of the engine (Moves in track.h), behind the
 * interface that every effect has. An effect of tracks is carried out in played.h.
 *
 * A motion is a stretch of a way from 0 to 1. Its head goes ahead, it stays for as long as the dice say, and then its
 * end comes after the head: where they are the same, nothing of it is left. The numbers are those of the
 * description, and how the two go is here.
 */
class Moved : public eyes::Effect {
public:
    explicit Moved(const play::Effect& described) : _described(&described)
    {
    }

    const char* name() const override
    {
        return _described->name;
    }
    bool fits(const EyeDesign& eye) const override
    {
        return play::fits(*_described, eye);
    }
    int closes() const override
    {
        return _described->closes_of;
    }
    const char* joins() const override
    {
        return _described->joins;
    }
    Times plan(const Cue&, Dice& dice) override
    {
        const Range& held = moves().held;
        _leave            = moves().out + (held.from == held.to ? held.from : dice.between(held.from, held.to));
        // The lids hold their pose until it begins to leave.
        return {_leave, _leave + moves().back};
    }
    void begin() override
    {
        _time = _from = _to = 0.0f;
        _leaving            = false;
        _on                 = true;
    }
    void stop() override
    {
        if (_on && !_leaving) leave(_time);
    }
    void update(float seconds) override
    {
        if (!_on) return;
        const float before = _time;
        _time += seconds;
        // It begins to leave with the first picture after its time, and from the one before it: so an edge that
        // bursts is at the rim in a picture on its way back too, and at half of the way in the one before that.
        if (!_leaving && _time > _leave) leave(before);
        switch (moves().motion) {
            case Motion::None:
                break;
            case Motion::Burst:
                _to   = Zone::burst(moves().out - _time);
                _from = _leaving ? Zone::burst(_left - _time) : 0.0f;
                break;
            case Motion::Flow:
                // What is under way runs on while its end follows, and faster.
                _to = std::min(_to + seconds / moves().out, 1.0f);
                if (_leaving) _from += seconds / moves().back;
                break;
        }
        // The end has caught up with the head: nothing is left of it.
        if (_from >= _to) _on = false, _from = _to = 0.0f;
    }
    bool over() const override
    {
        return !_on;
    }
    float left() const override
    {
        if (!_on) return 0.0f;
        if (moves().motion == Motion::Flow) {
            if (!_leaving) return std::max(_leave - _time, 0.0f) + moves().back;
            // The end catches up with the head, or the head is at the rim before that and the end comes after it.
            return std::min((_to - _from) / (1.0f / moves().back - 1.0f / moves().out), (1.0f - _from) * moves().back);
        }
        return std::max((_leaving ? _left : _leave + moves().back) - _time, 0.0f);
    }
    void show(Pose& pose) const override
    {
        switch (moves().motion) {
            case Motion::None:
                break;
            case Motion::Burst:
                pose.negative = {_from, _to};
                break;
            case Motion::Flow:
                pose.blood = {_from, _to};
                break;
        }
    }

protected:
    ~Moved() = default;  // Nobody owns an effect through this.

private:
    const Moves& moves() const
    {
        return _described->moves;
    }
    void leave(float now)
    {
        _leaving = true, _left = now + moves().back;
    }

    const play::Effect* _described;  // Not a reference: the life is copied when an eye begins anew.
    float _leave = 0.0f;             // When it is to leave this time,
    float _left  = 0.0f;             // and, once it does, when a burst has left.
    float _time  = 0.0f;             // Seconds since it began.
    float _from = 0.0f, _to = 0.0f;  // Its end and its head, 0..1.
    bool _leaving = false;
    bool _on      = false;
};

}  // namespace eyes::play
