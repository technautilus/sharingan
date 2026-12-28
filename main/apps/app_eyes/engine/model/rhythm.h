/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <algorithm>
#include <cstdint>

namespace eyes {

/**
 * @brief When each picture is drawn, and in which refresh of the panel it is sent. Times are in microseconds, from a
 * clock that starts again at 0 after 71 minutes.
 *
 * The movement goes on by whole refreshes: one for each picture, 59 in a second. A scene that is too much work for that
 * has two for each, an even 30, from there to its end. Nobody says which scenes those are: their pictures show it.
 */
class Rhythm {
public:
    static constexpr uint32_t Refresh = 16822;  // From one refresh of the panel to the next.
    // A picture may cost more than its refresh: the next one begins later, and is late only when a row of them has used
    // up the time that a first strip has. So a row that is over by this much together changes the pace before that. One
    // picture counts for half of it at most: something that holds a single one up is no reason.
    static constexpr int32_t Most = Refresh / 6, TooMuch = 2 * Most;
    static constexpr int MaxSteps     = 3;  // Refreshes that the movement goes on at once.
    // So late in a refresh the first strip waits for the next one: the reading line is about to come back to it. A
    // picture that is slower than the line in some places needs that much more time before it. The last picture tells
    // how much: most fall less than 0.4 ms further behind, which this time allows for.
    static constexpr uint32_t LastChance = 600;

    // Whether the last picture is on the panel, so that the next one follows it.
    bool inStep() const
    {
        return _in_step;
    }
    void stop()
    {
        _in_step = false;
        calm();
    }

    // After a picture: the time to begin with the next one. The work before the first strip takes a while: that strip
    // is ready when its refresh begins. This is the one place that decides the pace. A scene is all from the moment in
    // which something begins, a finger, a power, a fight or a change, until the eye is calm again. Once it has 30
    // pictures in a second it keeps them until then. A calm eye that is too much work has them until the next scene is
    // over.
    uint32_t next(uint32_t now, bool scene)
    {
        const int32_t over = int32_t(now - _woke - _waited) - int32_t(Refresh);
        _over              = std::max(_over + std::min(over, Most), int32_t(0));
        if (_over >= TooMuch) _refreshes = 2;
        if (_scene && !scene) calm();
        _scene = scene;
        return _shown + _refreshes * Refresh - _lead;
    }

    // Whether the next picture must begin within so long from now. Whoever would sleep that long before it asks this
    // first: a picture that begins late has less time for its first strip.
    bool due(uint32_t now, uint32_t within) const
    {
        return _in_step && int32_t(_shown + _refreshes * Refresh - _lead - now) < int32_t(within);
    }

    // The waiting is over: from here on the time counts as work.
    void woke(uint32_t now)
    {
        _woke   = now;
        _waited = 0;
    }

    // A picture begins. Start is when the last refresh began that the panel has told about. Returns by how many
    // refreshes the movement goes on: up to the one in which this picture will be sent.
    int begin(uint32_t now, uint32_t start)
    {
        _began         = now;
        uint32_t meant = refreshAt(now + _lead, start);
        int steps      = 1;
        if (_in_step) {
            meant += uint32_t(std::max(_refreshes - between(_shown, meant), 0)) * Refresh;
            steps = std::clamp(between(_meant, meant), 1, MaxSteps);
        }
        _meant = meant;
        return steps;
    }

    // Its first strip is ready. Now it is known in which refresh it goes out: a later one if the work took too long, or
    // if the strips may still fall as far behind the reading line as those of the last picture did, which would then
    // tear this one. Returns when that refresh begins.
    uint32_t ready(uint32_t now, uint32_t start)
    {
        // After a stall these times say nothing about the next pictures. They must not plan further ahead than the
        // display waits for.
        _lead += (int32_t(std::min(now - _began, Refresh)) - int32_t(_lead)) / 4;
        _shown = refreshAt(now + LastChance + _behind, start);
        if (const int early = between(_shown, _meant); early > 0) _shown += early * Refresh;
        _in_step = true;
        return _shown;
    }

    void waited(uint32_t time)
    {
        _waited += time;
    }

    // All of it is sent. At most it fell so far behind the reading line.
    void sent(int32_t behind)
    {
        _behind = uint32_t(std::clamp(behind, int32_t(0), int32_t(Refresh)));
    }

    int refreshes() const  // For each picture.
    {
        return _refreshes;
    }

    // Whole refreshes from one time to another, to the nearest. Less than 0 if the other one is earlier.
    static int between(uint32_t from, uint32_t to)
    {
        const int32_t half = int32_t(Refresh / 2), time = int32_t(to - from);
        return (time < 0 ? time - half : time + half) / int32_t(Refresh);
    }
    // When the refresh began that is going on at a time. It is counted from an earlier one, as long ago as that may be.
    static uint32_t refreshAt(uint32_t time, uint32_t start)
    {
        const uint32_t since = time - start;
        // A start that is only just to come.
        if (since > UINT32_MAX - Refresh) return start;
        return start + since / Refresh * Refresh;
    }

private:
    void calm()
    {
        _refreshes = 1;
        _over      = 0;
        _scene     = false;
    }

    bool _in_step    = false;
    int _refreshes   = 1;
    int32_t _over    = 0;      // So much more than their time the last pictures took together.
    bool _scene      = false;  // The last picture belonged to one.
    uint32_t _shown  = 0;      // When the refresh began in which the last picture was sent,
    uint32_t _meant  = 0;      // and the one that its movement was calculated for.
    uint32_t _woke   = 0;      // The work for it began, with the keys and the finger,
    uint32_t _waited = 0;      // and so much of the time since then was only waiting for the panel.
    uint32_t _began  = 0;      // The drawing.
    uint32_t _lead   = 0;      // From the beginning of the work to the first strip, smoothed.
    uint32_t _behind = 0;      // How far the last picture fell behind the reading line at most.
};

}  // namespace eyes
