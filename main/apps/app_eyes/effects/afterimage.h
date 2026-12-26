/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/soft.h"
#include "effect.h"
#include <algorithm>

namespace eyes {

/**
 * @brief The pattern is seen twice for a moment: an afterimage parts from it to both sides, fast, and the two go
 * together again slowly, the more slowly the stronger the eye is.
 *
 * It only says how far apart the two are. EyeRaster draws them, each half as dark, with the second outline that it
 * has for the blur of a turn: so an afterimage costs what a fast turn costs, and is only seen while the pattern
 * hardly turns.
 */
class Afterimage final : public Effect {
public:
    static constexpr float Far       = 0.32f;  // Radians between the two images at most, a little more or less,
    static constexpr float FarFrom   = 0.80f;
    static constexpr float FarTo     = 1.15f;
    static constexpr float Pace      = 28.0f;  // which they reach fast,
    static constexpr float HeldFrom  = 0.15f;  // and keep for so many seconds.
    static constexpr float HeldTo    = 0.40f;
    static constexpr float MergePace = 1.3f;   // They go together at so many times the pace of the eye.
    static constexpr float MergeHeld = 3.0f;   // Times 1 / that: the lids hold their pose until here,
    static constexpr float MergeLeft = 3.5f;   // so much is left then until the two are one,
    static constexpr float MergeDone = 5.0f;   // and from here on they are as good as one: something else may follow.
    static constexpr float Gone      = 0.006f; // Radians: nearer than this nobody can tell them apart.
    static constexpr float StopPace  = 20.0f;  // Cut short, they go together at this pace: as fast as a lid moves.

    const char* name() const override
    {
        return "afterimage";
    }
    // Shapes can be told apart when they are seen twice. Rings can not, and in the last eyes, which are rings from
    // corner to corner, the shapes are too small a part of the picture.
    bool fits(const EyeDesign& eye) const override
    {
        return !eye.contours.empty() && eye.level != Level::Rinnegan;
    }
    Times plan(const Cue& cue, Dice& dice) override
    {
        _far   = Far * dice.between(FarFrom, FarTo);
        _hold  = dice.between(HeldFrom, HeldTo);
        _merge = MergePace * cue.pace;
        return {_hold + MergeHeld / _merge, _hold + MergeDone / _merge};
    }
    void begin() override
    {
        _time = 0.0f;
        _to   = _far;
        _pace = Pace;
    }
    void stop() override
    {
        if (_to != 0.0f) _to = 0.0f, _pace = StopPace;
    }
    void update(float seconds) override
    {
        _time += seconds;
        if (_to != 0.0f && _time > _hold) _to = 0.0f, _pace = _merge;
        _apart.go(_to, _pace, seconds);
        if (_to == 0.0f && _apart.value < Gone) _apart.set(0.0f);
    }
    bool over() const override
    {
        return _to == 0.0f && _apart.value == 0.0f;
    }
    float left() const override
    {
        if (over()) return 0.0f;
        return _to != 0.0f ? std::max(_hold - _time, 0.0f) + (MergeHeld + MergeLeft) / _merge : MergeLeft / _pace;
    }
    void show(Pose& pose) const override
    {
        pose.split = std::max(pose.split, _apart.value);
    }

private:
    float _far   = 0.0f;  // This time: so far apart,
    float _hold  = 0.0f;  // for so long,
    float _merge = 1.0f;  // and together again at this pace.
    float _time  = 0.0f;  // Seconds since it began.
    float _to    = 0.0f;  // Where the two are going now,
    float _pace  = 1.0f;  // and how fast.
    Soft _apart;
};

}  // namespace eyes
