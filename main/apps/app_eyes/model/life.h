/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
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
 * The power: now and then, and at once when it is asked for, the eye uses it. It stares, and then one thing shows
 * it, not the same as the last time: its pattern turns by itself, once around, or it is seen twice for a moment; now
 * and then the one follows the other. The rings of the last eyes draw together and are pushed out. What that costs
 * is seen in the lids, and depends on what kind of eye it is (feel::Powers). No two times are the same: the dice say
 * what comes before the stare, how far the lids open and how long they hold, which way and how fast the pattern
 * turns, and how it ends.
 *
 * It takes the time and how hard the watch is shaken, and gives a pose. It knows nothing of the screen or the
 * sensor, and all its times and points come from a seed. A key or a finger ends everything within feel::QuickEnd,
 * from where it is and without a jump; the white goes out with it. The next rest begins anew.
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
        float split  = 0.0f;  // The pattern is seen twice, so many radians apart: an afterimage of its power.
        bool operator==(const Pose&) const = default;
    };

    explicit Life(uint32_t seed = feel::LifeSeed) : _random(seed != 0 ? seed : 1) {}

    // What kind of eye it is: that says what its power costs it, and what is seen of it. A pattern of nothing but
    // rings shows no turn.
    void be(Level level, bool turns)
    {
        _level = level;
        _turns = turns;
    }
    // It is asked for its power, and uses it as soon as it is at rest. Not while it does so already, nor sooner than
    // feel::CastAgain after that, nor in a fight: false then, and nothing happens.
    bool cast()
    {
        if (!feel::Alive || _fight || casting() || _since_cast < feel::CastAgain) return false;
        _asked = true;
        return true;
    }

    // Once for a picture. At rest: no change, no turn, no finger, no name, not opening and not leaving. How hard the
    // watch is shaken, 0..1, counts only then.
    void update(float seconds, bool rest, float shaken = 0.0f)
    {
        if (!feel::Alive) return;
        _turned = 0.0f;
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
        if (_count == 0 || _asked) plan();
        _alert = std::max(_alert - seconds, 0.0f);
        _since_stare += seconds;
        _since_cast += seconds;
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
            const float part = _end_part;
            pose.look  = {pose.look.x * part, pose.look.y * part};
            pose.press *= part, pose.near *= part, pose.tight *= part, pose.split *= part;
            pose.white *= part;
            // The lids let go slowly at first: the white goes out where it stands, and is gone when they are open.
            const float held = part * (2.0f - part);
            pose.upper *= held, pose.lower *= held, pose.glare *= held, pose.follow *= held;
            return pose;
        }
        // Never beyond wide open, not by the hair's breadth that a lid may swing over when it is told to go on more
        // slowly.
        const float shut = std::max(_blink, _dip);
        const float open = std::max(_upper.value, 0.0f);
        return {{_look.x + _tiny.x, _look.y + _tiny.y},
                open + (1.0f - open) * shut,
                std::max(_lower.value, 0.0f),
                _glare.value,
                _follow.value,
                _white,
                feel::PressMost * shut * shut,
                _near.value,
                _tight.value,
                _split.value};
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
    // It uses its power: from the stare until the pattern has come to rest again, the last of its way included, and
    // is one again.
    bool casting() const
    {
        return _casting || _turn_time >= 0.0f || _turned != 0.0f || _split_to != 0.0f || _split.value != 0.0f;
    }
    // The angle that the pattern has turned by itself in the last update, in radians, clockwise.
    float turned() const
    {
        return _turned;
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
        See,    // It has seen you, or lets go again: the ball comes nearer and its pattern draws together. No time.
        Turn,   // The pattern is pushed, and turns by itself from now on. No time.
        Split,  // The pattern is seen twice, or goes together again. No time.
    };
    // The poses that the lids go to. The last two are those of the power, and depend on the eye.
    enum class Lid : uint8_t { Calm, Wide, Alert, Bored, Glare, Stare, Strain };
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
    static constexpr int MostSteps = 20;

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
    Soft _upper, _lower, _glare, _follow, _near, _tight, _split;
    float _upper_to = 0.0f, _lower_to = 0.0f, _glare_to = 0.0f, _lid_pace = feel::LidPace;
    float _near_to = 0.0f, _tight_to = 0.0f, _see_pace = feel::LidPace;
    float _split_to = 0.0f, _split_pace = feel::LidPace;
    float _white    = 0.0f;
    bool _awake     = false;
    float _shaken   = 0.0f;
    bool _fight     = false;
    bool _won       = false;  // The fight is over, and its end has not been shown.
    bool _seen      = false;  // The first blink of this rest is planned.
    float _alert    = 0.0f;   // Seconds that it stays more awake.
    float _since_stare = 0.0f;
    // The power.
    Level _level     = Level::Tomoe;
    bool _turns      = true;
    bool _asked      = false;  // For it, and it has not begun.
    uint8_t _shown   = 0;      // What showed it the last time: 0 nothing yet, 1 the turn, 2 the afterimage.
    float _open      = 1.0f;   // This time the lids open so much of what the eye opens them at most,
    float _narrow    = 0.0f;   // or narrow so far on the way to the glare.
    bool _casting    = false;
    float _since_cast = feel::CastEvery;
    float _turn_time = -1.0f;  // Seconds that the pattern turns by itself already, below zero if it does not.
    float _turn_pace = 0.0f;
    float _turn_all  = 0.0f;   // The whole angle of that turn,
    float _turn_gone = 0.0f;   // and the part of it that is done.
    float _turned    = 0.0f;
    int8_t _point   = -1;     // Where the look jumped to last.
    uint8_t _last   = 0;      // What it did last.
    uint32_t _random;
    // A key or a finger: what was left of the pose then, and how much of it is still there.
    bool _ending      = false;
    Pose _left{};
    float _end_part   = 0.0f;

    // From where everything is now to rest, at an even speed.
    void leave()
    {
        _left       = pose();
        _ending     = true;
        _end_part   = 1.0f;
    }
    void end(float seconds)
    {
        if (!_ending) return;
        _end_part = std::max(_end_part - seconds / feel::QuickEnd, 0.0f);
        if (_end_part > 0.0f) return;
        anew();
    }
    // All is as before the first blink. Only the dice roll on, and it is the same eye, which may be asked for its
    // power.
    void anew()
    {
        Life fresh(_random);
        fresh._level = _level, fresh._turns = _turns, fresh._asked = _asked, fresh._shown = _shown;
        *this = fresh;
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
        // A blink goes as far as its step says: all the way, or only a part of it.
        case Act::Shut:
            _blink = step.to.x * part * std::sqrt(part);  // It gets faster on its way down.
            break;
        case Act::Held:
            _blink = step.to.x;
            break;
        case Act::Open: {
            const float left = 1.0f - part;
            _blink           = step.to.x * left * left * left;  // Fast at first, soft at the end.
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
            _near_to  = step.to.x;
            _tight_to = step.to.y;
            _see_pace = step.pace > 0.0f ? step.pace : feel::SettlePace;
            break;
        case Act::Split:
            _split_to   = step.to.x;
            _split_pace = step.pace;
            break;
        case Act::Turn:
            // What is left of a turn before it is done at once: a hair's breadth.
            if (_turn_time >= 0.0f) _turned += _turn_all * (1.0f - _turn_gone);
            _turn_time = _turn_gone = 0.0f;
            _turn_all  = step.to.x;
            _turn_pace = step.pace;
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
        case Lid::Stare:
        case Lid::Strain: {
            // Open as far as this eye needs it for its power, from where the lids rest now. While it works the lower
            // lid is tense: it comes back up.
            const feel::Power& power = feel::Powers[int(_level)];
            const float left         = 1.0f - power.open * _open;
            const float upper = alert ? feel::UpperAlert : feel::UpperRest, lower = alert ? feel::LowerAlert : feel::LowerRest;
            _upper_to = feel::UpperWide + (upper - feel::UpperWide) * left;
            _lower_to = feel::LowerWide + (lower - feel::LowerWide) * left;
            if (lid == Lid::Strain) _lower_to += (lower - _lower_to) * power.strain;
            _glare_to = _narrow;  // Or they narrow instead.
            break;
        }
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
        // The two images go together softly, and are one again when nobody could tell them apart.
        _split.go(_split_to, _split_pace, seconds);
        if (_split_to == 0.0f && _split.value < feel::SplitGone) _split.set(0.0f);
        if (_split.value != 0.0f) _since_cast = 0.0f;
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
        // The pattern, pushed once, turns like a weight that comes to rest by itself: fastest early, slower and slower
        // after that, and then it lies exactly a whole turn further on.
        if (_turn_time >= 0.0f) {
            constexpr float Whole = 0.99698084f;  // Of the way, when feel::TurnEnd is reached.
            _since_cast = 0.0f;
            _turn_time += seconds;
            const float x    = _turn_time * _turn_pace;
            const bool over  = x >= feel::TurnEnd;
            const float gone = over ? 1.0f : (1.0f - (1.0f + x) * std::exp(-x)) * (1.0f / Whole);
            _turned += _turn_all * (gone - _turn_gone);
            _turn_gone = gone;
            if (over) _turn_time = -1.0f;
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
    void add(Act act, float time, Look to = {0.0f, 0.0f}, Lid lid = Lid::Calm, float pace = 0.0f)
    {
        if (_count < MostSteps) _steps[_count++] = {act, time, to, lid, pace};
    }
    void lids(Lid lid, float pace)
    {
        add(Act::Lids, 0.0f, {}, lid, pace);
    }
    // A blink. Behind the shut lids they can become what they like. The plain one is always the same. The others
    // take a little more or less time, and now and then one is quick, or slow and heavy; one that may be a half one
    // is that now and then: the lid comes down a part of the way, and nothing can change behind it.
    enum class Blink : uint8_t { Plain, Whole, Any };
    void blink(Lid behind = Lid::Calm, Blink kind = Blink::Whole)
    {
        float time = 1.0f, depth = 1.0f;
        if (kind != Blink::Plain) {
            const uint32_t dice = next() % 100;
            time = dice < feel::QuickOf                  ? between(feel::QuickFrom, feel::QuickTo)
                   : dice < feel::QuickOf + feel::SlowOf ? between(feel::SlowFrom, feel::SlowTo)
                                                         : between(1.0f - feel::BlinkVaries, 1.0f + feel::BlinkVaries);
            if (kind == Blink::Any && dice >= 100 - feel::HalfOf) depth = between(feel::HalfFrom, feel::HalfTo);
        }
        add(Act::Shut, feel::LidShut * time, {depth, 0.0f});
        if (depth == 1.0f) add(Act::Wake, 0.0f, {}, behind);
        add(Act::Held, feel::LidHeld * time, {depth, 0.0f});
        add(Act::Open, feel::LidOpen * time, {depth, 0.0f});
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
        // The power is used, or something has cut it short. A pattern that turns comes to rest by itself.
        const bool spent = _casting;
        if (_casting) _casting = false, _since_cast = 0.0f;
        if (_split_to != 0.0f) _split_to = 0.0f, _split_pace = feel::LidPace;  // And one that is seen twice is one again.
        if (_fight) {
            _asked = false;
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
        if (_asked) {
            _asked = false;
            return power(true);
        }
        if (spent) {
            // The lids come back slowly. An eye that it has cost much is mostly tired first: they sink. Mostly a
            // blink ends it, a tired eye may need two, and one that is not tired may do without.
            const uint32_t dice = next();
            const bool tired    = feel::Powers[int(_level)].tires && dice % 3 != 0;
            lids(tired ? Lid::Bored : Lid::Calm, feel::SettlePace);
            add(Act::See, 0.0f);
            // The look stays locked for as long as the pattern runs out, or is still seen twice.
            if (_turn_time >= 0.0f) add(Act::Lock, std::max(feel::TurnEnd / _turn_pace - _turn_time, 0.0f));
            if (_split.value != 0.0f) add(Act::Lock, feel::MergeLeft / _split_pace);
            add(Act::Wait, between(0.4f, 0.9f) * (tired ? 1.5f : 1.0f));
            if (tired || (dice >> 8) % 3 != 0) blink();
            if (tired && (dice >> 16) % 3 == 0) {
                add(Act::Lock, 0.07f);
                blink();
            }
            _last = 3;
            return;
        }
        if (!_seen) {
            // The first time after a rest has begun: until the blink it is only a pattern.
            _seen = true;
            add(Act::Lock, between(feel::FirstFrom, feel::FirstTo));
            blink(Lid::Calm, Blink::Plain);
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
            // Now and then the stare is the beginning of the power.
            if (_since_cast >= feel::CastEvery && next() % feel::CastOf == 0) return power(false);
            if (_look.x != 0.0f || _look.y != 0.0f) jump(_look, {0.0f, 0.0f}, false);
            add(Act::Lock, 0.10f);
            lids(Lid::Wide, feel::SnapPace);
            add(Act::See, 0.0f, {feel::StareNear, feel::StareTight}, Lid::Wide, feel::SnapPace);
            add(Act::Lock, between(feel::StareFrom, feel::StareTo));
            lids(Lid::Calm, feel::SettlePace);
            add(Act::See, 0.0f);
            add(Act::Wait, between(0.6f, 1.0f));
            blink();
            break;
        default: {
            // It rests on you, mostly for a few seconds: now and then only for a moment, or for a long time.
            const uint32_t dice = next() % 100;
            const bool brief = dice < feel::BriefOf, lasting = !brief && dice < feel::BriefOf + feel::LongOf;
            const float hold = brief     ? between(feel::BriefFrom, feel::HoldFrom)
                               : lasting ? between(feel::HoldTo, feel::LongTo)
                                         : between(feel::HoldFrom, feel::HoldTo);
            add(Act::Wait, hold * (awake ? 0.6f : 1.0f));
            blink(Lid::Calm, Blink::Any);
            if (next() % (lasting ? feel::LongTwiceOf : feel::TwiceOf) == 0) {
                add(Act::Lock, 0.07f);
                blink();
            }
            break;
        }
        }
    }
    // The power: the stare, and then what shows it. Asked for, it begins at once.
    void power(bool at_once)
    {
        const feel::Power& power = feel::Powers[int(_level)];
        const bool whole         = _awake;
        _casting     = true;
        _since_stare = 0.0f;
        // How it looks at you for it: mostly its lids hardly move, or they narrow, the more, the more the power costs
        // the eye. Only now and then they open, a little or all the way that its kind opens them.
        const uint32_t face = next() % 100;
        const bool opens = face < feel::OpenOf, still = !opens && face < feel::OpenOf + feel::StillOf;
        _open   = opens ? between(feel::OpenLeast, 1.0f) : still ? between(0.0f, feel::StillMost) : 0.0f;
        _narrow = opens || still ? 0.0f
                                 : between(feel::NarrowLeast, 1.0f) *
                                       (feel::NarrowStrong + (feel::NarrowWeak - feel::NarrowStrong) * power.open);
        // An eye that was only a pattern is lit at once, as in a fight: its lids come into sight from wide open.
        _awake = _seen = true;
        // What comes before the stare: nothing, a blink that opens into it, or the look goes aside for a moment
        // first. A blink would give away an eye that was only a pattern.
        const uint32_t before = whole ? next() % 4 : 0;
        Look from             = _look;
        if (before == 3) {
            from = jump(from, aside(next() & 1 ? 1 : -1, between(0.3f, 0.55f)), false);
            add(Act::Lock, between(0.12f, 0.25f));
        }
        if (from.x != 0.0f || from.y != 0.0f) jump(from, {0.0f, 0.0f}, false);
        if (before == 2) {
            blink(Lid::Stare, Blink::Plain);
        } else {
            if (!at_once || before == 3) add(Act::Lock, before == 3 ? 0.06f : 0.10f);
            lids(Lid::Stare, feel::SnapPace);
        }
        add(Act::See, 0.0f, {feel::StareNear, feel::StareTight}, Lid::Stare, feel::SnapPace);
        add(Act::Lock, between(feel::CastHoldFrom, feel::CastHoldTo) * (still ? feel::StillHold : 1.0f));
        // One thing shows the power, and not the same as the last time; now and then the other follows it. The last
        // eyes always turn what turns in them.
        const bool rings = _level == Level::Rinnegan;
        bool both        = false;
        if (_turns) {
            _shown = rings ? 1 : _shown == 0 ? uint8_t(1 + (next() & 1)) : uint8_t(3 - _shown);
            both   = !rings && next() % feel::BothOf == 0;
            lids(Lid::Strain, feel::LidPace);
        }
        // Mostly the heads of the tomoe lead, and the pace is never quite the same.
        const float pace = power.pace * between(1.0f - feel::PaceVaries, 1.0f + feel::PaceVaries);
        const auto turn  = [&] {
            add(Act::Turn, 0.0f, {next() % feel::BackwardOf == 0 ? -feel::CastTurn : feel::CastTurn, 0.0f}, Lid::Strain, pace);
        };
        if (_turns && _shown == 2) {
            // An afterimage parts from the pattern to both sides, fast, and the two go together again slowly: the
            // more slowly the stronger the eye is.
            add(Act::Split, 0.0f, {feel::SplitFar * between(0.8f, 1.15f), 0.0f}, Lid::Strain, feel::SplitPace);
            add(Act::Lock, between(feel::SplitHeldFrom, feel::SplitHeldTo));
            add(Act::Split, 0.0f, {0.0f, 0.0f}, Lid::Strain, feel::MergePace * pace);
            add(Act::Lock, (both ? feel::MergeDone : feel::MergeHeld) / (feel::MergePace * pace));
            if (both) turn();
        } else if (_turns) {
            turn();
        }
        if (rings) {
            // The last eyes are rings from corner to corner, and their lids hardly move: a turn alone, of the little
            // that turns in them, would not be seen. The rings around the pupil draw together slowly, like a breath
            // that is taken. Then all of them are pushed out at once, as far as the corners, and come back.
            add(Act::See, 0.0f, {feel::StareNear, feel::GatherTight}, Lid::Stare, feel::GatherPace);
            add(Act::Lock, feel::GatherTime * between(0.8f, 1.15f));
            add(Act::See, 0.0f, {feel::PushNear * between(0.75f, 1.0f), feel::StareTight}, Lid::Stare, feel::PushPace);
            add(Act::Lock, feel::PushHeld);
            add(Act::See, 0.0f, {feel::StareNear, feel::StareTight}, Lid::Stare, feel::SettlePace);
            add(Act::Lock, feel::PushTime);
        } else if (_shown == 1 || both) {
            // The lids let go while the pattern runs out, or while the last of the two images closes. An afterimage
            // waits until the pattern lies still.
            add(Act::Lock, (_shown == 1 && both ? feel::TurnEnd : feel::TurnHeld) / pace);
            if (_shown == 1 && both) {
                add(Act::Split, 0.0f, {feel::SplitFar * between(0.8f, 1.15f), 0.0f}, Lid::Strain, feel::SplitPace);
                add(Act::Lock, between(feel::SplitHeldFrom, feel::SplitHeldTo));
                add(Act::Split, 0.0f, {0.0f, 0.0f}, Lid::Strain, feel::MergePace * pace);
                add(Act::Lock, feel::MergeHeld / (feel::MergePace * pace));
            }
        }
        _last = 3;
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
