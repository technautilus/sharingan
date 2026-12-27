/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// An effect for the tests, which no pack has: it puts one number of the pose where the test wants it, also where no
// drawing can follow. No description may do that, but the stare and two effects that are seen at once may come to it.
#include "../main/apps/app_eyes/engine/kinds/effect.h"

namespace eyes {

class Beyond final : public Effect {
public:
    static constexpr float Lasts = 0.4f;  // Seconds.
    static inline float Pose::*Channel = &Pose::near;
    static inline float To             = 0.0f;

    const char* name() const override
    {
        return "beyond";
    }
    bool fits(const EyeDesign&) const override
    {
        return true;
    }
    Times plan(const Cue&, Dice&) override
    {
        return {Lasts, Lasts};
    }
    void begin() override
    {
        _left = Lasts;
    }
    void stop() override
    {
        _left = 0.0f;
    }
    void update(float seconds) override
    {
        _left -= seconds;
    }
    bool over() const override
    {
        return _left <= 0.0f;
    }
    float left() const override
    {
        return _left;
    }
    void show(Pose& pose) const override
    {
        pose.*Channel = To;
    }

private:
    float _left = 0.0f;
};

}  // namespace eyes
