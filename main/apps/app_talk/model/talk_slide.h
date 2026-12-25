/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "talk_input.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace model {

/**
 * @brief Tells a slide up or down from a finger that only touches the screen.
 *
 * A finger may rest on the glass for as long as it likes, because that is how the watch is held. Only a movement of
 * TravelPx within SlideMs counts, from wherever the finger rests at that time. Slower than that, the start of the
 * slide follows the finger.
 *
 * Up gives Hold at the end of the way, and HoldEnd when the finger leaves; where it goes in between does not matter.
 * Down gives Tap, at the end of the way or by a flick. One touch gives only one of them.
 *
 * A finger that is down at the start or at a reset must leave before it counts.
 */
class TalkSlide {
public:
    static constexpr float TravelPx     = 80.0f;
    static constexpr float SnapPx       = 6.0f;   // The end draws the slider in from here.
    static constexpr float StillPx      = 10.0f;  // A resting finger moves less than this.
    static constexpr float FlickPart    = 0.4f;   // Of the way, which a flick must have covered.
    static constexpr float FlickSpeed   = 0.5f;   // Pixels per millisecond.
    static constexpr float HintPart     = 0.35f;  // Of the way. A slide this long shows the hints again.
    static constexpr uint32_t SlideMs   = 800;
    static constexpr uint32_t ReleaseMs = 100;  // A light finger may lose contact for a moment.
    static constexpr uint32_t HintMs    = 2000;

    struct Raw {
        uint32_t now = 0;  // Milliseconds.
        bool touch   = false;
        int x        = 0;
        int y        = 0;
    };

    // The touch panel is square, and also reports a hand that holds the watch, in the corners outside the round glass.
    static bool isOnGlass(int x, int y);

    // Call it every few milliseconds. While it is not enabled, no slide begins; one that holds goes on.
    TalkEvent update(const Raw& raw, bool enabled);
    // Forgets the current touch, without an event.
    void reset();

    // Between Hold and HoldEnd.
    bool holding() const
    {
        return _holding;
    }

    /* For the picture only: nothing else may depend on these. */
    // The finger moves the slider.
    bool follows() const
    {
        return _follows;
    }
    // Where it has moved it: 1 is the upper end, -1 the lower one.
    float lift() const
    {
        return _lift;
    }
    // The finger came or slid a short time ago.
    bool hints() const
    {
        return _hints;
    }

private:
    struct Sample {
        uint32_t time;
        int y;
    };

    bool _started      = false;  // _now is valid.
    uint32_t _now      = 0;
    bool _raw          = false;  // The panel reports the finger.
    bool _down         = true;   // The same, but short gaps do not count.
    bool _spent        = true;   // It must leave before it can count.
    bool _holding      = false;
    uint32_t _seen     = 0;  // When the panel reported it last.
    uint32_t _came     = 0;  // When it came.
    int _x             = 0;  // Where it was then.
    int _y             = 0;
    float _origin      = 0.0f;  // Height at which the slide starts.
    uint32_t _still    = 0;     // When the finger was last near it.
    float _slack       = 0.0f;  // What the picture still has to give back after the start has followed the finger.
    float _lift        = 0.0f;
    bool _follows      = false;
    bool _hints        = false;
    uint32_t _hints_at = 0;

    std::array<Sample, 16> _track{};  // The last positions, newest first from _track_head.
    std::size_t _track_head  = 0;
    std::size_t _track_count = 0;

    TalkEvent follow(int x, int y, uint32_t dtMs, bool enabled);
    TalkEvent lose();
    void anchor(int y);
    void showHints();
    float speed() const;
};

}  // namespace model
