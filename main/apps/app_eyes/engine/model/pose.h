/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "sized.h"
#include <cmath>

namespace eyes {

struct Look {
    float x, y;  // From the middle, in radii of the iris. Down and right are positive.
    bool operator==(const Look&) const = default;
};

// A ring around the middle of the screen, from one distance to another: 0 is the middle, and 1 the rim of the screen.
struct Zone {
    float from, to;
    bool operator==(const Zone&) const = default;

    // An edge of a ring bursts out: it goes twice as far in this time, a little less than a refresh of the panel.
    // So it is a point for a moment, and then it is everywhere. It is also the cheapest way across the screen. Every
    // strip that such an edge runs through must be sent, also where it is night, and the bus needs a third of a
    // refresh more for a picture that sends the whole screen. Twice as far with every refresh, only the picture in
    // which the edge comes to the rim does that: the one before it stays within the half that the eye fills anyway.
    static constexpr float Doubling = 0.0165f;
    // How far an edge has come that will be at the rim in so many seconds, 0..1.
    static float burst(float left)
    {
        return left > 0.0f ? std::exp2(-left / Doubling) : 1.0f;
    }
};

// What runs down from the lower lid to the rim of the screen, as parts of its way: 0 is before any of it wells up,
// and 1 when the last of it has left the screen.
struct Flow {
    float from, to;  // So far its end has come, and its head: there is none of it where they are the same.
    bool operator==(const Flow&) const = default;
};

/**
 * @brief The eye in one picture: all that those who draw it are told. The life makes it, and the effects of the
 * power change it. An eye that is only its round pattern, at rest, is the pose with nothing in it.
 */
struct Pose {
    Look look{0.0f, 0.0f};
    float upper  = 0.0f;  // The lids: 0 wide open, 1 shut.
    float lower  = 0.0f;
    float glare  = 0.0f;  // How far they are narrowed to the glare, 0..1. The iris is lighter by as much.
    float follow = 0.0f;  // How far the lids have gone down with the look, in radii.
    float white  = 0.0f;  // How much of the eye around the iris is lit, 0..1: nothing before the first blink.
    // A shut lid presses the ball flat by this part. In a build with tall irises the same member also says how much
    // of its height the eye has (sized.h).
    PressedInLife press = 0.0f;
    float near   = 0.0f;  // The ball is this part nearer,
    float tight  = 0.0f;  // and its pattern is drawn together by this part: it has seen you.
    float split  = 0.0f;  // The pattern is seen twice, so many radians apart.
    float turn   = 0.0f;  // The pattern turns by itself by this angle in this picture, in radians, clockwise.
    float glow   = 0.0f;  // The eye glows, 0..1: its iris is lighter and hotter, and its halo lies around it.
    Zone negative{0.0f, 0.0f};  // In this ring the picture is its negative: the night is lit, and what was light is dark.
    Flow blood{0.0f, 0.0f};     // The eye bleeds: blood hangs from its lower lid and runs down into the night.
    // How much of its own size the eye has, 0..1: nothing while it is the pattern of the pack. Only a build whose eyes
    // have sizes holds this number (sized.h).
    EYES_HAS_ITS_SIZE
    bool operator==(const Pose&) const = default;
};

// How far the drawing can follow a number of the pose. A description is held to limits of its own (engine/play/track.h),
// but the pose is a sum: of the stare, and of every effect that is still seen. Whatever that comes to, what is drawn is
// held here. A bound may become wider when the drawing can do more, and never narrower.
struct Bounds {
    float least, greatest;

    constexpr float hold(float value) const
    {
        return !(value > least) ? least : value > greatest ? greatest : value;  // What is no number is the least.
    }
};
inline constexpr Bounds NearBounds{-0.5f, 0.5f};   // The ball is half as large at least, and half as large again at most.
inline constexpr Bounds TightBounds{-0.2f, 0.2f};  // Up to here the drawing is right to a quarter of a pixel.
inline constexpr Bounds GlowBounds{0.0f, 1.0f};
inline constexpr Bounds SplitBounds{0.0f, 1.0f};
// An eye is never larger than the pattern of its pack, which the drawing has no room for, or smaller than its style says.
inline constexpr Bounds SizedBounds{0.0f, 1.0f};
static_assert(1.0f + NearBounds.least > 0.0f, "The drawing divides by the size of the ball: engine/view/eyeball.h");

template <typename Pose>
constexpr void hold_size(Pose& pose)
{
    if constexpr (styles::Sized) pose.sized = SizedBounds.hold(pose.sized);
}
// Nor has an eye more than all of its height, or less than none.
template <typename Pose>
constexpr void hold_height(Pose& pose)
{
    if constexpr (styles::Tall) heighten(pose, SizedBounds.hold(taller_of(pose)));
}

constexpr Pose held(Pose pose)
{
    pose.near  = NearBounds.hold(pose.near);
    pose.tight = TightBounds.hold(pose.tight);
    pose.glow  = GlowBounds.hold(pose.glow);
    pose.split = SplitBounds.hold(pose.split);
    hold_size(pose);
    hold_height(pose);
    return pose;
}

}  // namespace eyes
