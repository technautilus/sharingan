/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "rhythm.h"
#include <algorithm>
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief How near the pictures of a scene came to being late, and how much more work they could bear. The meter of
 * the watch fills it in, one picture after the other; it stands here so that the computer can test it.
 *
 * A picture is late when its first strip is not ready in time for its refresh, so that it goes out one refresh later:
 * Rhythm::ready() decides that. A picture may cost more than a refresh and not be late: the next one then begins
 * later in its refresh, and its strips go out further behind the reading line of the panel. Only a row of such
 * pictures uses up the time that a first strip has.
 */
class Room {
public:
    // One picture as the meter has it, in microseconds.
    struct Picture {
        uint32_t total = 0;  // From the beginning of its work to its last strip.
        // Of that, it waited this long for the reading line of the panel and could have gone on instead. A strip
        // that is drawn faster than the bus sends it would have waited for the bus: that part does not count.
        uint32_t line    = 0;
        uint32_t between = 0;  // What lay between the picture before it and its beginning: the keys and the finger.
        uint32_t slot    = 0;  // Not in that: the wait for its time to begin.
        int32_t left     = 0;  // Its first strip was ready so long before the end of its refresh,
        int32_t behind   = 0;  // and its strips fell so far behind the reading line after that.
        int refreshes    = 1;  // That each picture has in the rhythm of now.
    };

    // What a picture takes of its refresh: its work and the sending, and what lies between two pictures. The wait
    // for the reading line is not in it: a picture that waits has time to spare.
    static uint32_t cost(const Picture& picture)
    {
        return picture.total - picture.line + picture.between;
    }

    // A new scene begins. What the strips of the picture before it fell behind still counts for its first one.
    void begin()
    {
        const int32_t behind = _behind;
        *this                = {};
        _behind              = behind;
    }

    // The next picture of the scene. Returns how much later its first strip could have been ready, and the picture
    // would still have gone out in its refresh.
    int32_t add(const Picture& picture)
    {
        const int32_t spare = picture.left - int32_t(Rhythm::LastChance) - _behind;
        _behind  = std::clamp(picture.behind, int32_t(0), int32_t(Rhythm::Refresh));  // As the rhythm keeps it.
        _nearest = std::min(_nearest, spare);

        const int32_t over = int32_t(cost(picture)) - picture.refreshes * int32_t(Rhythm::Refresh);
        _row               = over > 0 ? Row{_row.pictures + 1, _row.over + over} : Row{};
        if (_row.over > _worst.over) _worst = _row;

        // The same scene with more work in every picture, wherever in the picture that work is. A picture that
        // begins later waits less: for its time to begin, and for the reading line. What is left of the delay after
        // that reaches the next picture, and so does the work that was added: it may lie behind the last wait. And
        // what makes a picture later, or its strips slower, is taken from the time that its first strip has.
        for (int step = 0; step < Steps; ++step) {
            const int32_t more  = (step + 1) * Step;
            const int32_t later = std::max(_later[step] - int32_t(picture.slot), int32_t(0));
            if (later + more > spare) _too_much = std::min(_too_much, step);
            _later[step] = std::max(later - int32_t(picture.line), int32_t(0)) + more;
        }
        return spare;
    }

    // The picture that came nearest to being late had this much to spare.
    int32_t nearest() const
    {
        return _nearest;
    }

    // Pictures in a row that each cost more than the time they had, and how much more together.
    struct Row {
        int pictures = 0;
        int32_t over = 0;
    };
    // The row that was the most over.
    Row worst() const
    {
        return _worst;
    }

    // The most work that could be added to every picture of the scene without a late one, in steps of Step. It is a
    // calculation from what the pictures cost, not a measurement. Limit: so much or more.
    static constexpr int32_t Step  = 250;
    static constexpr int Steps     = 16;
    static constexpr int32_t Limit = Steps * Step;
    int32_t bears() const
    {
        return _too_much * Step;
    }

private:
    int32_t _behind  = 0;  // Of the picture before.
    int32_t _nearest = int32_t(Rhythm::Refresh);
    Row _row, _worst;
    std::array<int32_t, Steps> _later{};  // With so much more work, the next picture begins later by this.
    int _too_much = Steps;                // The first of the steps with which a picture is late.
};

}  // namespace eyes
