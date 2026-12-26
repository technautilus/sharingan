/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>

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

// Three degrees of sharpness, for the owner to choose from.
inline constexpr Outline CalmEye  = {-1.72f, 0.52f, 1.76f, 0.12f,
                                     {-1.00f, -0.98f, 1.00f, -1.24f, 0.45f}, {-0.90f, 1.26f, 0.90f, 1.14f, 0.45f},
                                     {-1.35f, -0.44f, 1.15f, -1.14f, 0.25f}, {-1.30f, 0.41f, 1.30f, 0.31f, 0.25f},
                                     {-0.90f, 0.84f, 0.90f, 0.70f, 0.50f}};
inline constexpr Outline SharpEye = {-1.72f, 0.52f, 1.76f, 0.12f,
                                     {-1.00f, -0.94f, 1.00f, -1.20f, 0.45f}, {-0.90f, 1.22f, 0.90f, 1.10f, 0.35f},
                                     {-1.35f, -0.33f, 1.15f, -1.20f, 0.12f}, {-1.30f, 0.41f, 1.30f, 0.31f, 0.15f},
                                     {-0.90f, 0.84f, 0.90f, 0.70f, 0.35f}};
inline constexpr Outline ColdEye  = {-1.72f, 0.52f, 1.76f, 0.12f,
                                     {-1.00f, -0.90f, 1.00f, -1.22f, 0.30f}, {-0.90f, 1.20f, 0.90f, 1.08f, 0.25f},
                                     {-1.35f, -0.11f, 1.15f, -1.24f, 0.05f}, {-1.30f, 0.41f, 1.30f, 0.31f, 0.06f},
                                     {-0.90f, 0.84f, 0.90f, 0.70f, 0.20f}};
// The corners where they are in the pictures: with an iris of more than half the screen they lie beyond its edge.
inline constexpr Outline LongEye  = {-2.15f, 0.55f, 2.30f, -0.10f,
                                     {-0.80f, -1.02f, 0.85f, -1.20f, 0.45f}, {-0.80f, 1.22f, 0.90f, 1.10f, 0.35f},
                                     {-1.35f, -0.33f, 1.15f, -1.20f, 0.12f}, {-1.30f, 0.41f, 1.30f, 0.31f, 0.15f},
                                     {-0.90f, 0.84f, 0.90f, 0.70f, 0.35f}};
// And as far out as an iris of half the screen lets them be seen.
inline constexpr Outline HalfEye  = {-1.93f, 0.55f, 1.96f, 0.05f,
                                     {-0.90f, -0.98f, 0.95f, -1.20f, 0.45f}, {-0.85f, 1.22f, 0.90f, 1.10f, 0.35f},
                                     {-1.35f, -0.33f, 1.15f, -1.20f, 0.12f}, {-1.30f, 0.41f, 1.30f, 0.31f, 0.15f},
                                     {-0.90f, 0.84f, 0.90f, 0.70f, 0.35f}};
inline constexpr Outline UchihaEye = SharpEye;

/**
 * @brief The lids. They are black in the black night and are never drawn: they only take the light of the iris away
 * where they stand before it. So their edge is seen as a cut in the iris, and nowhere else.
 *
 * Two numbers move them: how far they are narrowed to the glare, and how far they are closed. Closing, the upper lid
 * comes down nearly all of the way and the lower one hardly moves.
 */
class Lids {
public:
    struct Edges {
        float upper, lower;  // Rows on the screen. Dark above the one and below the other.
    };

    // For one picture: the radius of the iris in pixels, how far the lids are closed and narrowed, 0..1 each, and how
    // far the eye looks down, in radii: the lids go a part of that way with it.
    void set(float radius, float closed, float glare = 0.0f, float down = 0.0f, const Outline& outline = UchihaEye)
    {
        _outline = &outline;  // It must stay as long as the lids are drawn.
        _radius  = radius;
        _closed  = std::clamp(closed, 0.0f, 1.0f);
        _glare   = std::clamp(glare, 0.0f, 1.0f);
        _down    = down;
        int line = 0;
        for (const Lid* lid : {&outline.open_upper, &outline.open_lower, &outline.glare_upper, &outline.glare_lower, &outline.shut}) {
            _lines[line++] = {(lid->y1 - outline.inner_y) / (lid->x1 - outline.inner_x), (lid->y2 - lid->y1) / (lid->x2 - lid->x1),
                              (outline.outer_y - lid->y2) / (outline.outer_x - lid->x2)};
        }
        // The rows with light in them.
        float first = float(ScreenSize), last = 0.0f;
        for (int x = 0; x < ScreenSize; ++x) {
            const Edges edges = at(x + 0.5f);
            if (edges.lower <= edges.upper) continue;
            first = std::min(first, edges.upper);
            last  = std::max(last, edges.lower);
        }
        _first = int(std::floor(first - 1.0f));
        _last  = int(std::ceil(last + 1.0f));
    }

    // Both edges at a column.
    Edges at(float x) const
    {
        const Outline& o  = *_outline;
        const float u     = (x - ScreenSize / 2.0f) / _radius;
        const float place = (u - o.inner_x) / (o.outer_x - o.inner_x);
        // The corners stay where they are: the lids follow the look only between them.
        const float moved = std::max(4.0f * place * (1.0f - place), 0.0f) * _down * feel::LidFollow;
        float upper       = row(o.open_upper, _lines[0], u) + moved;
        float lower       = row(o.open_lower, _lines[1], u) + 0.4f * moved;
        upper += (row(o.glare_upper, _lines[2], u) - upper) * _glare;
        lower += (row(o.glare_lower, _lines[3], u) - lower) * _glare;
        // Closed, they lie a little over each other, so that no light is left between them.
        const float over = _closed * Over / _radius;
        const float meet = row(o.shut, _lines[4], u);
        upper += (meet + over - upper) * _closed;
        lower += (meet - over - lower) * _closed;
        const float middle = ScreenSize / 2.0f;
        return {middle + upper * _radius, middle + lower * _radius};
    }

    // No light in these rows: they need not be drawn, only made black.
    bool covers(int top, int rows) const
    {
        return top + rows <= _first || top > _last;
    }

    // Takes the light away from rows that are drawn: the pixels of these rows, from the column `left` on.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const
    {
        if (covers(top, rows)) {
            std::memset(pixels, 0, sizeof(uint16_t) * rows * width);
            return;
        }
        Edges here = at(left + 0.5f);
        for (int x = left; x < left + width; ++x) {
            const Edges next = at(x + 1.5f);
            uint16_t* column = pixels + (x - left);
            const float y    = top + 0.5f;  // The middle of the first row.
            if (here.lower <= here.upper) {
                for (int row = 0; row < rows; ++row) column[row * width] = 0;
                here = next;
                continue;
            }
            // How much of a pixel at an edge is lit: by its distance from the edge, across it. The rows around the
            // upper edge and those around the lower one are worked out, the rest is all dark or left as it is.
            const float up   = std::sqrt(1.0f + (next.upper - here.upper) * (next.upper - here.upper));
            const float down = std::sqrt(1.0f + (next.lower - here.lower) * (next.lower - here.lower));
            const auto row_at = [&](float edge) { return std::clamp(int(std::ceil(edge - y)), 0, rows); };
            const int dark    = row_at(here.upper - 0.5f * up);
            const int lit     = row_at(here.upper + 0.5f * up);
            const int dim_at  = std::max(row_at(here.lower - 0.5f * down), lit);
            const int end     = std::max(row_at(here.lower + 0.5f * down), dim_at);
            for (int row = 0; row < dark; ++row) column[row * width] = 0;
            for (int row = dark; row < lit; ++row) {
                uint16_t& pixel   = column[row * width];
                const float above = (y + row - here.upper) / up + 0.5f;
                const float below = std::min((here.lower - y - row) / down + 0.5f, 1.0f);
                if (pixel != 0) pixel = dim(pixel, uint32_t(std::clamp(above, 0.0f, 1.0f) * std::max(below, 0.0f) * 32.0f + 0.5f));
            }
            for (int row = dim_at; row < end; ++row) {
                uint16_t& pixel   = column[row * width];
                const float below = (here.lower - y - row) / down + 0.5f;
                if (pixel != 0) pixel = dim(pixel, uint32_t(std::clamp(below, 0.0f, 1.0f) * 32.0f + 0.5f));
            }
            for (int row = end; row < rows; ++row) column[row * width] = 0;
            here = next;
        }
    }

private:
    static constexpr float Over = 1.5f;  // Pixels.

    const Outline* _outline = &UchihaEye;
    float _radius    = ScreenSize / 2.0f;
    float _closed    = 0.0f;
    float _glare     = 0.0f;
    float _down      = 0.0f;
    int _first       = 0;  // The rows between these may have light.
    int _last        = ScreenSize;

    struct Lines {
        float first, flat, last;  // How steep the three lines of a lid are.
    };
    std::array<Lines, 5> _lines{};

    // A lid at a column, in radii. The first line goes on until a turn adds the change to the next one.
    float row(const Lid& lid, const Lines& lines, float u) const
    {
        const auto turn = [&](float past) {
            if (past <= -lid.round) return 0.0f;
            if (past >= lid.round) return past;
            return (past + lid.round) * (past + lid.round) / (4.0f * lid.round);
        };
        return _outline->inner_y + lines.first * (u - _outline->inner_x) + (lines.flat - lines.first) * turn(u - lid.x1) +
               (lines.last - lines.flat) * turn(u - lid.x2);
    }

    // A pixel in the byte order of the panel with 0..32 parts of its light.
    static uint16_t dim(uint16_t pixel, uint32_t part)
    {
        if (part == 0) return 0;
        const uint32_t apart = (uint32_t(pixel) >> 3 | uint32_t(pixel) << 13) & 0x03E0FC1F;
        const uint32_t sum   = apart * part;
        return uint16_t((sum >> 2 & 0xE0F8) | (sum >> 18 & 0x1F07));
    }
};

}  // namespace eyes
