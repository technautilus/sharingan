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
 * @brief One lid in one pose: three flat lines from corner to corner, with a soft turn where two of them meet.
 * Lengths are in radii of the iris, from the place where the iris rests. Down is positive.
 */
struct Lid {
    float x1, y1;  // The turn near the inner corner,
    float x2, y2;  // and the one near the outer corner.
    float round;   // Half the width of a turn.
};

/**
 * @brief The outline of the eye, as an eye in a manga is drawn: two pointed corners that stay, and three poses of
 * the lids between them. The inner corner is at the left.
 *
 * The poses are measured from pictures of such eyes. Wide open the lids only touch the iris. In the stare the upper
 * lid is a straight slanted line over the iris and the lower one a flat line that cuts its bottom. Shut, they meet
 * on one flat line far below the middle, with the outer end higher.
 */
struct Outline {
    float inner_x, inner_y;
    float outer_x, outer_y;
    Lid open_upper, open_lower;
    Lid glare_upper, glare_lower;
    Lid shut;
};

// The corners lie on the screen, so that both edges are seen to run into a point.
inline constexpr Outline UchihaEye = {-1.72f, 0.52f, 1.76f, 0.12f,
                                      {-1.00f, -0.94f, 1.00f, -1.20f, 0.45f}, {-0.90f, 1.22f, 0.90f, 1.10f, 0.35f},
                                      {-1.35f, -0.33f, 1.15f, -1.20f, 0.12f}, {-1.30f, 0.41f, 1.30f, 0.31f, 0.15f},
                                      {-0.90f, 0.84f, 0.90f, 0.70f, 0.35f}};

/**
 * @brief The lids. They are black in the black night and are never drawn: they only take the light of the iris away
 * where they stand before it. So their edge is seen as a cut in the iris, and nowhere else.
 *
 * Two numbers move them: how far they are narrowed to the glare, and how far they are closed. Closing, the upper lid
 * comes down nearly all of the way and the lower one hardly moves.
 *
 * The rows of every pose are worked out by the compiler, for every column. A picture only mixes them.
 */
class Lids {
public:
    static constexpr int Sub = 64;  // Steps in a pixel.
    struct Edges {
        int upper, lower;  // Rows on the screen, in steps. Dark above the one and below the other.
    };

    // For one picture: how far the lids are closed and narrowed, 0..1 each, and how far the eye looks down, in radii:
    // the lids go a part of that way with it. The iris is seen in these columns only.
    void set(float closed, float glare, float down, int from, int to);

    // Both edges at the left side of a column.
    Edges at(int column) const;

    // No light in these rows: they need not be drawn, only made black.
    bool covers(int top, int rows) const
    {
        return top + rows <= _first || top >= _last;
    }

    // Takes the light away from rows that are drawn: the pixels of these rows, from the column `left` on.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const;

private:
    struct Column {
        int16_t upper, lower;  // In the middle of the column.
        uint8_t up, down;      // How much of a pixel at the edge gets lit from one row to the next, 0..64.
    };
    std::array<Column, ScreenSize> _columns;
    int _closed = 0, _glare = 0, _down = 0;  // 256 for all of it, and for a radius.
    int _from  = 0;  // Columns with an iris.
    int _to    = 0;
    int _first = 0;  // Only the rows between these may have light.
    int _last  = ScreenSize;
};

}  // namespace eyes
