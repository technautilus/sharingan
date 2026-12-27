/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace eyes {

/**
 * @brief One lid as one arc, drawn in one stroke from the inner corner of the eye to the outer one: a piece of a conic.
 * It leaves each corner in the direction of one point, which pulls it and which it never reaches. The harder that
 * point pulls, the more of the turning is done near it: with 1 the arc is a piece of a parabola, with less it is
 * flatter and more even, with more it has a shoulder. An arc bends one way only, so it can have no corner and no wave.
 * Its middle lies at (one corner + 2 * pull * point + other corner) / (2 + 2 * pull).
 * Lengths are in radii of the iris, from the place where the iris rests. Down is positive.
 */
struct Arc {
    float x, y;  // The point that pulls it,
    float pull;  // and how hard.

    // On the way to another arc. It is an arc again.
    constexpr Arc to(const Arc& other, float part) const
    {
        const auto mix = [part](float a, float b) { return a + (b - a) * part; };
        return {mix(x, other.x), mix(y, other.y), mix(pull, other.pull)};
    }
    // Lower by so much where it is furthest from the line between the corners.
    constexpr Arc lower(float by) const
    {
        return {x, y + by * (1.0f + pull) / pull, pull};
    }
};

/**
 * @brief The outline of an eye: two corners that stay, and the arcs of the two lids between them. The inner corner
 * is at the left. The corners are points because two arcs meet there.
 *
 * Each lid has an arc for wide open, one for the way it rests, and one for the glare; shut, both lie on the same arc.
 * Between these the lids move (engine/view/lids.h). On the way from one arc to another both the point and the pull go evenly:
 * between two very different pulls a lid swings back before it is there. So give the arc for shut the pull of the arc
 * for rest.
 */
struct Outline {
    float inner_x, inner_y;
    float outer_x, outer_y;
    Arc wide_upper, wide_lower;
    Arc rest_upper, rest_lower;
    Arc glare_upper, glare_lower;
    Arc shut;
    // The faces of the lids. What a style leaves out is made from its lids at rest: see faced().
    Arc smile_lower{}, smile_shut{};  // Where the lower lid stands in a smile, and where both do in one with shut eyes.
    Arc worried_upper{}, angry_upper{};
    // A face moves the corners a little, up or down: that at the left, and that at the right.
    struct Corners {
        float inner = 0.0f, outer = 0.0f;
    };
    Corners smile_corners{}, worried_corners{};

    constexpr Outline moved(const Corners& by, float part) const
    {
        Outline o = *this;
        o.inner_y += by.inner * part, o.outer_y += by.outer * part;
        return o;
    }
};

// The row in the middle of an arc between the corners of an outline, and the arc that is pulled at the place x and has
// its middle in the row y.
constexpr float middle_of(const Outline& o, const Arc& arc)
{
    return (o.inner_y + 2.0f * arc.pull * arc.y + o.outer_y) / (2.0f + 2.0f * arc.pull);
}
constexpr Arc through(const Outline& o, float x, float y, float pull)
{
    return {x, ((2.0f + 2.0f * pull) * y - o.inner_y - o.outer_y) / (2.0f * pull), pull};
}
// The row of an arc above or below the middle of the iris.
constexpr float row_at_iris(const Outline& o, const Arc& arc)
{
    float from = 0.0f, to = 1.0f, y = 0.0f;
    for (int i = 0; i < 16; ++i) {
        const float t = 0.5f * (from + to), a = (1.0f - t) * (1.0f - t), b = 2.0f * arc.pull * t * (1.0f - t),
                    c = t * t;
        y             = (a * o.inner_y + b * arc.y + c * o.outer_y) / (a + b + c);
        (a * o.inner_x + b * arc.x + c * o.outer_x < 0.0f ? from : to) = t;
    }
    return y;
}

// An outline with all its faces: those that it does not have are made from its lids at rest, by how far they stand
// apart there. Each arc and each pair of corners is asked for itself, so a style can give a single one.
//
// A smile: the corners come nearer to one height, and the lower lid bends up between them. In a low eye they sink, too.
// Shut, both lids bend up, higher.
// The upper lid turns near one corner and goes straight to the other one, and comes down a little: near the outer
// corner it is angry, but it stays above the pupil. Near the inner one it is worried; then that corner rises, too, and
// the outer one sinks.
constexpr Outline faced(Outline o)
{
    // A line along the lid is as wide across it everywhere, and needs room to turn: without it the line would have a
    // horn. So the point that pulls stays Room from the corner, and further where the lid would leave it more steeply
    // than Steepest, in rows for a column.
    constexpr float Room = 0.95f, Steepest = 2.6f, Pupil = 0.24f;
    const auto more = [](float a, float b) { return a > b ? a : b; };
    // On the way between two very different pulls a lid swings back: so none is much harder than that of the lid at
    // rest. And none is so soft that its point lies far off the screen.
    const auto harder = [&](float pull) { return more(pull * 2.0f < 0.80f ? pull * 2.0f : 0.80f, 0.12f); };
    const Arc& up     = o.rest_upper;
    const float upper = middle_of(o, up), open = middle_of(o, o.rest_lower) - upper,
                pull  = more(up.pull, harder(up.pull));
    const auto clear  = [&](float corner_y, const Arc& arc) { return more((corner_y - arc.y) / Steepest, Room); };
    const auto given  = [](const Outline::Corners& corners) { return corners.inner != 0.0f || corners.outer != 0.0f; };
    const float level = 0.30f * (o.inner_y - o.outer_y), between = 0.5f * (o.inner_y + o.outer_y);
    // The lower lid of a smile bends up by Bow at least. A low eye has no room for that between its corners and the
    // upper lid: there the lid comes nearer to the upper one, and by what is still missing both corners sink.
    constexpr float Bow = 0.24f, Sinks = 0.40f;
    float smiles_at = more(between - 0.32f, upper + 0.36f * open);
    if (between - smiles_at < Bow) smiles_at = more(between - Bow, upper + 0.28f * open);
    if (!given(o.smile_corners)) {
        const float missing = more(Bow - (between - smiles_at), 0.0f), sinks = missing < Sinks ? missing : Sinks;
        o.smile_corners = {sinks - level, sinks + level};
    }
    // Not further than this in a tall eye: its corners may lie near the rim of the round screen.
    const float moves = open < 2.0f ? open : 2.0f;
    if (!given(o.worried_corners)) o.worried_corners = {-0.17f * moves, 0.15f * moves};
    const Outline smiles = o.moved(o.smile_corners, 1.0f), worries = o.moved(o.worried_corners, 1.0f);
    if (o.smile_lower.pull <= 0.0f) o.smile_lower = through(smiles, 0.0f, smiles_at, harder(o.rest_lower.pull));
    if (o.smile_shut.pull <= 0.0f)
        o.smile_shut = through(smiles, 0.0f, more(between - 0.70f, upper + 0.14f * open), harder(o.shut.pull));
    if (o.worried_upper.pull <= 0.0f) {
        o.worried_upper   = through(worries, 0.80f * o.inner_x, upper + 0.14f * open, pull);
        o.worried_upper.x = more(o.worried_upper.x, o.inner_x + clear(worries.inner_y, o.worried_upper));
    }
    if (o.angry_upper.pull <= 0.0f) {
        Arc angry = through(o, 0.80f * o.outer_x, upper + 0.20f * open, pull);
        angry.x   = -more(-angry.x, clear(o.outer_y, angry) - o.outer_x);
        // As much of it as leaves the pupil free, or a little of it where the lid rests lower than that.
        const float lowest = more(-Pupil, row_at_iris(o, up) + 0.12f);
        float part         = 1.0f;
        while (part > 0.0f && row_at_iris(o, up.to(angry, part)) > lowest) part -= 1.0f / 16.0f;
        o.angry_upper = up.to(angry, part);
    }
    return o;
}

}  // namespace eyes
