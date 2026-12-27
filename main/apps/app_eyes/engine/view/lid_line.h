/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include "../model/sized.h"
#include <algorithm>
#include <array>
#include <cstdint>

namespace eyes {

class Lids;

namespace styles {
// Whether a style has a line along its lids. Beside an iris without a white there is nothing, and so no line either.
constexpr bool has_line(const Style& style)
{
    return style.whole_eye && (style.upper_line_in > 0.0f || style.upper_line > 0.0f || style.upper_line_out > 0.0f ||
                               style.lower_line_in > 0.0f || style.lower_line > 0.0f || style.lower_line_out > 0.0f);
}
// Whether any style of the build has one. A watch without one has nothing of what follows.
inline constexpr bool Lined = Live || std::any_of(All.begin(), All.end(), has_line);
}  // namespace styles

// What the arcs of the lids say at a place, in steps from the top of the screen.
struct LidPlace {
    int16_t upper, lower, shade;
    bool operator==(const LidPlace&) const = default;
};
// Rows from the middle of an edge to where it ends, half a pixel across it, by how much of a step along the column is a
// step across it.
inline constexpr std::array<uint8_t, 65> SoftRows = [] {
    std::array<uint8_t, 65> rows{};
    for (int across = 0; across <= 64; ++across) rows[across] = uint8_t(across > 0 ? (32 + across - 1) / across : 32);
    return rows;
}();
// How steeply each lid meets its corners, in rows for a column. And by which part the eye of these lids is larger than
// the pattern of the pack: the widths of the line count in radii of its iris, as the lids do (sized.h).
struct LidSlopes {
    float upper_in, upper_out, lower_in, lower_out;
    float inner, outer;  // And the rows of the corners: a face moves them.
    EYES_MAY_BE_LARGER
};

/**
 * @brief The line along the lids. It lies outside the opening: from the edge of each lid outwards, as wide as the style
 * says at the two corners and in the middle, measured across the lid. Beyond a corner both lines run out into one
 * point, which goes on from the two lids. Where the lids have met the two lines are one, so a shut eye is a line.
 *
 * It is lit with the white of the eye, as all is that lies beside the iris: before the first blink there is none, and
 * after a key it goes out with the white.
 *
 * Only its outer edge is kept, at the places where the arcs of the lids are asked. It goes straight between them, and
 * its inner edge is that of the lid: a pixel at that edge has as much of the line as it has not of the eye.
 */
class LidLine {
public:
    static constexpr int Piece = 4;  // Columns from one place to the next.
    struct Edges {
        int upper, lower;  // The outer edges in the middle of a column, in steps from the top of the screen,
        int up, down;      // and how much of a step along the column is a step across each of them, 0..64.
    };
    // One of the outer edges in the columns of one piece, where it goes straight.
    struct Slant {
        int start, rise;       // Where it begins, and how far it goes to the next piece, in steps.
        int across;            // How much of a step along a column is a step across it, 0..64.
        int gap;               // The edge of the lid lies so many steps further in, at least.
    };

    // So much of the light, 0..1, in the colour of the style.
    void light(const Style& style, float light);
    // How much of its width the line of the lower lid has, for an upper lid that is so far on its way from its rest to
    // shut, 0..1: all of it up to the half of that way, and from there it falls to what the style leaves.
    static float share(const Style& style, float closed);
    // For lids that stand in another way: what their arcs say, from the first column of the screen on. The line of the
    // lower one has such a share of its width.
    void make(const Style& style, const LidPlace* lids, const LidSlopes& slopes, float share);
    // The lids have another style: what was made is of the old one.
    void forget()
    {
        _stale = true, _light = -1;
    }
    bool stale() const
    {
        return _stale;
    }
    Edges at(int column) const
    {
        const Place &here = _places[column / Piece], &next = _places[column / Piece + 1];
        const int part = 2 * (column % Piece) + 1;
        return {here.upper + (next.upper - here.upper) * part / (2 * Piece),
                here.lower + (next.lower - here.lower) * part / (2 * Piece), here.up, here.down};
    }
    // The one above the opening or the one below it, in the piece of a column, where a lid goes from one place to
    // another. Without a line it is the edge of the lid.
    Slant slant(int column, bool below, int from, int to, int across) const
    {
        const Place &here = _places[column / Piece], &next = _places[column / Piece + 1];
        if (here.lower <= here.upper) return {from, to - from, across, 0};
        if (below)
            return {here.lower, next.lower - here.lower, here.down, std::min(here.lower - from, next.lower - to)};
        return {here.upper, next.upper - here.upper, here.up, std::min(from - here.upper, to - next.upper)};
    }
    // Whether any of it lies in these rows.
    bool in(int top, int rows) const
    {
        return _light > 0 && top < _last && top + rows > _first;
    }
    // Puts it around the opening of these lids, when they have taken their light away: into the pixels of one half of
    // a strip, from the column `left` on.
    void draw(const Lids& lids, int top, int rows, int left, int width, uint16_t* pixels) const;

private:
    static constexpr int BandRows = 8;  // The rows of one call of draw().
    static constexpr int Parts    = 64;
    struct Place {
        int16_t upper, lower;
        uint8_t up, down;  // Of the piece that begins here.
        int16_t between;   // And there: a row between its two lines, all of the eye. Or Together, if there is none.
    };
    static constexpr int16_t Together = -1;
    // The columns with something of the line in a piece of rows: left of the middle of the eye, and right of it.
    struct Band {
        struct Run {
            int16_t from, to;
        };
        std::array<Run, 2> runs;
    };
    std::array<Place, (ScreenSize + Piece - 1) / Piece + 1> _places{};
    std::array<Band, ScreenSize / BandRows + 1> _bands{};
    std::array<uint16_t, Parts + 1>
        _tones{};     // So many parts of a pixel are the line. Not yet in the order of the panel.
    int _first  = 0;  // The rows with something of it.
    int _last   = 0;
    int _light  = 0;  // Of 256 parts.
    bool _stale = true;

    void add(uint16_t* pixel, int line) const;
    void side(const Lids& lids, bool below, int from, int to, int top, int end, int width, uint16_t* pixels) const;
};

/**
 * @brief The line of a build that has no style with one: nothing at all. These are only here to be named, and none of
 * them is ever called.
 */
struct NoLidLine {
    void light(const Style&, float)
    {
    }
    static float share(const Style&, float)
    {
        return 1.0f;
    }
    void make(const Style&, const LidPlace*, const LidSlopes&, float)
    {
    }
    void forget()
    {
    }
    bool stale() const
    {
        return false;
    }
    LidLine::Edges at(int) const
    {
        return {};
    }
    LidLine::Slant slant(int, bool, int from, int to, int across) const
    {
        return {from, to - from, across, 0};
    }
    bool in(int, int) const
    {
        return false;
    }
    void draw(const Lids&, int, int, int, int, uint16_t*) const
    {
    }
};

}  // namespace eyes
