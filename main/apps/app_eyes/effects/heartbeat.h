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
 * @brief The eye beats like a heart that is heard in the silence: two thumps close together, the second one weaker,
 * then a pause, and again. With each thump the whole iris swells towards you, its pattern is driven outwards and its
 * pupil widens; it is there at once, and sinks back more slowly.
 *
 * Every eye can beat, also one that is only rings. The stronger the eye, the more slowly its heart goes.
 *
 * It only moves the ball, a little nearer than the stare brings it, and never turns the pattern: a picture of it draws
 * the shapes once, as a look that moves does.
 */
class Heartbeat final : public Effect {
public:
    static constexpr float Near       = 0.080f;  // With a full thump the iris is this part larger,
    static constexpr float Wide       = 0.17f;   // and its pattern is driven out from the pupil by this part.
    static constexpr float LeastThump = 0.80f;   // The first thump of a beat has this part of that at least,
    static constexpr float Second     = 0.55f;   // and the second one this part of the first.
    static constexpr int MostBeats    = 3;       // It beats twice, or so many times.
    static constexpr float Apart      = 1.40f;   // Times 1 / pace: from one thump of a beat to the other,
    static constexpr float Every      = 4.4f;    // and from one beat to the next,
    static constexpr float Varies     = 0.12f;   // this part more or less, each time.
    static constexpr float RisePace   = 60.0f;   // The iris swells at this pace,
    static constexpr float RiseTime   = 0.065f;  // for so many seconds: four pictures.
    static constexpr float SinkPace   = 16.0f;   // Then it sinks back at this one.
    static constexpr float SinkHeld   = 0.20f;   // The lids let go so many seconds after the last thump,
    static constexpr float SinkTime   = 0.41f;   // and here nothing of it can be seen any more.
    static constexpr float Gone       = 0.005f;  // Of a full thump: less than this is less than a tenth of a pixel.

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
        const auto about = [&](float time) { return time * dice.between(1.0f - Varies, 1.0f + Varies) / cue.pace; };
        _count           = 2 * (2 + int(dice.next() % (MostBeats - 1)));
        float at         = 0.0f;
        for (int i = 0; i < _count; i += 2) {
            const float strong = dice.between(LeastThump, 1.0f);
            _thumps[i]         = {at, strong};
            _thumps[i + 1]     = {at + about(Apart), strong * Second};
            at += about(Every);
        }
        const float last = _thumps[_count - 1].at + RiseTime;
        return {last + SinkHeld, last + SinkTime};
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
            _until = _thumps[_next++].at + RiseTime;
        }
        const bool rises = _to != 0.0f && _time <= _until;
        if (!rises) _to = 0.0f;
        _swell.go(_to, rises ? RisePace : SinkPace, seconds);
        if (!rises && _next == _count && _swell.value < Gone) _swell.set(0.0f), _time = -1.0f;
    }
    bool over() const override
    {
        return _time < 0.0f;
    }
    float left() const override
    {
        if (over()) return 0.0f;
        const float last = _next < _count ? _thumps[_count - 1].at + RiseTime : _to != 0.0f ? _until : _time;
        return std::max(last - _time, 0.0f) + SinkTime;
    }
    void show(Pose& pose) const override
    {
        pose.near += Near * _swell.value;
        pose.tight -= Wide * _swell.value;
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

}  // namespace eyes
