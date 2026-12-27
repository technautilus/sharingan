/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects written out by hand: the classes that they were before the player of descriptions carried them out. They
// take their numbers from the descriptions, and played_test.cpp plays both beside each other: the player must do with
// these numbers just what is written here. If the description of one of them gets another form than its class, and not
// only other numbers, its class here has served its time.
#pragma once
#include "../../main/apps/app_eyes/effects/afterimage.h"
#include "../../main/apps/app_eyes/effects/heartbeat.h"
#include "../../main/apps/app_eyes/effects/ring_push.h"
#include <algorithm>
#include <cmath>

namespace eyes::by_hand {

class Afterimage final : public Effect {
public:
    static constexpr const play::Track& Track = effects::afterimage.tracks[0];
    static constexpr const play::Key &Part = Track.keys[0], &Merge = Track.keys[1];

    const char* name() const override
    {
        return "afterimage";
    }
    bool fits(const EyeDesign& eye) const override
    {
        return !eye.contours.empty() && level_of(eye) != Level::Rinnegan;
    }
    Times plan(const Cue& cue, Dice& dice) override
    {
        _far   = Part.to.times * dice.between(Part.to.of.from, Part.to.of.to);
        _hold  = dice.between(Merge.at.varies.from, Merge.at.varies.to);
        _merge = Merge.pace * cue.pace;
        return {_hold + Track.after.held / _merge, _hold + Track.after.over / _merge};
    }
    void begin() override
    {
        _time = 0.0f;
        _to   = _far;
        _pace = Part.pace;
    }
    void stop() override
    {
        if (_to != 0.0f) _to = 0.0f, _pace = Track.cut_pace.number;
    }
    void update(float seconds) override
    {
        _time += seconds;
        if (_to != 0.0f && _time > _hold) _to = 0.0f, _pace = _merge;
        _apart.go(_to, _pace, seconds);
        if (_to == 0.0f && _apart.value < Track.gone) _apart.set(0.0f);
    }
    bool over() const override
    {
        return _to == 0.0f && _apart.value == 0.0f;
    }
    float left() const override
    {
        if (over()) return 0.0f;
        return _to != 0.0f ? std::max(_hold - _time, 0.0f) + Track.after.left / _merge : Track.after.left_gone / _pace;
    }
    void show(Pose& pose) const override
    {
        pose.split = std::max(pose.split, _apart.value);
    }

private:
    float _far   = 0.0f;  // This time: so far apart,
    float _hold  = 0.0f;  // for so long,
    float _merge = 1.0f;  // and together again at this pace.
    float _time  = 0.0f;  // Seconds since it began.
    float _to    = 0.0f;  // Where the two are going now,
    float _pace  = 1.0f;  // and how fast.
    Soft _apart;
};

class Heartbeat final : public Effect {
public:
    static constexpr const play::Track& Track = effects::heartbeat.tracks[0];
    static constexpr const play::Key &First = Track.keys[0], &Second = Track.keys[1];
    static constexpr int MostBeats = Track.beats.to;

    const char* name() const override
    {
        return "heartbeat";
    }
    bool fits(const EyeDesign&) const override
    {
        return true;
    }
    Times plan(const Cue& cue, Dice& dice) override
    {
        const auto about = [&](const play::Time& time) {
            return time.times * dice.between(time.varies.from, time.varies.to) / cue.pace;
        };
        _count   = 2 * (2 + int(dice.next() % (MostBeats - 1)));
        float at = 0.0f;
        for (int i = 0; i < _count; i += 2) {
            const float strong = dice.between(First.to.of.from, First.to.of.to);
            _thumps[i]         = {at, strong};
            _thumps[i + 1]     = {at + about(Second.at), strong * Second.to.times};
            at += about(Track.every);
        }
        const float last = _thumps[_count - 1].at + First.held;
        return {last + Track.after.held, last + Track.after.over};
    }
    void begin() override
    {
        _time = 0.0f;
        _next = 0;
    }
    void stop() override
    {
        _next = _count;  // No other thump. The last one sinks back as it does by itself.
    }
    void update(float seconds) override
    {
        if (_time < 0.0f) return;
        _time += seconds;
        if (_next < _count && _time > _thumps[_next].at) {
            _to    = _thumps[_next].strong;
            _until = _thumps[_next++].at + First.held;
        }
        const bool rises = _to != 0.0f && _time <= _until;
        if (!rises) _to = 0.0f;
        _swell.go(_to, rises ? First.pace : First.back.number, seconds);
        if (!rises && _next == _count && _swell.value < Track.gone) _swell.set(0.0f), _time = -1.0f;
    }
    bool over() const override
    {
        return _time < 0.0f;
    }
    float left() const override
    {
        if (over()) return 0.0f;
        const float last = _next < _count ? _thumps[_count - 1].at + First.held : _to != 0.0f ? _until : _time;
        return std::max(last - _time, 0.0f) + Track.after.left;
    }
    void show(Pose& pose) const override
    {
        pose.near += Track.outs[0].times * _swell.value;
        pose.tight += Track.outs[1].times * _swell.value;
    }

private:
    struct Thump {
        float at;      // Seconds after the beginning,
        float strong;  // and this part of a full one.
    };
    Thump _thumps[2 * MostBeats]{};  // Of this time:
    int _count   = 0;                // so many.
    int _next    = 0;                // The one that comes next.
    float _time  = -1.0f;            // Seconds since it began, below zero when it is over.
    float _to    = 0.0f;             // Where the iris swells to now, or 0: it sinks back.
    float _until = 0.0f;             // It does so until then.
    Soft _swell;
};

class RingPush final : public Effect {
public:
    static constexpr const play::Track &Together = effects::ring_push.tracks[0], &Out = effects::ring_push.tracks[1];
    static constexpr const play::Key &Gather = Together.keys[0], &LetGo = Together.keys[1], &Push = Out.keys[0];

    const char* name() const override
    {
        return "ring_push";
    }
    bool fits(const EyeDesign& eye) const override
    {
        return level_of(eye) == Level::Rinnegan;
    }
    Times plan(const Cue& cue, Dice& dice) override
    {
        _habits         = &cue.habits;
        _gather         = LetGo.at.times * dice.between(LetGo.at.varies.from, LetGo.at.varies.to);
        _push           = Push.to.times * dice.between(Push.to.of.from, Push.to.of.to) - _habits->stare_near;
        const float all = _gather + Push.held + Out.after.left;
        return {all, all};
    }
    void begin() override
    {
        _time = 0.0f;
    }
    void stop() override
    {
        if (_time >= 0.0f) _time = std::max(_time, _gather + Push.held);  // Back at once, softly.
    }
    void update(float seconds) override
    {
        if (_time < 0.0f) return;
        _time += seconds;
        const bool gathers = _time <= _gather, pushes = !gathers && _time <= _gather + Push.held;
        const float pace = gathers ? Gather.pace : pushes ? Push.pace : _habits->settle_pace;
        _near.go(pushes ? _push : 0.0f, pace, seconds);
        _tight.go(gathers ? Gather.to.times - _habits->stare_tight : 0.0f, pace, seconds);
        // Back, and nothing left of it that could be seen.
        if (!gathers && !pushes && std::fabs(_near.value) < Out.gone && std::fabs(_tight.value) < Out.gone) {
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
        return _time < 0.0f ? 0.0f : std::max(_gather + Push.held + Out.after.left - _time, 0.0f);
    }
    void show(Pose& pose) const override
    {
        pose.near += _near.value;
        pose.tight += _tight.value;
    }

private:
    const Habits* _habits = nullptr;  // Of the eye that uses it.
    float _gather = 0.0f;   // This time: it draws together for so long,
    float _push   = 0.0f;   // and is pushed out by so much more than the stare brings the ball nearer.
    float _time   = -1.0f;  // Seconds since it began, below zero when it is over.
    Soft _near, _tight;     // What it adds to the ball.
};

}  // namespace eyes::by_hand
