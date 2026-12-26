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
 * @brief The two side keys.
 *
 * A key counts at the moment it goes down, however fast they follow each other. The second key of a pair takes back
 * what the first one did, so holding both to leave ends at the eye where it began.
 *
 * A key on a dark screen only wakes it. So does every key that goes down before all of them are up again: the second
 * key of a pair finds nothing to take back, and holding both to leave from the dark ends at the eye where it began too.
 */
class EyeInput {
public:
    static constexpr uint32_t LeaveMs  = 500;
    static constexpr uint32_t BounceMs = 25;

    struct Raw {
        uint32_t now = 0;  // Milliseconds.
        bool left    = false;
        bool right   = false;
        bool dark    = false;  // The screen shows nothing.
    };
    struct Result {
        int step     = 0;  // Eyes to move on, backward if negative.
        bool leave   = false;
        bool pressed = false;  // A key went down, whatever it does.
    };

    Result update(const Raw& raw)
    {
        Result result;
        const bool left  = _left.update(raw.left, raw.now);
        const bool right = _right.update(raw.right, raw.now);
        result.pressed   = left || right;
        if (result.pressed && raw.dark) _waking = true;
        if (!_waking) result.step = int(right) - int(left);
        if (!_left.down && !_right.down) _waking = false;

        const bool both = _left.down && _right.down;
        if (both && !_both) _both_since = raw.now;
        _both = both;
        if (both && !_left_app && raw.now - _both_since >= LeaveMs) result.leave = _left_app = true;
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
    bool _waking         = false;  // The keys that are down began on a dark screen.
    bool _both           = false;
    bool _left_app       = false;
    uint32_t _both_since = 0;
};

}  // namespace eyes
