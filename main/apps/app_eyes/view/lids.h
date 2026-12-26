/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief One lid as one arc, drawn in one stroke from the inner corner of the eye to the outer one: a piece of a conic.
 * It leaves each corner in the direction of one point, which pulls it and which it never reaches. The harder that
 * point pulls, the more of the turning is done near it: with 1 the arc is a piece of a parabola, with less it is
 * flatter and more even, with more it has a shoulder. An arc bends one way only, so it can have no corner and no wave.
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
 * @brief The outline of the eye: two corners that stay, and the arcs of the two lids between them. The inner corner
 * is at the left, and lower than the outer one. The corners are points because two arcs meet there.
 *
 * The lids as they rest are measured from a picture of Itachi's calm eye. It is half exposed: a long, low, slanted
 * slit. The upper lid is one long taut arc that rises from the inner corner and runs out level; it hides the upper
 * third of the iris. The lower lid is a flatter arc that cuts a little off the bottom of the iris and comes up to the
 * outer corner. White is seen only at the sides of the iris. The heights are those of the picture. The eye there is
 * 2.7 times as long as the iris is wide; here it is 2.3 times, as in the manga, so that both pointed corners lie on
 * the round screen with the iris at 42 % of it.
 *
 * Wide open the upper lid is a round arch and both stand clear of the iris, with white all around it: the stare. In
 * the glare the upper lid is nearly straight, slanted, just above the pupil. Shut, they meet where the lower lid is.
 */
struct Outline {
    float inner_x, inner_y;
    float outer_x, outer_y;
    Arc wide_upper, wide_lower;
    Arc rest_upper, rest_lower;
    Arc glare_upper, glare_lower;
    Arc shut;
};

inline constexpr Outline UchihaEye = {-2.28f, 0.45f, 2.27f, -0.47f,
                                      {0.03f, -3.03f, 1.05f}, {1.90f, 3.00f, 0.80f},
                                      {-1.576f, -0.615f, 0.70f}, {1.03f, 1.09f, 2.00f},
                                      {-0.40f, -0.33f, 0.70f}, {1.03f, 0.82f, 2.00f},
                                      {1.03f, 0.91f, 2.00f}};

/**
 * @brief The lids. They are black in the black night and are never drawn: they only take light away where they stand
 * before it. So their edge is seen as a cut in the light of the eye, and nowhere else: a clean one, a pixel wide.
 *
 * Under the upper lid lies its shadow, painted like a cel: one flat darker tone on the white and on the iris alike,
 * with a clean edge. That edge is an arc between the same two corners as the lid, a little lower: so the shadow is a
 * sickle, deepest where the lid stands furthest from the ball and gone in the corners, and never a second lid.
 *
 * Each lid has its own number: wide open, as it rests, or shut, and anything between. A third one narrows both to the
 * glare. The upper lid goes with the look, up and down, and the lower one a little.
 *
 * The lids tell the one who lights the eye which columns of each row lie between them: no light may be put anywhere
 * else. draw() then goes only where a lid or its shadow takes some of that light away.
 */
class Lids {
public:
    static constexpr int Sub = 64;  // Steps in a pixel.
    struct Pose {
        float upper = 0.0f;  // How far the upper lid is closed: 0 wide open, 1 shut.
        float lower = 0.0f;  // The same for the lower one, which has a much shorter way.
        float glare = 0.0f;  // How far both are narrowed to the glare, 0..1.
        float down  = 0.0f;  // How far the eye looks down, in radii.

        bool operator==(const Pose&) const = default;
    };
    struct Edges {
        int upper, lower;  // Rows on the screen, in steps. Dark above the one and below the other.
        int shade;         // The shadow of the upper lid ends here.
    };

    // For one picture. Light is seen in these columns only.
    void set(const Pose& pose, int from = 0, int to = ScreenSize);

    // The edges in the middle of a column.
    Edges at(int column) const
    {
        return {_columns[column].upper, _columns[column].lower, _columns[column].shade};
    }
    // Wide open: the lids stand clear of the round iris that rests in the middle, and so does the shadow.
    bool wide() const
    {
        return _pose == Pose{};
    }
    // No light in these rows: they need not be drawn, only made black.
    bool covers(int top, int rows) const
    {
        return top + rows <= _first || top >= _last;
    }
    // The rows between the lids, and the columns between them in each of these rows.
    int first() const
    {
        return _first;
    }
    int last() const
    {
        return _last;
    }
    int left() const
    {
        return _from;
    }
    int right() const
    {
        return _to;
    }
    int from(int row) const
    {
        return _row_from[row];
    }
    int to(int row) const
    {
        return _row_to[row];
    }

    // Takes away the light that the lids and the shadow hide, from rows that are lit in the columns from(row) to
    // to(row) and dark elsewhere: the pixels of these rows, from the column `left` on. The rows are those of one half
    // of a strip.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const;

private:
    static constexpr int Piece    = 4;  // Columns from one place where the arcs are asked to the next.
    static constexpr int BandRows = 8;  // The rows of one call of draw().
    struct Column {
        int16_t upper, lower;  // In the middle of the column.
        int16_t shade;         // The edge of the shadow, there too.
        uint8_t up, down;      // How much of a pixel at the edge gets lit from one row to the next, 0..64.
        int16_t top, bottom;   // The rows in which light is put in this column: from the one, and before the other.
    };
    // The rows of a column between these: only the shadow lies on it from shade_from on and before shade_to, and it
    // has all of its light from clear_from on and before clear_to. Elsewhere an edge is near.
    struct Zones {
        int shade_from, shade_to, clear_from, clear_to;
    };
    // Rows from the middle of an edge to where it ends: half a pixel across it, more along a column if it is steep.
    static constexpr std::array<uint8_t, Sub + 1> Soft = [] {
        std::array<uint8_t, Sub + 1> rows{};
        for (int across = 0; across <= Sub; ++across) rows[across] = uint8_t(across > 0 ? (Sub / 2 + across - 1) / across : Sub / 2);
        return rows;
    }();
    static Zones zonesOf(const Column& column)
    {
        const int soft = Soft[column.up], firm = Soft[column.down];
        const int upper = column.upper >> 6, lower = column.lower >> 6, shade = column.shade >> 6;
        return {upper + soft + 1, shade - soft, shade + soft + 1, lower - firm};
    }
    // The columns in which draw() has something to do for a piece of rows: those at the left of the place where a
    // lid turns back, and those at the right of it.
    struct Band {
        int16_t left_from, left_to, right_from, right_to;
    };
    std::array<Column, ScreenSize> _columns;
    std::array<int16_t, ScreenSize> _row_from, _row_to;
    std::array<Band, ScreenSize / BandRows + 1> _bands;
    Pose _pose{-1.0f, 0.0f, 0.0f, 0.0f};  // No pose yet.
    int _from  = 0;  // Columns with light.
    int _to    = 0;
    int _first = 0;  // Only the rows between these may have light.
    int _last  = 0;
};

}  // namespace eyes
