/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// What the numbers of a change may be: which ones the drawing can use, and how long the eye is busy with them. The
// compiler asks this for the changes of a build, the tests for all of them.
#include "../model/feel.h"
#include "change.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace eyes::limits {

// The spring of a spin (EyeFigure::update) goes on in steps of this many seconds. A pace far above FastestPace would be
// too stiff for them: it would shake for ever.
inline constexpr float StepTime  = 0.004f;
inline constexpr float MaxSpeed  = 30.0f;    // Quick presses add up to this. Only a hand makes the eye faster.
inline constexpr float RestAngle = 0.0002f;  // A twentieth of a pixel at the rim: the last step cannot be seen.
inline constexpr float RestSpeed = 0.004f;
inline constexpr float SteadyEnd =
    0.002f;  // This near to its end a spin has arrived, also one that does not swing over.

inline constexpr float FullTurn    = 2.0f * 3.14159265f;
inline constexpr float MostTurn    = 2.0f * FullTurn;
inline constexpr float SlowestPace = 1.0f, FastestPace = 25.0f;
inline constexpr float LongestChange = 4.0f;  // Seconds until the eye is at rest again.

/**
 * @brief What is wrong with the numbers of a change, or nullptr if the drawing can use all of them.
 *
 * It does not say whether the change comes to rest in time: too_long() does.
 */
constexpr const char* wrong(const Change& change)
{
    // Written so that a number that is none is outside too.
    const auto within = [](float number, float least, float most) { return number >= least && number <= most; };
    const auto piece  = [](Span span) { return span.from >= 0.0f && span.from <= span.to && span.to <= 1.0f; };
    if (!within(change.turn, 0.0f, MostTurn)) return "its turn must be from 0 to two whole turns";
    if (!within(change.pace, SlowestPace, FastestPace)) return "its pace must be from 1 to 25";
    if (!(change.bounce >= 0.0f && change.bounce < 0.5f))
        return "its bounce must be a part of the way from 0 to less than a half";
    if (!(change.pull >= 0.0f && change.pull < 1.0f)) return "its pull must be a part from 0 to less than 1";
    if (!within(change.flare, 0.0f, 1.0f)) return "its flare must be a part from 0 to 1";
    if (!(change.shutter > 0.0f && change.shutter <= 1.0f))
        return "its shutter must be a part above 0 and up to 1: feel::Shutter is the usual one";
    if (!within(change.smear, 0.0f, FullTurn)) return "its smear must be from 0 to a whole turn";
    if (!within(change.dissolve, 0.0f, 1.0f)) return "dissolve must be a part of the way from 0 to 1";
    if (!within(change.swing, -FullTurn, FullTurn)) return "its swing must be a whole turn or less, to either side";
    if (!(change.swell >= 0.0f && change.pupil >= 0.0f && change.pupil + change.swell <= feel::Reach))
        return "its pupil and swell must be 0 or more, and together no larger than the iris";
    if (!within(change.dark, 0.0f, 1.0f)) return "dark must be a part from 0 to 1";
    if (!(piece(change.morph) && piece(change.rings) && piece(change.swollen) && piece(change.guests) &&
          piece(change.spread) && piece(change.darkened) && piece(change.sink)))
        return "a piece of the way, such as morph or spread, must go from a smaller to a larger number, both from 0 to "
               "1";
    // It begins with the old eye and ends with the new one: nothing changes after the end of the way.
    if (!(change.formed() <= 1.0f))
        return "something of it still changes after the end of the way: with a smear, rings.to + dissolve must be 1 or "
               "less, and in the dark darkened.to + dissolve";
    // What says where a shape comes from or goes to: a shape can do only one of them.
    const bool ripples = change.colours == Colours::Ripples, joins = change.guests.to > change.guests.from;
    if (int(ripples) + int(joins) + int(change.in_place) + int(change.sinks()) > 1)
        return "its shapes can do only one of these: go with the ripples, come in as guests, stay in their place, or "
               "sink";
    return nullptr;
}

// The damping of the spring that swings over by this part of the way.
inline float damping(float bounce)
{
    const float swing = std::log(std::max(bounce, 1e-4f));
    return -swing / std::sqrt(3.14159265f * 3.14159265f + swing * swing);
}

/**
 * @brief The seconds from the first picture of a change until the eye is at rest, if it was at rest before. It plays
 * the spring without a picture, as EyeFigure::update does, and stops at `most`: then the answer is infinity.
 */
inline float seconds(const Change& change, float most = LongestChange)
{
    const float stiffness = change.pace * change.pace, brake = 2.0f * change.pace * damping(change.bounce);
    float angle = -change.turn, speed = 0.0f, steady = -1.0f, steady_speed = 0.0f;
    for (int step = 1; float(step) * StepTime <= most; ++step) {
        speed = std::clamp(speed + (-stiffness * angle - brake * speed) * StepTime, -MaxSpeed, MaxSpeed);
        angle += speed * StepTime;
        steady_speed += (-stiffness * steady - brake * steady_speed) * StepTime;
        steady += steady_speed * StepTime;
        if (steady > -SteadyEnd) steady = steady_speed = 0.0f;
        if (steady == 0.0f && std::fabs(angle) < RestAngle && std::fabs(speed) < RestSpeed)
            return float(step) * StepTime;
    }
    return std::numeric_limits<float>::infinity();
}
// For a change with which nothing else is wrong.
inline bool too_long(const Change& change)
{
    return !(seconds(change) <= LongestChange);
}

}  // namespace eyes::limits
