/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace eyes {

/**
 * @brief The speed of a finger, from where it was in the last moments. One bad sample does little harm.
 */
class FingerSpeed {
public:
    void clear()
    {
        _count = 0;
    }
    void add(uint32_t milliseconds, float way)
    {
        if (_count == MaxSamples) {
            std::copy(_samples.begin() + 1, _samples.end(), _samples.begin());
            --_count;
        }
        _samples[_count++] = {milliseconds, way};
    }

    // The mean over this time, for each second: the slope of the line that fits best.
    float mean(uint32_t window) const
    {
        const Fit fit = this->fit(window, _count);
        return fit.below > 1.0f ? fit.slope * 1000.0f : 0.0f;
    }

    // The speed at the end. A flick gets faster until the finger lifts, and the mean is far behind it: so the best
    // curve takes the place of the line. A finger that gets slower counts a moment earlier, before it lifts.
    float last(uint32_t window) const
    {
        // A fingertip that lifts often rolls back a little: one last step against all the others is not its speed.
        int count = _count;
        if (count > 3 && _samples[count - 1].time - _samples[count - 2].time <= RollMs &&
            _samples[count - 2].time - _samples[count - 3].time <= RollMs) {
            const float step = _samples[count - 1].way - _samples[count - 2].way;
            if (step * (_samples[count - 2].way - _samples[count - 3].way) < 0.0f) --count;
        }
        const Fit fit = this->fit(window, count);
        if (fit.below <= 1.0f) return 0.0f;
        if (fit.count < 4) return fit.slope * 1000.0f;
        // The part of the way that a line cannot follow.
        const float cube  = fit.cube / fit.below;
        const float below = fit.fourth - fit.below * fit.below / fit.count - fit.cube * cube;
        if (below <= fit.fourth * 0.01f) return fit.slope * 1000.0f;
        float bend        = (fit.bent - fit.slope * fit.cube) / below;
        // A bend that is hardly more than the noise of the panel would only make a steady flick uneven.
        const float bent  = bend * bend * below;
        const float noise = std::max(fit.all - fit.slope * fit.slope * fit.below - bent, 0.0f) / (fit.count - 3);
        bend *= bent / (bent + Doubt * noise + 1e-12f);
        const float slope = fit.slope - bend * cube;
        const auto at     = [&](float time) { return (slope + 2.0f * bend * time) * 1000.0f; };
        const float mean  = fit.slope * 1000.0f;
        float speed       = at(fit.end);
        if (std::fabs(speed) < std::fabs(mean)) speed = at(std::max(fit.end - LiftMs, 0.0f));
        // A curve through few samples can be far off. It never turns the finger round.
        if (speed * mean <= 0.0f) return 0.0f;
        return std::copysign(std::min(std::fabs(speed), std::fabs(mean) * MostGain), mean);
    }

private:
    static constexpr uint32_t RollMs = 18;  // Between two samples: not after a rest.
    static constexpr int MaxSamples  = 24;
    static constexpr float LiftMs    = 14.0f;
    static constexpr float MostGain  = 2.2f;
    static constexpr float Doubt     = 2.0f;   // How far a bend must stand out from the noise to count.

    struct Sample {
        uint32_t time;
        float way;
    };
    // Sums over the samples, by the time and the way from their means.
    struct Fit {
        int count    = 0;
        float slope  = 0.0f, end = 0.0f;
        float below  = 0.0f, cube = 0.0f, fourth = 0.0f, bent = 0.0f, all = 0.0f;
    };
    std::array<Sample, MaxSamples> _samples{};
    int _count = 0;

    // The last of so many samples.
    Fit fit(uint32_t window, int count) const
    {
        Fit fit;
        int first = count;
        while (first > 0 && _samples[count - 1].time - _samples[first - 1].time <= window) --first;
        fit.count = count - first;
        if (fit.count < 2) return fit;
        const Sample& zero = _samples[first];
        float time = 0.0f, way = 0.0f, above = 0.0f;
        for (int i = first; i < count; ++i) {
            time += float(_samples[i].time - zero.time);
            way += _samples[i].way - zero.way;
        }
        time /= fit.count;
        way /= fit.count;
        for (int i = first; i < count; ++i) {
            const float t = float(_samples[i].time - zero.time) - time;
            const float w = _samples[i].way - zero.way - way;
            above += t * w;
            fit.below += t * t;
            fit.cube += t * t * t;
            fit.fourth += t * t * t * t;
            fit.bent += t * t * w;
            fit.all += w * w;
        }
        fit.end = float(_samples[count - 1].time - zero.time) - time;
        if (fit.below > 1.0f) fit.slope = above / fit.below;
        return fit;
    }
};

}  // namespace eyes
