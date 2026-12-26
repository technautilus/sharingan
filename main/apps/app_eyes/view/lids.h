/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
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
 * @brief One lid as one stroke: a straight line from the inner corner, a second one over the eye and a third one to
 * the outer corner, with a soft turn where two of them meet. Lengths are in radii of the iris, from the place where
 * the iris rests. Down is positive.
 */
struct Stroke {
    float x1, y1, round1;  // The turn near the inner corner, and half its width,
    float x2, y2, round2;  // and the one near the outer corner.

    // On the way to another stroke. It is a stroke again: no pose has a wave in it.
    constexpr Stroke to(const Stroke& other, float part) const
    {
        const auto mix = [part](float a, float b) { return a + (b - a) * part; };
        return {mix(x1, other.x1), mix(y1, other.y1), mix(round1, other.round1),
                mix(x2, other.x2), mix(y2, other.y2), mix(round2, other.round2)};
    }
    // Lower by so much between its turns.
    constexpr Stroke lower(float by) const
    {
        return {x1, y1 + by, round1, x2, y2 + by, round2};
    }
};

/**
 * @brief The outline of the eye, as an eye in a manga is drawn: two pointed corners that stay, and the strokes of
 * the lids between them. The inner corner is at the left.
 *
 * Wide open the lids stand clear of the iris. In the glare the eye is long, low and cold: the upper lid is a nearly
 * straight slanted line over the iris that bends down softly behind it, and the lower one is flat. Shut, they meet on
 * one flat line far below the middle.
 */
struct Outline {
    float inner_x, inner_y;
    float outer_x, outer_y;
    Stroke wide_upper, wide_lower;
    Stroke glare_upper, glare_lower;
    Stroke shut;
};

// The corners lie at the edge of the round screen, so that both lids are seen to run into a point.
inline constexpr Outline UchihaEye = {-1.888f, 0.575f, 1.931f, 0.129f,
                                      {-1.05f, -1.19f, 0.24f, 1.15f, -1.39f, 0.42f}, {-0.70f, 1.22f, 0.80f, 0.95f, 1.12f, 0.80f},
                                      {-1.45f, -0.20f, 0.20f, 1.20f, -0.91f, 0.50f}, {-0.90f, 0.80f, 0.60f, 0.90f, 0.66f, 0.60f},
                                      {-0.90f, 0.84f, 0.45f, 0.90f, 0.70f, 0.45f}};

/**
 * @brief The lids. They are black in the black night and are never drawn: they only take light away where they stand
 * before it. So their edge is seen as a cut in the light of the eye, and nowhere else. Under the upper lid lies its
 * shadow, on the white and on the iris alike: it gives the lid a body, and it lifts off the iris when the eye opens
 * wide.
 *
 * Each lid has its own number, and a third one narrows both to the glare. The upper lid goes with the look, up and
 * down, and the lower one a little.
 *
 * The lids tell the one who lights the eye which columns of each row lie between them: no light may be put anywhere
 * else. draw() then goes only where a lid or its shadow takes some of that light away, which is little of the eye.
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
    };

    // For one picture. Light is seen in these columns only.
    void set(const Pose& pose, int from = 0, int to = ScreenSize);

    // Both edges in the middle of a column.
    Edges at(int column) const
    {
        return {_columns[column].upper, _columns[column].lower};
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
    static constexpr int Piece    = 4;  // Columns from one place where the strokes are asked to the next.
    static constexpr int BandRows = 8;  // The rows of one call of draw().
    struct Column {
        int16_t upper, lower;  // In the middle of the column,
        int16_t shadow;        // and where the shadow of the upper lid ends.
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
        const int upper = column.upper >> 6, lower = column.lower >> 6, shadow = column.shadow >> 6;
        return {upper + soft + 1, shadow - 2 * soft, shadow + 2 * soft + 1, lower - firm};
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
