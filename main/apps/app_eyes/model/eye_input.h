/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>
#include <cstdlib>

namespace eyes {

/**
 * @brief The two side keys and the screen.
 *
 * A key counts at the moment it goes down, however fast they follow each other. The second key of a pair takes back
 * what the first one did, so holding both to leave ends at the eye where it began.
 *
 * A slide counts as soon as it is one, and only once until the finger leaves the glass.
 */
class EyeInput {
public:
    static constexpr uint32_t LeaveMs  = 500;
    static constexpr uint32_t BounceMs = 25;
    static constexpr int SlidePx       = 14;  // Less is a tap or a resting finger.
    static constexpr uint32_t LiftMs   = 80;  // A finger that is away for a shorter time never left.

    struct Raw {
        uint32_t now = 0;  // Milliseconds.
        bool left    = false;
        bool right   = false;
        bool touch   = false;
        int x        = 0;
        int y        = 0;
    };
    struct Result {
        int step     = 0;  // Eyes to move on, backward if negative.
        bool leave   = false;
        bool slides  = false;  // The finger has just begun to slide.
        bool pressed = false;  // A key went down, whatever it does.
    };

    Result update(const Raw& raw)
    {
        Result result;
        const bool left  = _left.update(raw.left, raw.now);
        const bool right = _right.update(raw.right, raw.now);
        result.step      = int(right) - int(left);
        result.pressed   = left || right;

        const bool both = _left.down && _right.down;
        if (both && !_both) _both_since = raw.now;
        _both = both;
        if (both && !_left_app && raw.now - _both_since >= LeaveMs) result.leave = _left_app = true;

        result.slides = slide(raw);
        return result;
    }

private:
    struct Key {
        bool down      = true;  // One that is held when the app opens must be let go first.
        uint32_t since = 0;

        // True when it goes down.
        bool update(bool raw, uint32_t now)
        {
            if (raw == down || now - since < BounceMs) return false;
            down  = raw;
            since = now;
            return down;
        }
    };

    Key _left, _right;
    bool _both           = false;
    bool _left_app       = false;
    uint32_t _both_since = 0;

    bool _finger         = true;  // One that is there when the app opens must be lifted first.
    bool _may_slide      = false;
    uint32_t _last_touch = 0;
    int _x               = 0;
    int _y               = 0;

    bool slide(const Raw& raw)
    {
        if (!raw.touch) {
            if (raw.now - _last_touch >= LiftMs) _finger = false;
            return false;
        }
        _last_touch = raw.now;
        if (!_finger) {
            // The touch panel is square and also reports a hand at the corners outside the round glass.
            const int dx = raw.x - 233, dy = raw.y - 233;
            _finger    = true;
            _may_slide = dx * dx + dy * dy <= 228 * 228;
            _x         = raw.x;
            _y         = raw.y;
            return false;
        }
        const int dx = raw.x - _x, dy = raw.y - _y;
        if (!_may_slide || dx * dx + dy * dy < SlidePx * SlidePx) return false;
        _may_slide = false;
        return true;
    }
};

}  // namespace eyes
