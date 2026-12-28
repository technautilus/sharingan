/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "sized.h"
#include <array>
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
    float glare  = 0.0f;  // How far they are narrowed to the glare, 0..1,
    float bright = 0.0f;  // and by which part the iris is lighter for that: some eyes light up when they narrow.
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
    // What the lids say, on top of where they stand.
    float smile                        = 0.0f;  // The lower lid comes up as cheeks push it, 0..1.
    float slant                        = 0.0f;  // The upper lid slants, -1..1: below 0 it is worried, and above angry.
    // The light of the iris goes: so much of all of it, and so far the dark has run from the pupil to the rim, 0..1.
    float dim  = 0.0f;
    float dark = 0.0f;
    // The pupil, if the eye has a shape that is one: 0 as it is drawn, -1 so narrow that it is gone, and 1 wide open, a
    // circle as large as the pupil is long.
    float pupil = 0.0f;
    // How far each ink of the eye is lit, 0..1: 0 as it is drawn, and 1 in its other colour (Ink::lit).
    float ink1 = 0.0f, ink2 = 0.0f, ink3 = 0.0f, ink4 = 0.0f;
    // How much of its own size the eye has, 0..1: nothing while it is the pattern of the pack. Only a build whose eyes
    // have sizes holds this number (sized.h).
    EYES_HAS_ITS_SIZE
    bool operator==(const Pose&) const = default;
};

// Where the power takes the lids and the look, beside what the life does with them. The life puts it into the pose. All
// of it is counted in the style of the eye, so the same effect does the same to every eye.
struct Lean {
    float upper  = 0.0f;  // The upper lid: 0 is where it stands, 1 is shut, and -1 as wide open as this eye can be.
    float lower  = 0.0f;  // The same for the lower one, which has a much shorter way.
    float look_x = 0.0f;  // The look: -1 is as far to the left as it goes, and 1 to the right,
    float look_y = 0.0f;  // -1 as far up, and 1 down.
    // The faces of the lids, as parts of what the character of the eye allows.
    float smile                        = 0.0f;  // 0..1.
    float slant                        = 0.0f;  // -1 as worried as it can be, and 1 as angry.
    bool operator==(const Lean&) const = default;
};

// Where a lid is: 0 wide open, 1 shut. It stands somewhere, and a blink shuts it by a part of the way from there. An
// effect leans on it: below zero it opens it by a part of the way to wide open, and above zero it shuts it like a
// blink. The two do not add up: the one that shuts it further counts.
constexpr float lid(float stands, float wide, float leans, float blink)
{
    if (leans < 0.0f && stands > wide) stands += (stands - wide) * leans;
    const float shut = leans > blink ? leans : blink;
    return stands + (1.0f - stands) * shut;
}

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
inline constexpr Bounds SmileBounds{0.0f, 1.0f};
inline constexpr Bounds SlantBounds{-1.0f, 1.0f};
inline constexpr float DimMost = 0.9f;  // Something of an eye is always to be seen.
inline constexpr Bounds DimBounds{0.0f, DimMost};
inline constexpr Bounds DarkBounds{0.0f, 1.0f};
inline constexpr Bounds PupilBounds{-1.0f, 1.0f};
inline constexpr Bounds InkBounds{0.0f, 1.0f};
inline constexpr Bounds LeanBounds{-1.0f, 1.0f};  // For each number of a Lean: there is no more of a lid or of a look.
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

constexpr std::array<float, 4> inks_of(const Pose& pose)
{
    return {pose.ink1, pose.ink2, pose.ink3, pose.ink4};
}

constexpr Pose held(Pose pose)
{
    pose.near  = NearBounds.hold(pose.near);
    pose.tight = TightBounds.hold(pose.tight);
    pose.glow  = GlowBounds.hold(pose.glow);
    pose.split = SplitBounds.hold(pose.split);
    pose.smile = SmileBounds.hold(pose.smile);
    pose.slant = SlantBounds.hold(pose.slant);
    pose.dim   = DimBounds.hold(pose.dim);
    pose.dark  = DarkBounds.hold(pose.dark);
    pose.pupil = PupilBounds.hold(pose.pupil);
    pose.ink1  = InkBounds.hold(pose.ink1);
    pose.ink2  = InkBounds.hold(pose.ink2);
    pose.ink3  = InkBounds.hold(pose.ink3);
    pose.ink4  = InkBounds.hold(pose.ink4);
    hold_size(pose);
    hold_height(pose);
    return pose;
}
constexpr Lean held(const Lean& lean)
{
    return {LeanBounds.hold(lean.upper),  LeanBounds.hold(lean.lower),  LeanBounds.hold(lean.look_x),
            LeanBounds.hold(lean.look_y), SmileBounds.hold(lean.smile), SlantBounds.hold(lean.slant)};
}

}  // namespace eyes
