/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace eyes {

struct Look {
    float x, y;  // From the middle, in radii of the iris. Down and right are positive.
    bool operator==(const Look&) const = default;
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
    float press  = 0.0f;  // A shut lid presses the ball flat by this part.
    float near   = 0.0f;  // The ball is this part nearer,
    float tight  = 0.0f;  // and its pattern is drawn together by this part: it has seen you.
    float split  = 0.0f;  // The pattern is seen twice, so many radians apart.
    float turn   = 0.0f;  // The pattern turns by itself by this angle in this picture, in radians, clockwise.
    float glow   = 0.0f;  // The eye glows, 0..1: its iris is lighter and hotter, and a halo lies around its lids.
    bool operator==(const Pose&) const = default;
};

}  // namespace eyes
