/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include EYES_FILE(../../characters, characters)
#include "../model/dice.h"
#include "../model/eye_design.h"
#include "../model/pose.h"

namespace eyes {

// What an effect is told about the use of the power that it is a part of.
struct Cue {
    const EyeDesign& eye;
    float pace;  // How fast this eye does things this time, per second: the stronger the eye, the more slowly.
    // The character of the eye: how it stares before the power, and how fast it goes back to rest after it.
    const Habits& habits = characters::of(eye);
};

// How long an effect takes, in seconds from its beginning.
struct Times {
    float held;  // The lids hold their pose of the power until here: what comes after it only runs out.
    float over;  // All of it is over: another effect may follow.
};

/**
 * @brief One thing that shows the power of the eye: its pattern turns by itself, or is seen twice, or its rings are
 * pushed out. Each is one file in effects/, with its own numbers, and effects.h lists them all.
 *
 * An effect knows nothing of the others, of the lids, or of when the eye uses its power: the life decides that, and
 * effects.h decides which effect it is this time. The life tells an effect that it will be used, lets it begin, and
 * from then on gives it the time of every picture. The effect says how it changes the pose of that picture, and
 * when it is over. Nothing here is asked for a pixel: the pose is all that those who draw get from it.
 *
 * It begins only when it is over, and from the same dice it is the same again.
 */
class Effect {
public:
    // For films and tests.
    virtual const char* name() const = 0;
    // Whether this eye can show it.
    virtual bool fits(const EyeDesign& eye) const = 0;
    // One time in so many it closes a use of the power, when the others are over: such an effect never comes first
    // or alone. 0: it is none of those.
    virtual int closes() const
    {
        return 0;
    }
    // The name of another effect that it goes with: in an eye that can show both, it begins together with that one and never
    // comes by itself. Null: it goes with none.
    virtual const char* joins() const
    {
        return nullptr;
    }
    // Whether it makes the eye glow. Nothing closes a use of the power after that.
    virtual bool glows() const
    {
        return false;
    }
    // Whether it turns the pattern further than a tremble. It is not for an eye whose character says that its pattern
    // does not turn: Habits::turns.
    virtual bool turns() const
    {
        return false;
    }
    // It will be used: it throws the dice for how it will be this time, and says how long that takes.
    virtual Times plan(const Cue& cue, Dice& dice) = 0;
    // It begins, as planned. The picture in which it begins counts in full.
    virtual void begin() = 0;
    // Something cuts the power short, or its time is up: what is still seen of it ends by itself, soon and softly.
    virtual void stop() = 0;
    // Once for a picture, from the one in which it begins until it is over.
    virtual void update(float seconds) = 0;
    // Nothing of it is in the picture any more.
    virtual bool over() const = 0;
    // Seconds until then, if nothing cuts it short.
    virtual float left() const = 0;
    // What it changes in this picture.
    virtual void show(Pose& pose) const = 0;
    // Where it takes the lids and the look in this picture. The lids follow the look by themselves, and a blink goes
    // on.
    virtual void lean(Lean&) const
    {
    }
    // A class of an effect that does so says it: static constexpr bool Leans = true. Nobody is asked for it else.
    static constexpr bool Leans = false;
    // The same for one that takes light from the iris.
    static constexpr bool Dims = false;
    // And for one that narrows or opens the pupil.
    static constexpr bool Widens = false;

protected:
    ~Effect() = default;  // Nobody owns an effect through this.
};

}  // namespace eyes
