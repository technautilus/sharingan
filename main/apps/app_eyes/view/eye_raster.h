/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "eye_figure.h"
#include "fast_memory.h"
#include "iris.h"
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief Draws the eye in strips, from the top to the bottom.
 *
 * There is no picture in memory to turn: that would be too slow. The outlines are turned instead, and each strip adds
 * up how much of every pixel at an edge they cover, exactly. Between two edges a row has one colour table, so most
 * pixels cost a few cycles. In a fast spin several outlines, a little earlier each, give the blur of the movement.
 */
class EyeRaster {
public:
    static constexpr int StripRows = 16;
    static constexpr int Strips    = (ScreenSize + StripRows - 1) / StripRows;

    // Call it once for a frame. Blur is the angle that one frame turns.
    void prepare(const EyeFigure& figure, float scale, float blur);
    // Rows from the top of a strip; pixels in the byte order of the panel. Returns the first visible column, an even
    // number: as many are left out at the other side, and those are not drawn.
    int draw(int strip, const Iris& iris, uint16_t* pixels);

    bool inFastMemory() const
    {
        return in_fast_memory(_cover.get()) && in_fast_memory(_points.get()) && in_fast_memory(_edges.get());
    }

private:
    static constexpr int MaxCopies = 5;
    static constexpr int MaxCurves = 88;  // Outlines of a frame with all their copies.
    static constexpr int MaxLinks  = 12000;
    static constexpr int Words     = (ScreenSize + 2 + 31) / 32;

    using Points = std::array<EyeFigure::Point, MaxCurves * PointsEach>;
    using Edges  = std::array<uint16_t, MaxLinks>;  // Number of the point where an edge begins, strip by strip.
    using Cover  = std::array<std::array<int32_t, ScreenSize + 2>, StripRows>;

    // The most used first, in case the fast memory runs out.
    const Fast<Cover> _cover   = make_fast<Cover>();
    const Fast<Points> _points = make_fast<Points>();
    const Fast<Edges> _edges   = make_fast<Edges>();
    std::array<bool, MaxCurves> _hole;
    std::array<uint16_t, Strips + 1> _first;  // Of the edges of each strip.
    std::array<std::array<uint32_t, Words>, StripRows> _touched{};
    int _copies = 1;

    bool sort(int curves);
    void addEdge(const EyeFigure::Point& a, const EyeFigure::Point& b, bool hole, int top);
    void add(int row, int from, int to, int height);
    void drawRow(int y, int left, int right, const Iris& iris, int row, uint16_t* pixels);
};

}  // namespace eyes
