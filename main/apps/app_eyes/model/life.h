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
 * @brief What makes the resting eye alive: somebody behind it who decides, and a body that follows.
 *
 * After a change the eye rests like a pattern. Then, at a moment that nobody can guess, it blinks, and from then on
 * it is a whole eye, lit as far as its corners. It rests on you and blinks. Now and then it glances aside, or loses
 * interest: the look wanders off and the lids sink, until one jump brings it back. And sometimes it stares: it is on
 * you at once, with the lids wide open, and stays so.
 *
 * Fight: while the watch is shaken the lids are wide open and the look jumps from point to point, exact and locked
 * between the jumps; harder shaking makes the jumps longer and the stops shorter. When the shaking ends, the look
 * comes back to the middle, the lids narrow to a glare, and a blink ends it. For a while after that it is more awake.
 *
 * Nothing of it is a film. One side decides what comes next: where to look, which pose the lids should take, when
 * to blink. The other side is the body: a jump takes the longer the further it goes, a far one may shut the lid for a
 * moment, the lids follow the ball a little late, fly open fast and come back slowly, and a look that holds a point
 * still makes tiny jumps. So every pose has a way in and a way out, from wherever the body is.
 *
 * It takes the time and how hard the watch is shaken, and gives a pose. It knows nothing of the screen or the
 * sensor, and all its times and points come from a seed. A key or a finger ends everything within feel::QuickEnd,
 * from where it is and without a jump; the white goes out a little later. The next rest begins anew.
 */
class Life {
public:
    struct Look {
        float x, y;  // From the middle, in radii of the iris. Down and right are positive.
        bool operator==(const Look&) const = default;
    };
    struct Pose {
        Look look{0.0f, 0.0f};
        float upper  = 0.0f;  // The lids: 0 wide open, 1 shut.
        float lower  = 0.0f;
        float glare  = 0.0f;  // How far they are narrowed to the glare, 0..1. The iris is lighter by as much.
        float follow = 0.0f;  // How far the lids have gone down with the look, in radii.
        float white  = 0.0f;  // How much of the eye around the iris is lit, 0..1: nothing before the first blink.
        float press  = 0.0f;  // A shut lid presses the ball flat by this part.
        float near   = 0.0f;  // The ball is this part nearer,
        float tight  = 0.0f;  // and its pattern is drawn together by this part: it has seen you.
        bool operator==(const Pose&) const = default;
    };

    explicit Life(uint32_t seed = feel::LifeSeed) : _random(seed != 0 ? seed : 1) {}

    // Once for a picture. At rest: no change, no turn, no finger, no name, not opening and not leaving. How hard the
    // watch is shaken, 0..1, counts only then.
    void update(float seconds, bool rest, float shaken = 0.0f)
    {
        if (!feel::Alive) return;
        if (!rest) {
            if (!_ending) {
                if (quiet()) return anew();
                leave();
            }
            end(seconds);
            return;
        }
        if (_ending) {
            // It was only a moment: the rest goes on when all is back.
            end(seconds);
            if (_ending) return;
        }
        _shaken = std::clamp(shaken, 0.0f, 1.0f);
        if (!_fight && _shaken >= feel::FightFrom) {
            // At once, also in the middle of a blink or of the glare: the lids fly open and the look jumps.
            _fight = true;
            _won   = false;
            plan();
        } else if (_fight && _shaken < feel::FightUntil) {
            _fight = false;
            _won   = true;  // After the jump that is on its way.
        }
        if (_count == 0) plan();
        _alert = std::max(_alert - seconds, 0.0f);
        _since_stare += seconds;
        for (float left = seconds; left > 0.0f;) {
            const Step& step = _steps[_at];
            const float used = std::min(left, step.time - _done);
            const bool first = _done == 0.0f;
            _done += used;
            left -= used;
            act(step, step.time > 0.0f ? _done / step.time : 1.0f, first);
            if (_done < step.time) break;
            _done = 0.0f;
            _from = _look;
            if (++_at == _count) plan();
        }
        follow(seconds);
    }

    Pose pose() const
    {
        if (_ending) {
            Pose pose  = _left;
            const float part = _end_part, white = _white_part;
            pose.look  = {pose.look.x * part, pose.look.y * part};
            pose.upper *= part, pose.lower *= part, pose.glare *= part, pose.follow *= part;
            pose.press *= part, pose.near *= part, pose.tight *= part;
            pose.white *= white;
            return pose;
        }
        const float shut = std::max(_blink, _dip);
        const float open = _upper.value;
        return {{_look.x + _tiny.x, _look.y + _tiny.y},
                open + (1.0f - open) * shut,
                _lower.value,
                _glare.value,
                _follow.value,
                _white,
                feel::PressMost * shut * shut,
                _near.value,
                _tight.value};
    }
    // Only the pattern can be seen: lids wide open, the look in the middle and night around the iris.
    bool quiet() const
    {
        return pose() == Pose{};
    }
    bool fighting() const
    {
        return _fight;
    }
    // The first blink of this rest has been: the eye is seen as a whole.
    bool awake() const
    {
        return _awake;
    }

    // A point in one of eight directions, every eighth of a turn from the right, clockwise: so much of the way to
    // where the look of a fight ends there.
    static constexpr int Points = 8;
    static Look point(int eighth, float part)
    {
        constexpr float H = 0.70710678f;
        constexpr std::array<Look, Points> Ways = {{{1, 0}, {H, H}, {0, 1}, {-H, H}, {-1, 0}, {-H, -H}, {0, -1}, {H, -H}}};
        const Look way = Ways[eighth];
        return {feel::LookWide * part * way.x, (way.y > 0.0f ? feel::FightDown : feel::FightUp) * part * way.y};
    }
    // How long a jump of the look takes.
    static float jumpTime(Look from, Look to)
    {
        return feel::JumpLeast + feel::JumpEach * std::hypot(to.x - from.x, to.y - from.y);
    }

private:
    enum class Act : uint8_t {
        Wait,   // The look holds its point, and is never quite still.
        Lock,   // It holds it exactly.
        Shut,
        Held,
        Open,
        Jump,
        Away,   // The look wanders to a point, slowly.
        Lids,   // The lids get another pose to go to. No time.
        Wake,   // Behind the shut lids: the eye becomes a whole eye, and the lids will open to their rest. No time.
        See,    // It has seen you, or lets go again. No time.
    };
    // The poses that the lids go to.
    enum class Lid : uint8_t { Calm, Wide, Alert, Bored, Glare };
    struct Step {
        Act act;
        float time;
        Look to;
        Lid lid;
        float pace;
    };
    // A value that goes to where it should be like a weight on a spring that just does not swing.
    struct Soft {
        float value = 0.0f, speed = 0.0f;
        void go(float target, float pace, float seconds)
        {
            const float gone = std::exp(-pace * seconds);
            const float off  = value - target;
            const float push = (speed + pace * off) * seconds;
            value            = target + (off + push) * gone;
            speed            = (speed - pace * push) * gone;
        }
        void set(float target)
        {
            value = target;
            speed = 0.0f;
        }
    };
    static constexpr int MostSteps = 16;

    std::array<Step, MostSteps> _steps{};
    int _count  = 0;
    int _at     = 0;
    float _done = 0.0f;      // Seconds of the step.
    Look _from{0.0f, 0.0f};  // Where the look was when the step began.
    Look _look{0.0f, 0.0f};
    Look _tiny{0.0f, 0.0f};  // What a tiny jump has added to it,
    Look _tiny_to{0.0f, 0.0f};
    float _tiny_in = 0.0f;   // and the seconds until the next one.
    bool _still    = true;   // The look holds its point exactly.
    float _blink   = 0.0f;   // How far a blink has shut the upper lid, 0..1,
    float _dip     = 0.0f;   // and the small one at the start of a far jump.
    float _dip_time = -1.0f;  // Seconds of that, below zero without one.
    Soft _upper, _lower, _glare, _follow, _near, _tight;
    float _upper_to = 0.0f, _lower_to = 0.0f, _glare_to = 0.0f, _lid_pace = feel::LidPace;
    float _near_to = 0.0f, _tight_to = 0.0f, _see_pace = feel::LidPace;
    float _white    = 0.0f;
    bool _awake     = false;
    float _shaken   = 0.0f;
    bool _fight     = false;
    bool _won       = false;  // The fight is over, and its end has not been shown.
    bool _seen      = false;  // The first blink of this rest is planned.
    float _alert    = 0.0f;   // Seconds that it stays more awake.
    float _since_stare = 0.0f;
    int8_t _point   = -1;     // Where the look jumped to last.
    uint8_t _last   = 0;      // What it did last.
    uint32_t _random;
    // A key or a finger: what was left of the pose then, and how much of it is still there.
    bool _ending      = false;
    Pose _left{};
    float _end_part   = 0.0f;
    float _white_part = 0.0f;

    // From where everything is now to rest, at an even speed.
    void leave()
    {
        _left       = pose();
        _ending     = true;
        _end_part   = 1.0f;
        _white_part = 1.0f;
    }
    void end(float seconds)
    {
        if (!_ending) return;
        _end_part   = std::max(_end_part - seconds / feel::QuickEnd, 0.0f);
        _white_part = std::max(_white_part - seconds / feel::WhiteOut, 0.0f);
        if (_end_part > 0.0f || (_white_part > 0.0f && _left.white > 0.0f)) return;
        anew();
    }
    // All is as before the first blink. Only the dice roll on.
    void anew()
    {
        const uint32_t random = _random;
        *this                 = Life(random);
    }

    void act(const Step& step, float part, bool first)
    {
        switch (step.act) {
        case Act::Wait:
            _still = false;
            break;
        case Act::Lock:
            _still = true;
            break;
        case Act::Shut:
            _blink = part * std::sqrt(part);  // It gets faster on its way down.
            break;
        case Act::Held:
            _blink = 1.0f;
            break;
        case Act::Open: {
            const float left = 1.0f - part;
            _blink           = left * left * left;  // Fast at first, soft at the end.
            break;
        }
        case Act::Jump: {
            // Most of the way at the beginning, and no further than the point.
            if (first && step.pace > 0.0f) _dip_time = 0.0f;
            const float gone = 1.0f - (1.0f - part) * (1.0f - part);
            _look            = {_from.x + (step.to.x - _from.x) * gone, _from.y + (step.to.y - _from.y) * gone};
            _still           = true;
            _tiny = _tiny_to = {0.0f, 0.0f};
            if (part >= 1.0f) _look = step.to;
            break;
        }
        case Act::Away: {
            const float gone = part * part * (3.0f - 2.0f * part);  // Softly at both ends.
            _look            = {_from.x + (step.to.x - _from.x) * gone, _from.y + (step.to.y - _from.y) * gone};
            _still           = true;
            _tiny = _tiny_to = {0.0f, 0.0f};
            break;
        }
        case Act::Lids:
            aim(step.lid, step.pace);
            break;
        case Act::Wake:
            // Nobody sees it happen: the lids are shut.
            _awake = true;
            aim(step.lid, feel::LidPace);
            _upper.set(_upper_to), _lower.set(_lower_to), _glare.set(_glare_to);
            break;
        case Act::See:
            _near_to  = step.pace > 0.0f ? feel::StareNear : 0.0f;
            _tight_to = step.pace > 0.0f ? feel::StareTight : 0.0f;
            _see_pace = step.pace > 0.0f ? step.pace : feel::SettlePace;
            break;
        }
    }
    void aim(Lid lid, float pace)
    {
        const bool alert = _alert > 0.0f;
        switch (lid) {
        case Lid::Calm:
            _upper_to = alert ? feel::UpperAlert : feel::UpperRest, _lower_to = alert ? feel::LowerAlert : feel::LowerRest;
            _glare_to = 0.0f;
            break;
        case Lid::Wide:
            _upper_to = feel::UpperWide, _lower_to = feel::LowerWide, _glare_to = 0.0f;
            break;
        case Lid::Alert:
            _upper_to = feel::UpperAlert, _lower_to = feel::LowerAlert, _glare_to = 0.0f;
            break;
        case Lid::Bored:
            _upper_to = feel::UpperBored, _lower_to = feel::LowerBored, _glare_to = 0.0f;
            break;
        case Lid::Glare:
            _upper_to = feel::UpperRest, _lower_to = feel::LowerRest, _glare_to = 1.0f;
            break;
        }
        _lid_pace = pace;
    }
    // The body, after the one who decides.
    void follow(float seconds)
    {
        _upper.go(_upper_to, _lid_pace, seconds);
        _lower.go(_lower_to, _lid_pace, seconds);
        _glare.go(_glare_to, _lid_pace, seconds);
        _near.go(_near_to, _see_pace, seconds);
        _tight.go(_tight_to, _see_pace, seconds);
        // The white comes up as soon as the lids are not shut any more. An eye that fights has no time for a blink:
        // it is lit at once.
        if (_awake && _blink < 1.0f) _white = std::min(_white + seconds / feel::WhiteIn, 1.0f);
        // A blink that something has cut short opens fast.
        const Act now = _steps[_at].act;
        if (now != Act::Shut && now != Act::Held && now != Act::Open && now != Act::Wake) {
            _blink = std::max(_blink - seconds / feel::QuickEnd, 0.0f);
        }
        // The small blink of a far jump. A fight cuts it short, too.
        if (_dip_time >= 0.0f && !_fight) {
            _dip_time += seconds;
            const float part = _dip_time / feel::DipTime;
            _dip             = part >= 1.0f ? 0.0f : feel::BlinkDip * (part < 0.35f ? part / 0.35f : (1.0f - part) / 0.65f);
            if (part >= 1.0f) _dip_time = -1.0f;
        } else {
            _dip_time = -1.0f;
            _dip      = std::max(_dip - seconds / feel::QuickEnd, 0.0f);
        }
        // Tiny jumps around the point that the look holds. Locked, it goes to the point itself.
        if (_still || !_awake) {
            _tiny_in = 0.0f;
            _tiny_to = {0.0f, 0.0f};
        } else {
            if (_tiny_in <= 0.0f) {
                _tiny_in = between(feel::TinyFrom, feel::TinyTo);
            } else if ((_tiny_in -= seconds) <= 0.0f) {
                _tiny_to = {between(-feel::TinyJump, feel::TinyJump), between(-0.5f * feel::TinyJump, 0.5f * feel::TinyJump)};
            }
        }
        const float dx = _tiny_to.x - _tiny.x, dy = _tiny_to.y - _tiny.y;
        const float far = std::hypot(dx, dy), step = seconds * (feel::TinyJump / feel::JumpLeast);
        _tiny = far <= step ? _tiny_to : Look{_tiny.x + dx / far * step, _tiny.y + dy / far * step};
        _follow.go(_look.y + _tiny.y, feel::FollowPace, seconds);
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
    void add(Act act, float time, Look to = {0.0f, 0.0f}, Lid lid = Lid::Calm, float pace = 0.0f)
    {
        if (_count < MostSteps) _steps[_count++] = {act, time, to, lid, pace};
    }
    void lids(Lid lid, float pace)
    {
        add(Act::Lids, 0.0f, {}, lid, pace);
    }
    // Behind the shut lids of a blink they can become what they like.
    void blink(Lid behind = Lid::Calm)
    {
        add(Act::Shut, feel::LidShut);
        add(Act::Wake, 0.0f, {}, behind);
        add(Act::Held, feel::LidHeld);
        add(Act::Open, feel::LidOpen);
    }
    // A jump of the look. A far one may shut the lid for a moment, if the eye is calm.
    Look jump(Look from, Look to, bool calm = true)
    {
        const bool dip = calm && std::hypot(to.x - from.x, to.y - from.y) >= feel::BlinkJump && (next() & 1);
        add(Act::Jump, jumpTime(from, to), to, Lid::Calm, dip ? 1.0f : 0.0f);
        return to;
    }
    // Another point than the last one.
    Look other(float part)
    {
        _point = int8_t(_point < 0 ? next() % Points : (_point + 1 + next() % (Points - 1)) % Points);
        return point(_point, part);
    }
    // A point at one side, a little above or below the middle.
    Look aside(int side, float part)
    {
        const Look to = point(side > 0 ? 0 : Points / 2, part);
        return {to.x, between(-0.5f * feel::LookUp, 0.5f * feel::LookDown) * part};
    }

    // What the eye does next.
    void plan()
    {
        _count = _at = 0;
        _done        = 0.0f;
        _from        = _look;
        if (_fight) {
            // One jump and its stop. Harder shaking: further and shorter. An eye that was only a pattern has no time
            // for its blink: it is lit at once, and its lids come into sight from wide open.
            _awake = true;
            lids(Lid::Alert, feel::SnapPace);
            add(Act::See, 0.0f);
            const float far = feel::FightNear + (1.0f - feel::FightNear) * _shaken;
            jump(_look, other(far * between(0.85f, 1.0f)), false);
            add(Act::Lock, (feel::LockTo + (feel::LockFrom - feel::LockTo) * _shaken) * between(0.8f, 1.2f));
            _seen = true;
            return;
        }
        if (_won) {
            // One or two last jumps, back to the middle: it has found you. The glare, and a blink that ends it.
            _won      = false;
            Look from = _look;
            for (int last = 1 + int(next() & 1); last > 0; --last) {
                from = jump(from, other(feel::FightNear), false);
                add(Act::Lock, between(feel::LockFrom, feel::LockTo));
            }
            jump(from, {0.0f, 0.0f}, false);
            add(Act::Lock, 0.12f);
            lids(Lid::Glare, feel::GlarePace);
            add(Act::Lock, 0.6f + between(feel::GlareFrom, feel::GlareTo));
            _alert = feel::AlertTime + 4.0f;
            blink();
            _last = 0;
            return;
        }
        if (!_seen) {
            // The first time after a rest has begun: until the blink it is only a pattern.
            _seen = true;
            add(Act::Lock, between(feel::FirstFrom, feel::FirstTo));
            blink();
            add(Act::Wait, between(feel::PauseFrom, feel::PauseTo));
            glance(true);
            _last = 1;
            return;
        }
        // Not the same twice, apart from resting on you; and the stare is rare.
        const bool awake = _alert > 0.0f;
        uint8_t what     = 0;
        const uint32_t dice = next() % 100;
        if (dice < 30) what = 1;                                              // A glance.
        else if (dice < 45 && !awake) what = 2;                               // It loses interest.
        else if (dice < 60 && _since_stare >= feel::StareEvery) what = 3;     // The stare.
        if (what == _last) what = 0;
        _last = what;
        switch (what) {
        case 1:
            glance(next() % 3 == 0);
            add(Act::Wait, between(0.4f, 1.0f) * (awake ? 0.6f : 1.0f));
            break;
        case 2: {
            const int side = next() & 1 ? 1 : -1;
            const Look to  = {side * feel::LookWide * between(0.35f, 0.6f), feel::LookDown * between(0.3f, 0.7f)};
            lids(Lid::Bored, feel::SettlePace);
            add(Act::Away, between(feel::AwayFrom, feel::AwayTo), to);
            add(Act::Wait, between(feel::AwayHeldFrom, feel::AwayHeldTo));
            lids(Lid::Calm, feel::LidPace);
            jump(to, {0.0f, 0.0f});
            add(Act::Wait, between(0.5f, 1.2f));
            break;
        }
        case 3:
            _since_stare = 0.0f;
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
            add(Act::Lock, 0.10f);
            lids(Lid::Wide, feel::SnapPace);
            add(Act::See, 0.0f, {}, Lid::Wide, feel::SnapPace);
            add(Act::Lock, between(feel::StareFrom, feel::StareTo));
            lids(Lid::Calm, feel::SettlePace);
            add(Act::See, 0.0f);
            add(Act::Wait, between(0.6f, 1.0f));
            blink();
            break;
        default:
            add(Act::Wait, between(feel::HoldFrom, feel::HoldTo) * (awake ? 0.6f : 1.0f));
            blink();
            if (next() % feel::TwiceOf == 0) {
                add(Act::Lock, 0.07f);
                blink();
            }
            break;
        }
    }
    // A calm glance: to one side, or to one and then to the other, and back.
    void glance(bool both)
    {
        const int side = next() & 1 ? 1 : -1;
        Look from      = _look;
        from           = jump(from, aside(side, between(feel::SideFrom, feel::SideTo)));
        add(Act::Wait, between(feel::SideLockFrom, feel::SideLockTo));
        if (both) {
            from = jump(from, aside(-side, between(feel::SideFrom, feel::SideTo)));
            add(Act::Wait, between(feel::SideLockFrom, feel::SideLockTo));
        }
        jump(from, {0.0f, 0.0f});
    }
};

}  // namespace eyes
