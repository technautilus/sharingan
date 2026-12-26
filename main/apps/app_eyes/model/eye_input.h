/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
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
 */
class EyeInput {
public:
    static constexpr uint32_t LeaveMs  = 500;
    static constexpr uint32_t BounceMs = 25;

    struct Raw {
        uint32_t now = 0;  // Milliseconds.
        bool left    = false;
        bool right   = false;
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
        result.step      = int(right) - int(left);
        result.pressed   = left || right;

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
    bool _both           = false;
    bool _left_app       = false;
    uint32_t _both_since = 0;
};

}  // namespace eyes
