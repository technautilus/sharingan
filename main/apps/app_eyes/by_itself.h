/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>

namespace eyes {

/**
 * @brief The normal firmware opens the eyes by itself: -DSTOPWATCH_EYES_OPENS=ON. For one start of a new firmware on a
 * watch without a hand, as the measuring firmware has no launcher and does not look for a pack in the partition.
 *
 * Only the choice in the launcher, the keys and the taps are made here, and all else is as in the firmware without
 * this. The launcher opens the app as after a touch. The app shows each eye, taps it once, goes on with the right key,
 * and leaves with both keys. It is opened a second time, for one eye, as it finds its pack at hand then. After that the
 * watch is like any other one.
 */
class ByItself {
public:
    static constexpr int Rounds       = 2;
    static constexpr uint32_t WaitMs  = 3000;  // In the launcher, before each round.
    static constexpr uint32_t EachMs  = 3000;  // An eye is shown so long,
    static constexpr uint32_t TapAtMs = 1400;  // and tapped then: the change into it is over.
    static constexpr uint32_t HeldMs  = 80;    // So long a key is held, or the finger.
    static constexpr uint32_t LeaveMs = 700;   // Both keys. EyeInput wants 500.

    // The launcher asks for each of its pictures: whether it is to open the app now.
    bool opens(uint32_t now)
    {
        if (_round == Rounds) return false;
        if (!_waits) _waits = true, _since = now;
        if (now - _since < WaitMs) return false;
        _waits = false;
        ++_round;
        return true;
    }
    // The app has opened, with so many eyes.
    void open(uint32_t now, int eyes)
    {
        _since = now;
        _eyes  = _round == 1 ? eyes : 1;
        _on    = _round > 0 && !_over;
    }
    // It has closed. True if that was the last round.
    bool close()
    {
        const bool ends = _on && _round == Rounds;
        _over           = _over || ends;
        _on             = false;
        return ends;
    }

    bool right(uint32_t now) const
    {
        return held(now) || leaves(now);
    }
    bool left(uint32_t now) const
    {
        return leaves(now);
    }
    bool taps(uint32_t now) const
    {
        const uint32_t at = (now - _since) % EachMs;
        return _on && eye(now) < _eyes && at >= TapAtMs && at < TapAtMs + HeldMs;
    }

private:
    int eye(uint32_t now) const
    {
        return int((now - _since) / EachMs);
    }
    // The key goes down when the time of an eye begins, but for the first one.
    bool held(uint32_t now) const
    {
        const int which = eye(now);
        return _on && which > 0 && which < _eyes && (now - _since) % EachMs < HeldMs;
    }
    bool leaves(uint32_t now) const
    {
        const uint32_t end = uint32_t(_eyes) * EachMs;
        return _on && now - _since >= end && now - _since < end + LeaveMs;
    }

    int _round      = 0;
    int _eyes       = 0;
    bool _waits     = false;  // The launcher is seen since:
    bool _on        = false;  // The keys are made here.
    bool _over      = false;
    uint32_t _since = 0;
};

#ifdef STOPWATCH_EYES_OPENS
// The launcher asks it, and the app.
inline ByItself by_itself;
#endif

}  // namespace eyes
