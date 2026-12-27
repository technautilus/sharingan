/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "skin.h"
#include <cstdint>
#include <type_traits>
#ifdef STOPWATCH_EYES_PROFILE
#include <esp_timer.h>
#endif

namespace eyes {

// The time of a part that only some builds have. The others have nothing in its place.
struct NoTime {
    NoTime& operator+=(NoTime)
    {
        return *this;
    }
    constexpr operator uint32_t() const
    {
        return 0;
    }
};

/**
 * @brief Where the work of a frame goes, in microseconds of both cores together. Only the measurement fills it in.
 */
struct PartTimes {
    // Before the strips.
    uint32_t figure   = 0;  // The movement.
    uint32_t pose     = 0;  // The lids, the ball and the halo for the pose of this picture: one core does it alone.
    uint32_t iris     = 0;  // The tables of colours.
    uint32_t table    = 0;  // The outlines into the table of the fast spin,
    uint32_t blur     = 0;  // and the blur of its rings.
    uint32_t outlines = 0;  // Or the exact outlines,
    uint32_t sort     = 0;  // and their edges into bands.
    // In the strips.
    uint32_t fill     = 0;  // The iris.
    uint32_t lookup   = 0;  // The cover of the blocks from the table,
    uint32_t dim      = 0;  // and the pixels under it.
    uint32_t edges    = 0;  // Or the cover of the rows from the edges,
    uint32_t lay      = 0;  // and the pixels under it.
    uint32_t lids     = 0;  // What the lids and their shadow take away,
    uint32_t halo     = 0;  // the halo of an eye that glows, where it lies in the night,
    uint32_t blood    = 0;  // the blood below one that bleeds,
    uint32_t negative = 0;  // and the part of all that which is turned into its negative.
    // The skin around the eye, in a build that has one.
    [[no_unique_address]] std::conditional_t<styles::Skinned, uint32_t, NoTime> skin{};

    PartTimes& operator+=(const PartTimes& other)
    {
        figure += other.figure, pose += other.pose, iris += other.iris, table += other.table, blur += other.blur;
        outlines += other.outlines, sort += other.sort;
        fill += other.fill, lookup += other.lookup, dim += other.dim, edges += other.edges, lay += other.lay;
        lids += other.lids, halo += other.halo, blood += other.blood, negative += other.negative;
        skin += other.skin;
        return *this;
    }
};

/**
 * @brief Adds the time since the last part to the next one. It reads the clock a few times for a half of a strip,
 * never inside a loop over rows.
 */
class PartClock {
public:
    PartClock() : _last(now()) {}

    void to(uint32_t& part)
    {
        const uint32_t time = now();
        part += time - _last;
        _last = time;
    }
    void to(NoTime&)
    {
    }

private:
    uint32_t _last;

    static uint32_t now()
    {
#ifdef STOPWATCH_EYES_PROFILE
        return uint32_t(esp_timer_get_time());
#else
        return 0;
#endif
    }
};

}  // namespace eyes
