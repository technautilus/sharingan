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

namespace eyes {

/**
 * @brief Tells from the sensor whether somebody shakes the watch, and how hard.
 *
 * Shaking is a movement to and fro: strong strokes, each against the one before and soon after it. Both senses are
 * looked at, each for itself: a hand that shakes the watch pushes it, and a wrist that shakes it turns it. A knock is
 * too short for a stroke, a step or typing is too weak, and an arm that swings or a wrist that turns to be looked at
 * comes back too late or not at all.
 */
class Shaking {
public:
    struct Motion {
        std::array<float, 3> force{};  // In g, with the weight.
        std::array<float, 3> turn{};   // In degrees per second.
    };

    // Once for a picture. In use, by a key, a finger or a change, nothing counts, and not for a moment afterwards.
    void update(float seconds, const Motion& motion, bool in_use)
    {
        // The weight is what stays. In the first picture it is all there is.
        const float follow = _known ? 1.0f - std::exp(-seconds / WeightTime) : 1.0f;
        _known             = true;
        Vector push, turn;
        for (int i = 0; i < 3; ++i) {
            _weight[i] += (motion.force[i] - _weight[i]) * follow;
            push[i] = (motion.force[i] - _weight[i]) * (1.0f / feel::ShakeForce);
            turn[i] = motion.turn[i] * (1.0f / feel::ShakeTurn);
        }
        _wait = in_use ? feel::ShakeWait : std::max(_wait - seconds, 0.0f);
        if (_wait > 0.0f) {
            _push = _turn = {};
            _level        = 0.0f;
            return;
        }
        const bool was   = shaken();
        const float most = std::max(_push.add(push, seconds, was), _turn.add(turn, seconds, was));
        _level           = std::max(_level * std::exp(-seconds / feel::ShakeFade), most);
    }

    bool shaken() const
    {
        return _push.count >= feel::ShakeStrokes || _turn.count >= feel::ShakeStrokes;
    }
    // 0 if it is not shaken, and at least a fifth if it is, up to 1.
    float strength() const
    {
        if (!shaken()) return 0.0f;
        return std::clamp(0.2f + 0.8f * (_level - 1.0f) / (feel::ShakeHard - 1.0f), 0.2f, 1.0f);
    }

private:
    using Vector = std::array<float, 3>;
    static constexpr float WeightTime = 0.5f;  // The weight is known after this.
    static constexpr float Against    = -0.3f;  // The cosine between two strokes, at most.

    struct Strokes {
        int count   = 0;
        float since = 0.0f;  // Seconds since the last stroke was strong.
        float lasts = 0.0f;  // Seconds of the one that begins.
        Vector last{};       // The last stroke at its strongest.
        float size = 0.0f;   // How strong that was.

        // The strength of this movement: 1 is just a stroke.
        float add(const Vector& now, float seconds, bool shaken)
        {
            const auto times = [](const Vector& a, const Vector& b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
            const float strong = std::sqrt(times(now, now));
            since += seconds;
            if (since > feel::StrokeGap) count = 0;
            if (strong < (shaken ? feel::ShakeOn : 1.0f)) {
                lasts = 0.0f;
                return strong;
            }
            if (count > 0 && times(now, last) > Against * strong * size) {
                // Still the same stroke, or something across it.
                if (times(now, last) > 0.0f) {
                    since = 0.0f;
                    if (strong > size) last = now, size = strong;
                }
                lasts = 0.0f;
                return strong;
            }
            lasts += seconds;
            if (lasts >= feel::StrokeLeast) {
                ++count;
                last = now, size = strong;
                since = lasts = 0.0f;
            }
            return strong;
        }
    };

    Strokes _push, _turn;
    Vector _weight{};
    bool _known  = false;
    float _level = 0.0f;
    float _wait  = 0.0f;
};

}  // namespace eyes
