/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "circle_finder.h"
#include "feel.h"
#include "finger_speed.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>

namespace eyes {

// How the disc of a Turntable stands, and how it should.
struct Standing {
    int ways   = 0;     // Upright in so many positions, evenly around, one of them at 0. None: the disc is free.
    float pace = 1.0f;  // Of the way back, per second.
    float off  = 0.0f;  // The angle of the disc now, clockwise.
};

/**
 * @brief The finger on the glass: a tap, or a hand on a turntable that has its middle in the middle of the screen.
 *
 * The finger grips the disc where it touches it, and that place stays under it. Let go, the disc runs on with the speed
 * that it had, and slows down to a stop. A finger on a running disc stops it at once.
 *
 * A finger that clearly goes round in a small circle beside the middle would only rock the disc to and fro. Then the
 * disc turns as the finger does around its circle. It passes smoothly from the one to the other.
 *
 * A disc may have positions in which it stands upright (Standing). Then it does not stay where the finger or the run
 * leaves it: when it has become slow, it is taken over with the speed that it has, and swings to the upright position
 * that lies nearest to where it was going. Under the finger it is the same disc.
 */
class Turntable {
public:
    static constexpr float CatchTime = 0.03f;  // Seconds to catch up with the finger after the first few pixels.

    static constexpr int ShakePx           = 3;    // A resting finger moves so far by itself.
    static constexpr int TapPx             = 12;   // A tap may move so far, and last so long.
    static constexpr uint32_t TapMs        = 450;
    static constexpr uint32_t MeanMs       = 90;   // The speed of the finger is that of its last way in this time.
    static constexpr uint32_t LastMs       = 70;   // The same for a flick, which gets faster until the end.
    static constexpr uint32_t NowMs        = 45;   // And for the lead, which must follow at once.
    static constexpr uint32_t RestMs       = 28;   // A finger in the same place for so long rests. The panel often
                                                   // reports a place twice, although the finger moves.
    static constexpr uint32_t FlickMs      = 400;  // A longer touch takes the speed out of the disc for good.
    static constexpr uint32_t LostMs       = 60;   // The panel loses a finger for a moment: it is still the same one.
    static constexpr int LostPx            = 60;   // It cannot have gone further in that time.
    static constexpr float MiddlePx        = 60;   // Nearer to the middle the disc turns less than the angle.
    static constexpr float SureTime        = 0.12f;  // Seconds from the one way of following to the other, at least.
    static constexpr int Middle            = 233;

    explicit Turntable(bool grip = feel::Grip) : _grip(grip) {}

    // For every sample of the panel, and once for a frame without one. True for a tap, as soon as it is sure that the
    // finger has lifted: LostMs later.
    bool touch(bool down, int x, int y, uint32_t now)
    {
        _now           = now;
        const bool tap = _lifted && now - _up_time >= LostMs;
        if (tap) {
            // The little that the disc went with it goes back.
            _behind   = _follows ? _behind - _way - _lead : 0.0f;
            _lead     = 0.0f;
            _catching = true;
            _lifted   = false;
        }
        if (!down) {
            _ready = true;
            if (!_down) return tap;
            _down    = false;
            _up_time = now;
            release(now);
            return tap;
        }
        if (!_ready) return tap;
        if (_down) {
            follow(x, y, now);
        } else if (_lifted && std::abs(x - _x) < LostPx && std::abs(y - _y) < LostPx) {
            // It goes on as if it had never been away, and may still be a tap.
            _down   = true;
            _lifted = false;
            follow(x, y, now);
        } else if (_known && now - _up_time < LostMs) {
            // The run in between stands for the way that was not seen.
            _down   = true;
            _x      = x;
            _y      = y;
            _speed  = 0.0f;
            _tapped = true;
            _lifted = false;
            _finger.clear();
            sample(now);
        } else {
            begin(x, y, now);
        }
        return tap;
    }

    // Whether the hand turns the disc. If not, it still tells a tap from a hand, and where the finger is.
    void turns(bool may)
    {
        _fixed = !may;
        if (_fixed) _follows = _catching = false, _behind = _lead = 0.0f;
    }
    // A finger is on the glass. One that the panel loses for a moment still is.
    bool touched() const
    {
        return _ready && (_down || (_known && _now - _up_time < LostMs));
    }
    // And it is no tap any more.
    bool held() const
    {
        return _ready && _down && !mayTap();
    }
    // Where it was seen last, from the middle, in parts of the way to the rim.
    std::array<float, 2> place() const
    {
        return {float(_x - Middle) / Middle, float(_y - Middle) / Middle};
    }
    // A finger that is on the glass now does nothing until it lifts.
    void ignore()
    {
        _ready = _down = _known = _lifted = false;
        _behind = _lead = 0.0f;
    }

    // The angle that the disc turns in this time, clockwise.
    float advance(float seconds, const Standing& stands = {})
    {
        const bool free    = _fixed || (!_down && !_lifted && _behind == 0.0f && _now - _up_time >= LostMs);
        const bool swings  = stands.ways > 0 && free && (_swings || std::fabs(_speed) <= feel::UprightCatch);
        const float turned = swings ? swing(seconds, stands) : run(seconds);
        if (!swings) _swings = false;
        // What a tap has moved the disc by goes back by itself, and is not aslant.
        _aslant = stands.ways > 0 && std::fabs(aside(stands, turned + _behind)) > Upright;
        return turned;
    }

    // Of the disc, or of the finger that holds it. Clockwise is positive.
    float speed() const
    {
        return _down ? (_follows ? limited(_finger.mean(MeanMs)) : 0.0f) : _speed;
    }
    bool still() const
    {
        return _speed == 0.0f && _behind == 0.0f && !((_down || _lifted) && _follows) && !_aslant;
    }
    // No finger is on the glass, nor may one come back, and nothing moves.
    bool free() const
    {
        return _ready && !_down && !_lifted && still();
    }
    // The finger that is there, or that has just lifted, may still be only a tap: touch() will tell.
    bool mayTap() const
    {
        return _lifted || (_down && !_tapped && _now - _down_time <= TapMs);
    }
    // No hand turns the disc or holds it, and it neither runs nor has a way back to go. A finger that may still be only
    // a tap is no hand, and the little that the disc went with it does not count. On a disc that no hand turns, none
    // is.
    bool quiet() const
    {
        if (_fixed) return _speed == 0.0f && !_aslant;
        return _ready && (mayTap() || (!_down && _speed == 0.0f && !_aslant));
    }
    // Something else goes on with the speed of the disc, and with where it stands.
    void stop()
    {
        _speed = _carried = 0.0f;
        _swings = _aslant = false;
    }
    // How much the disc follows a circle beside the middle, 0..1.
    float circling() const
    {
        return _sure;
    }

private:
    static constexpr float FastSpeed = 2.0f;   // Below this the finger is easy to follow, and noise would be seen.
    static constexpr float SlowShare = 0.25f;  // Of the way to a finger that hardly moves, for each picture.
    static constexpr float MostLead  = 0.45f;
    static constexpr float LeadTime  = 0.05f;
    static constexpr float FirstTop  = 28.0f;  // Without Grip.
    static constexpr float Upright   = 0.002f;  // This near the disc stands: half a pixel at the rim.
    static constexpr float SwingStep = 0.004f;  // Seconds, at most: the swing is counted in steps.

    bool _grip;
    bool _fixed    = false;  // No hand turns it.
    bool _ready    = false;  // A finger that is there when the app opens must be lifted first.
    bool _down     = false;
    bool _known    = false;  // The last finger was a real one.
    bool _tapped   = false;  // This touch cannot be a tap any more.
    bool _lifted   = false;  // It was one, if the finger does not come back.
    bool _follows  = false;  // The disc goes with the finger.
    bool _catching = false;
    bool _swings   = false;  // It is on its way back to where it stands upright.
    bool _aslant   = false;  // It does not stand as it should.
    int _x = 0, _y = 0, _first_x = 0, _first_y = 0;
    uint32_t _down_time = 0, _up_time = 0, _moved_time = 0, _sure_time = 0;
    uint32_t _now = 0;  // Of the last report.
    float _way     = 0.0f;  // The angle of the finger since it came.
    float _behind  = 0.0f;  // Of it, what the disc has not done yet.
    float _lead    = 0.0f;  // The disc is so far ahead of the finger.
    float _speed   = 0.0f;  // Of the free disc.
    float _carried = 0.0f;  // That it had when the finger came.
    float _sure    = 0.0f;
    // Of the way back:
    float _beyond  = 0.0f;  // the disc is so far clockwise from its end,
    float _pace    = 0.0f;
    float _damping = 0.0f;
    float _swung   = 0.0f;  // and it has lasted for so many seconds.
    FingerSpeed _finger;
    CircleFinder _finder;
    CircleFinder::Circle _circle;

    // How far the disc is clockwise from the upright position nearest to it, turned on by an angle.
    static float aside(const Standing& stands, float on)
    {
        return std::remainder(stands.off + on, 2.0f * 3.14159265f / float(stands.ways));
    }

    // One picture of the way back. The friction of the run goes out while the pull comes in, so nothing is felt of the
    // moment at which it begins.
    float swing(float seconds, const Standing& stands)
    {
        if (!_swings) {
            if (_speed == 0.0f && std::fabs(aside(stands, 0.0f)) <= Upright) return -aside(stands, 0.0f);
            const float bounce = std::log(feel::UprightBounce);
            _damping           = -bounce / std::sqrt(9.8696044f + bounce * bounce);
            // Where the speed that it has would bring it, if the pull only held it back.
            const float ahead = _speed * (0.5f * feel::UprightEase + 0.5f / (_damping * stands.pace));
            _beyond           = aside(stands, ahead) - ahead;
            _pace             = stands.pace / std::sqrt(std::max(std::fabs(_beyond) / feel::UprightFar, 1.0f));
            _swung            = 0.0f;
            _swings           = true;
        }
        float turned     = 0.0f;
        const int steps  = int(std::ceil(seconds / SwingStep));
        const float step = steps > 0 ? seconds / steps : 0.0f;
        for (int i = 0; i < steps; ++i) {
            _swung += step;
            const float part = feel::UprightEase > 0.0f ? std::min(_swung / feel::UprightEase, 1.0f) : 1.0f;
            const float pull = part * part * (3.0f - 2.0f * part);
            const float rubs = (1.0f - pull) * (std::fabs(_speed) / feel::RunTime + feel::Drag) * step;
            _speed -= std::copysign(std::min(rubs, std::fabs(_speed)), _speed);
            _speed -= pull * (_pace * _pace * _beyond + 2.0f * _damping * _pace * _speed) * step;
            _beyond += _speed * step;
            turned += _speed * step;
            if (part < 1.0f || std::fabs(_beyond) > Upright || std::fabs(_speed) > 10.0f * Upright) continue;
            // It is there: exactly, whatever the sums have lost on the way.
            _speed  = 0.0f;
            _swings = false;
            return -aside(stands, 0.0f);
        }
        return turned;
    }

    // One picture under the finger, or of the run after it.
    float run(float seconds)
    {
        // What the finger is ahead closes fast, but not in one step.
        float turned = _behind;
        float speed  = 0.0f, fast = 1.0f;
        if (_grip && _down && _follows) {
            speed = _finger.mean(NowMs);
            fast  = std::min(std::fabs(speed) / FastSpeed, 1.0f);
        }
        if (_catching || fast < 1.0f) {
            // A slow finger on a panel that is never quite still would make the disc tremble.
            const float share = _catching ? 1.0f - std::exp(-seconds / CatchTime) : 1.0f;
            turned *= std::min(share, SlowShare + (1.0f - SlowShare) * fast);
            if (std::fabs(_behind - turned) < 0.002f) turned = _behind, _catching = false;
        }
        if ((_down || _lifted) && !_follows) turned = 0.0f;
        _behind -= turned;

        if (_down && _follows && _grip) {
            // The finger moves on until the picture is seen. Its speed over a longer time is even; the last moment
            // counts when it slows down, so that the disc does not run past a finger that stops.
            const float even = _finger.mean(MeanMs);
            const float calm =
                speed * even > 0.0f ? std::copysign(std::min(std::fabs(speed) * 1.2f, std::fabs(even)), speed) : 0.0f;
            const float lead = std::clamp(calm * feel::Lead, -MostLead, MostLead) * fast;
            const bool more  = std::fabs(lead) > std::fabs(_lead);
            const float step = (lead - _lead) * (more ? 1.0f - std::exp(-seconds / LeadTime) : 1.0f);
            turned += step;
            _lead += step;
        }
        if (!_down && _speed != 0.0f) {
            // Both kinds of friction, exact for a step of any length, so that the way does not depend on the frames.
            const float before = std::fabs(_speed);
            const float limit  = feel::Drag * feel::RunTime;
            const float end    = feel::RunTime * std::log((before + limit) / limit);  // The time until it stops.
            const float time   = std::min(seconds, end);
            const float part   = 1.0f - std::exp(-time / feel::RunTime);
            const float way    = (before + limit) * feel::RunTime * part - limit * time;
            turned += std::copysign(way, _speed);
            _speed = time >= end ? 0.0f : std::copysign(before - (before + limit) * part, _speed);
        }
        return turned;
    }

    void begin(int x, int y, uint32_t now)
    {
        // The touch panel is square and also reports a hand at the corners outside the round glass.
        const int dx = x - Middle, dy = y - Middle;
        if (dx * dx + dy * dy > Middle * Middle) {
            ignore();
            return;
        }
        _down = _known = true;
        // A hand on a running disc is no tap, nor one on a disc that is on its way back.
        _tapped   = _speed != 0.0f || _aslant;
        _swings   = false;
        _carried  = _speed;
        _speed    = 0.0f;
        _follows  = false;
        _catching = false;
        _x = _first_x = x;
        _y = _first_y = y;
        _down_time    = now;
        _sure_time    = now;
        _way = _behind = _lead = _sure = 0.0f;
        _finger.clear();
        _finder.clear();
        _finder.add(float(dx), float(dy));
        sample(now);
    }

    void follow(int x, int y, uint32_t now)
    {
        if (_grip && x == _x && y == _y && now - _moved_time < RestMs) return;
        const float turned = turn(x, y, now);
        _x                 = x;
        _y                 = y;
        _way += turned;
        if (!_fixed) _behind += turned;
        sample(now);
        const int dx = x - _first_x, dy = y - _first_y;
        const int square = dx * dx + dy * dy;
        if (!_fixed && !_follows && square > ShakePx * ShakePx) _follows = _catching = true;
        if (square > TapPx * TapPx) _tapped = true;
    }

    // The angle of one step of the finger.
    float turn(int x, int y, uint32_t now)
    {
        const float x0 = float(_x - Middle), y0 = float(_y - Middle), x1 = float(x - Middle), y1 = float(y - Middle);
        const float around = angle(x0, y0, x1, y1, MiddlePx);
        if (!_grip || !feel::Circles) return around;
        _finder.add(x1, y1);
        const auto& circle = _finder.circle();
        const float most  = float(now - _sure_time) / 1000.0f / SureTime;
        _sure_time        = now;
        _sure += std::clamp(circle.sure - _sure, -most, most);
        if (circle.sure > 0.0f) _circle = circle;
        _sure = std::clamp(_sure, 0.0f, 1.0f);
        if (_sure == 0.0f) return around;
        const float beside =
            angle(x0 - _circle.x, y0 - _circle.y, x1 - _circle.x, y1 - _circle.y, _circle.radius * 0.6f);
        return around + (beside - around) * _sure;
    }

    void release(uint32_t now)
    {
        if (!_tapped && now - _down_time <= TapMs) {
            _lifted = true;
            return;
        }
        // The disc stays where the lead has brought it: the run goes on from there.
        _lead = 0.0f;
        if (!_follows) {
            _behind = 0.0f;
            return;
        }
        // In a circle there is no flick, and on a small one the bend would only be noise.
        float speed = _finger.mean(MeanMs);
        if (_grip) speed += (_finger.last(LastMs) - speed) * (1.0f - _sure);
        if (std::fabs(speed) < feel::LeastRun) return;
        const uint32_t held = now - _down_time;
        float carried       = held < FlickMs ? _carried : 0.0f;
        if (_grip) carried *= 1.0f - float(held < FlickMs ? held : FlickMs) / FlickMs * 0.5f;
        if (speed * carried > 0.0f) {
            _speed = limited(limited(speed) + carried * feel::Momentum);
        } else if (_grip && carried != 0.0f) {
            // Against the run: a weak flick only brakes the disc, a strong one turns it back.
            const float left = std::fabs(limited(speed)) - std::fabs(carried) * feel::Brake;
            _speed           = left > feel::LeastRun ? std::copysign(left, speed) : 0.0f;
        } else {
            _speed = limited(speed);
        }
    }

    void sample(uint32_t now)
    {
        _moved_time = now;
        _finger.add(now, _way);
    }

    // A harder flick is always faster, but there is a top speed: beyond it the eye could not see the direction.
    float limited(float speed) const
    {
        if (!_grip) return std::clamp(speed, -FirstTop, FirstTop);
        constexpr float Room = feel::TopSpeed - feel::FreeTop;
        const float over     = std::fabs(speed) - feel::FreeTop;
        if (over <= 0.0f) return speed;
        return std::copysign(feel::FreeTop + Room * (1.0f - std::exp(-over / Room)), speed);
    }

    // The angle of a way around a point. Near that point a small way is a large angle: there it counts as if it were
    // further out, and less the nearer it is, so that a slide through the middle does not throw the disc round.
    static float angle(float x0, float y0, float x1, float y1, float least)
    {
        const float dx = x1 - x0, dy = y1 - y0;
        const int steps = int(std::max(std::fabs(dx), std::fabs(dy))) / 6 + 1;
        float sum       = 0.0f;
        for (int i = 0; i < steps; ++i) {
            const float t = (i + 0.5f) / steps;
            const float x = x0 + dx * t, y = y0 + dy * t;
            sum += (x * dy - y * dx) / steps / std::max(x * x + y * y, least * least);
        }
        return sum;
    }
};

}  // namespace eyes
