/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include "lid_line.h"
#include "../model/sized.h"
#include <array>
#include <cstdint>
#include <type_traits>

namespace eyes {

/**
 * @brief The lids. They are black in the black night and are never drawn: they only take light away where they stand
 * before it. So their edge is seen as a cut in the light of the eye, and nowhere else: a clean one, a pixel wide. A
 * style can give them a line that lies along this edge, outside of it: LidLine.
 *
 * Under the upper lid lies its shadow, painted like a cel: one flat darker tone on the white and on the iris alike,
 * with a clean edge. That edge is an arc between the same two corners as the lid, a little lower: so the shadow is a
 * sickle, deepest where the lid stands furthest from the ball and gone in the corners, and never a second lid.
 *
 * Each lid has its own number: wide open, as it rests, or shut, and anything between. A third one narrows both to the
 * glare. The upper lid goes with the look, up and down, and the lower one a little.
 *
 * Their outline counts in radii of the iris. Around an eye with a size of its own they are as many times as large as
 * its ball is, and so is all that is made from them: the pose says how large that is now.
 *
 * The lids tell the one who lights the eye which columns of each row lie between them: no light may be put anywhere
 * else. draw() then goes only where a lid or its shadow takes some of that light away.
 */
class Lids {
    // Their outline, where they rest, and their shadow are those of this style. Another one is put on in a picture in
    // which no lid is seen.
    EYES_WEARS_A_STYLE

public:
    static constexpr int Sub = 64;  // Steps in a pixel.
    struct Pose {
        float upper = 0.0f;  // How far the upper lid is closed: 0 wide open, 1 shut.
        float lower = 0.0f;  // The same for the lower one, which has a much shorter way.
        float glare = 0.0f;  // How far both are narrowed to the glare, 0..1.
        float down  = 0.0f;  // How far the eye looks down, in radii.
        float smile = 0.0f;  // How far the lower lid is pushed up, 0..1.
        float slant = 0.0f;  // How the upper lid slants: -1 is worried, and 1 angry.
        // The lids are those of an eye that is this part larger than the pattern of the pack: of its ball (sized.h).
        EYES_MAY_BE_LARGER

        bool operator==(const Pose&) const = default;
    };
    struct Edges {
        int upper, lower;  // Rows on the screen, in steps. Dark above the one and below the other.
        int shade;         // The shadow of the upper lid ends here.
    };

    // For one picture: how much of the white is there, 0..1. The line along the lids is lit with it, and it needs lids
    // over the whole screen.
    void light(float white)
    {
        _line.light(*_style, white);
    }
    // For one picture. Light is seen in these columns only.
    void set(const Pose& pose, int from = 0, int to = ScreenSize);

    // The edges in the middle of a column.
    Edges at(int column) const
    {
        return {_columns[column].upper, _columns[column].lower, _columns[column].shade};
    }
    // How much of a step along a column is a step across the edge of each lid there, 0..Sub: less where it is steep.
    struct Across {
        int upper, lower;
    };
    Across across(int column) const
    {
        return {_columns[column].up, _columns[column].down};
    }
    // The same for the outer edges of the line along the lids. Without a line they are those of the lids. What lies in
    // the night beyond the eye begins there.
    Edges outer(int column) const
    {
        if constexpr (styles::Lined) {
            const LidLine::Edges its = _line.at(column);
            if (its.lower > its.upper) return {its.upper, its.lower, at(column).shade};
        }
        return at(column);
    }
    // These edges alone, and how much of a step along a column is a step across each.
    LidLine::Edges rim(int column) const
    {
        if constexpr (styles::Lined) {
            const LidLine::Edges its = _line.at(column);
            if (its.lower > its.upper) return its;
        }
        const Column& lid = _columns[column];
        return {lid.upper, lid.lower, lid.up, lid.down};
    }
    // The one above the opening or the one below it, for all columns of a piece in which both lie clear of each other.
    // This is for lids over the whole screen.
    LidLine::Slant slant(int column, bool below) const
    {
        const LidPlace &here = _asked[column / Piece], &next = _asked[column / Piece + 1];
        const Column& lid    = _columns[column];
        if constexpr (styles::Rounded) {
            // At a round end no edge goes straight through a piece: this says where it begins and ends, and has a gap
            // that sends everybody to ask the columns.
            if (is_round(column)) {
                const LidLine::Slant its = below ? _line.slant(column, true, here.lower, next.lower, lid.down)
                                                 : _line.slant(column, false, here.upper, next.upper, lid.up);
                return {its.start, its.rise, 0, -1};
            }
        }
        return below ? _line.slant(column, true, here.lower, next.lower, lid.down)
                     : _line.slant(column, false, here.upper, next.upper, lid.up);
    }
    // Whether the line lies in any of these rows. It lies beyond those with light, too.
    bool lineIn(int top, int rows) const
    {
        return styles::Lined && _line.in(top, rows);
    }
    // Puts the line around the opening, when draw() has taken the light away there: as draw() does.
    void drawLine(int top, int rows, int left, int width, uint16_t* pixels) const
    {
        if constexpr (styles::Lined) _line.draw(*this, top, rows, left, width, pixels);
    }
    // Another number each time the lids have changed: what is made from them need not be made anew while it stays.
    // A new pose that leaves every edge where it stands, to the step of a pixel, does not change them.
    uint32_t made() const
    {
        return _made;
    }
    // By which part the eye of these lids is larger than the pattern of the pack.
    float larger() const
    {
        return _pose.larger;
    }
    // An opening without corners ends round. There its edges stand upright, and each column is one by itself: before
    // the one of these, and from the other on.
    int round_from() const
    {
        if constexpr (styles::Rounded) return _round.its.from;
        return 0;
    }
    int round_to() const
    {
        if constexpr (styles::Rounded) return _round.its.to;
        return ScreenSize;
    }
    bool is_round(int column) const
    {
        return styles::Rounded && (column < round_from() || column >= round_to());
    }
    // Its two ends, or those of the line around it.
    using Ends = LidLine::End[2];
    const Ends& ends() const
    {
        return _round.its.ends;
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
    static constexpr int Piece    = LidLine::Piece;  // Columns from one place where the arcs are asked to the next.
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
    // What the arcs said where they were asked, in steps from the top of the screen: all else is made from this.
    using Asked = LidPlace;
    std::array<Asked, (ScreenSize + Piece - 1) / Piece + 1> _asked{};
    std::array<Column, ScreenSize> _columns;
    std::array<int16_t, ScreenSize> _row_from, _row_to;
    std::array<Band, ScreenSize / BandRows + 1> _bands;
    Pose _pose{-1.0f, 0.0f, 0.0f, 0.0f};  // No pose yet.
    uint32_t _made = 0;
    int _from  = 0;  // Columns with light.
    int _to    = 0;
    int _first = 0;  // Only the rows between these may have light.
    int _last  = 0;
    struct Round {
        int from = 0, to = ScreenSize;
        LidLine::End ends[2]{};
    };
    [[no_unique_address]] Only<styles::Rounded, Round> _round;
    [[no_unique_address]] std::conditional_t<styles::Lined, LidLine, NoLidLine> _line;
};

}  // namespace eyes
