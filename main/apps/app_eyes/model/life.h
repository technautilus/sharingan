/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "feel.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace eyes {

/**
 * @brief What makes the resting eye alive: when its lids close and narrow, and where it looks.
 *
 * Calm: after a change the eye rests like a pattern. Then, at a moment that nobody can guess, it blinks once and
 * glances to both sides. Later it blinks now and then, sometimes with a glance.
 *
 * Fight: while the watch is shaken the lids are wide open and the look jumps from point to point, exact and locked
 * between the jumps; harder shaking makes the jumps longer and the stops shorter. When the shaking ends, the look
 * comes back to the middle, the lids narrow to a stare, and a blink ends it.
 *
 * It takes the time and how hard the watch is shaken, and gives a pose. It knows nothing of the screen or the
 * sensor, and all its times and points come from a seed. A key or a finger ends everything within feel::QuickEnd,
 * from where it is and without a jump, and the next rest begins anew.
 */
class Life {
public:
    struct Look {
        float x, y;  // From the middle, in radii of the iris. Down and right are positive.
    };
    struct Pose {
        Look look;
        float closed;  // The lids, 0..1,
        float glare;   // and how far they are narrowed to the stare, 0..1. The iris is lighter by as much.
    };

    explicit Life(uint32_t seed = feel::LifeSeed) : _random(seed != 0 ? seed : 1) {}

    // Once for a picture. At rest: no change, no turn, no finger, no name, not opening and not leaving. How hard the
    // watch is shaken, 0..1, counts only then.
    void update(float seconds, bool rest, float shaken = 0.0f)
    {
        if (!feel::Alive) return;
        if (!rest) {
            if (_count > 0) back();
            _count = 0;
            _fight = _won = false;
            calm(seconds);
            return;
        }
        _shaken = std::clamp(shaken, 0.0f, 1.0f);
        if (!_fight && _shaken >= feel::FightFrom) {
            // At once, also in the middle of a blink or of the stare: the lids fly open and the look jumps.
            back();
            _look_speed = 0.0f;
            _fight      = true;
            _won        = false;
            plan();
        } else if (_fight && _shaken < feel::FightUntil) {
            _fight = false;
            _won   = true;  // After the jump that is on its way.
        }
        if (_count == 0) plan();
        while (seconds > 0.0f) {
            const Step& step = _steps[_at];
            const float used = std::min(seconds, step.time - _done);
            _done += used;
            seconds -= used;
            const float part = step.time > 0.0f ? _done / step.time : 1.0f;
            switch (step.act) {
            case Act::Wait:
            case Act::Lock:
                calm(used);
                break;
            case Act::Shut:
                _closed = part * std::sqrt(part);  // It gets faster on its way down.
                break;
            case Act::Held:
                _closed = 1.0f;
                _glare  = 0.0f;  // Behind the lids: they open wide.
                break;
            case Act::Open: {
                const float left = 1.0f - part;
                _closed          = left * left * left;  // Fast at first, soft at the end.
                break;
            }
            case Act::Jump: {
                // Most of the way in the first picture, and no further than the point.
                calm(used);
                const float gone = 1.0f - (1.0f - part) * (1.0f - part);
                _look            = {_from.x + (step.to.x - _from.x) * gone, _from.y + (step.to.y - _from.y) * gone};
                break;
            }
            case Act::Narrow:
                _glare = part * part * (3.0f - 2.0f * part);  // Slowly, and softly at both ends.
                break;
            case Act::Stare:
                _glare = 1.0f;
                break;
            }
            if (_done < step.time) break;
            // The end of a step is exact.
            if (step.act == Act::Jump) _look = step.to;
            if (step.act == Act::Open) _closed = 0.0f;
            _done = 0.0f;
            _from = _look;
            if (++_at == _count) plan();
        }
    }

    Pose pose() const
    {
        return {_look, _closed, _glare};
    }
    // Only the pattern can be seen: lids wide open and the look in the middle.
    bool quiet() const
    {
        return _closed == 0.0f && _glare == 0.0f && _look.x == 0.0f && _look.y == 0.0f;
    }
    bool fighting() const
    {
        return _fight;
    }

    // How far the look goes in a direction, in radii: there the outline of lids.h hides three tenths of the iris.
    // Every eighth of a turn from the right, clockwise. Found by tools/eyes_preview/life_preview.
    static constexpr int Points = 8;
    static constexpr std::array<float, Points> Reach = {1.08f, 0.96f, 0.92f, 1.08f, 1.02f, 0.86f, 0.99f, 1.04f};
    static Look point(int eighth, float part)
    {
        constexpr float H = 0.70710678f;
        constexpr std::array<Look, Points> Ways = {{{1, 0}, {H, H}, {0, 1}, {-H, H}, {-1, 0}, {-H, -H}, {0, -1}, {H, -H}}};
        return {Reach[eighth] * part * Ways[eighth].x, Reach[eighth] * part * Ways[eighth].y};
    }

private:
    enum class Act : uint8_t { Wait, Shut, Held, Open, Jump, Lock, Narrow, Stare };
    struct Step {
        Act act;
        float time;
        Look to;
    };
    static constexpr int MostSteps = 12;  // The end of a fight is the longest.

    std::array<Step, MostSteps> _steps{};
    int _count  = 0;
    int _at     = 0;
    float _done = 0.0f;       // Seconds of the step.
    Look _from{0.0f, 0.0f};  // Where the look was when the step began.
    Look _look{0.0f, 0.0f};
    float _closed      = 0.0f;
    float _glare       = 0.0f;
    float _lid_speed   = 0.0f;  // Lids, stare and look on their way back to rest, for each second.
    float _glare_speed = 0.0f;
    float _look_speed  = 0.0f;
    float _shaken      = 0.0f;
    bool _fight        = false;
    bool _won          = false;  // The fight is over, and its end has not been shown.
    bool _seen         = false;  // The first blink of this rest has been.
    int8_t _point      = -1;     // Where the look jumped to last.
    uint32_t _random;

    // From where they are now to rest, at an even speed.
    void back()
    {
        _lid_speed   = _closed / feel::QuickEnd;
        _glare_speed = _glare / feel::QuickEnd;
        _look_speed  = std::hypot(_look.x, _look.y) / feel::QuickEnd;
        _seen        = false;
    }
    void calm(float seconds)
    {
        _closed = std::max(_closed - _lid_speed * seconds, 0.0f);
        _glare  = std::max(_glare - _glare_speed * seconds, 0.0f);
        if (_closed == 0.0f) _lid_speed = 0.0f;
        if (_glare == 0.0f) _glare_speed = 0.0f;
        if (_look_speed == 0.0f) return;
        const float length = std::hypot(_look.x, _look.y);
        const float step   = _look_speed * seconds;
        if (length <= step) {
            _look       = {0.0f, 0.0f};
            _look_speed = 0.0f;
        } else {
            _look.x -= _look.x / length * step;
            _look.y -= _look.y / length * step;
        }
    }
    uint32_t next()
    {
        _random ^= _random << 13, _random ^= _random >> 17, _random ^= _random << 5;
        return _random;
    }
    float between(float from, float to)
    {
        return from + (to - from) * float(next() >> 8) * (1.0f / 16777216.0f);
    }
    void add(Act act, float time, Look to = {0.0f, 0.0f})
    {
        if (_count < MostSteps) _steps[_count++] = {act, time, to};
    }
    void blink()
    {
        add(Act::Shut, feel::LidShut);
        add(Act::Held, feel::LidHeld);
        add(Act::Open, feel::LidOpen);
    }
    Look jump(Look from, Look to)
    {
        const bool far = std::hypot(to.x - from.x, to.y - from.y) > feel::FarJump;
        add(Act::Jump, far ? feel::FarJumpTime : feel::JumpTime, to);
        return to;
    }
    // Another point than the last one.
    Look other(float part)
    {
        _point = int8_t(_point < 0 ? next() % Points : (_point + 1 + next() % (Points - 1)) % Points);
        return point(_point, part);
    }
    // A calm glance: to one side, or to one and then to the other, and back.
    void glance(bool both)
    {
        const int side = next() & 1 ? 0 : Points / 2;
        Look from      = _look;
        from           = jump(from, point(side, between(feel::SideFrom, feel::SideTo)));
        add(Act::Lock, between(feel::SideLockFrom, feel::SideLockTo));
        if (both) {
            from = jump(from, point((side + Points / 2) % Points, between(feel::SideFrom, feel::SideTo)));
            add(Act::Lock, between(feel::SideLockFrom, feel::SideLockTo));
        }
        jump(from, {0.0f, 0.0f});
    }
    // What the eye does next.
    void plan()
    {
        _count = _at = 0;
        _done        = 0.0f;
        _from        = _look;
        if (_fight) {
            // One jump and its stop. Harder shaking: further and shorter.
            const float far = feel::FightNear + (1.0f - feel::FightNear) * _shaken;
            jump(_look, other(far * between(0.85f, 1.0f)));
            add(Act::Lock, (feel::LockTo + (feel::LockFrom - feel::LockTo) * _shaken) * between(0.8f, 1.2f));
            return;
        }
        if (_won) {
            // One or two last jumps, back to the middle: it has found you. The stare, and a blink that ends it.
            _won      = false;
            Look from = _look;
            for (int last = 1 + int(next() & 1); last > 0; --last) {
                from = jump(from, other(feel::FightNear));
                add(Act::Lock, between(feel::LockFrom, feel::LockTo));
            }
            jump(from, {0.0f, 0.0f});
            add(Act::Lock, 0.12f);
            add(Act::Narrow, feel::GlareIn);
            add(Act::Stare, between(feel::GlareFrom, feel::GlareTo));
            blink();
            _seen = true;
            return;
        }
        if (!_seen) {
            // The first time after a rest has begun: until the blink it is only a pattern.
            _seen = true;
            add(Act::Wait, between(feel::FirstFrom, feel::FirstTo));
            blink();
            add(Act::Wait, between(feel::PauseFrom, feel::PauseTo));
            glance(true);
            return;
        }
        add(Act::Wait, between(feel::AgainFrom, feel::AgainTo));
        blink();
        if (next() % 6 == 0) {  // Now and then twice.
            add(Act::Wait, 0.07f);
            blink();
        } else if (next() % feel::GlanceOf == 0) {
            add(Act::Wait, between(feel::PauseFrom, feel::PauseTo));
            glance(next() % 3 == 0);
        }
    }
};

}  // namespace eyes
