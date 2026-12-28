/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "eyeball.h"
#include "lids.h"
#include <array>
#include <cstdint>

namespace eyes {

// Of two colours of the panel, the lighter one in each of red, green and blue.
inline uint16_t lighter(uint16_t one, uint16_t other)
{
    const uint32_t a = __builtin_bswap16(one), b = __builtin_bswap16(other);
    return __builtin_bswap16(uint16_t(std::max(a & 0xF800, b & 0xF800) | std::max(a & 0x07E0, b & 0x07E0) |
                                      std::max(a & 0x001F, b & 0x001F)));
}

/**
 * @brief The halo of an eye that glows, where it lies in the night beyond the lids: the only light outside them.
 *
 * The halo is the light of the iris around it, strongest at the rim and gone within the HaloReach of the style. Most of
 * it lies on the eye, where Iris has it. This is what goes on past a lid: there it is as strong as the halo is at that
 * place, by the distance from the middle of the iris, and so it is brightest where a lid stands before the iris and
 * has gone before the corners. From the lid on it fades out within feel::HaloBeyond pixels, sooner where it is weak.
 * It begins well below the tone of the eye: so the edge of a lid is as clean a line as it is without the halo. Where
 * the eye is narrow there is less of it; a shut eye has none. It ends at the rim of the round screen.
 *
 * A line along the lids stands before it: then it begins where the line ends.
 *
 * It is light in the black, so it needs no mixing: a pixel is one look into a table of tones. It follows each lid
 * column by column: how far a pixel is from the lid is taken along its column, and made shorter where the lid is
 * steep there.
 */
class Halo {
public:
    // Once for a picture, when the lids have their pose: so much of the light, 0..1, in this colour, around the iris
    // of a ball that looks like this.
    void set(const Lids& lids, float light, Rgb colour, const Eyeball::Pose& look);
    // Whether any of it lies in these rows.
    bool in(int top, int rows) const
    {
        return top < _last && top + rows > _first;
    }
    // Puts it into the rows of one half of a strip, when the lids have taken their part of the light away: the pixels
    // of these rows, from the column `left` on.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const;

private:
    friend class Skin;  // It puts the light on itself: see Skin::glow().
    static constexpr int Steps    = 64;  // Tones from the lid to where the light ends,
    static constexpr int Before   = 4;   // and the first of them again, for the pixels that the edge of a lid runs through.
    static constexpr int BandRows = 8;   // The rows of one call of draw().
    static constexpr int Piece    = 8;   // Columns from one place where the distance from the iris is asked to the next,
    static constexpr int Far      = 16;  // and steps in a pixel of that distance.
    static constexpr int Tone     = 256;  // Parts of a tone,
    static constexpr int PerStep  = int(Tone * Steps / feel::HaloBeyond + 0.5f);  // and so many in a pixel across the light.
    // What a column needs to know of a lid that crosses it, by how much of a step along the column is a step across
    // the edge there, 0..Lids::Sub: the watch is slow at dividing, so it is done here, once.
    struct Slope {
        uint16_t soft;     // The edge of a lid is soft for half a pixel across it: so many steps along the column.
        uint16_t step;     // Parts of a tone from one row to the next: fewer where the lid is steep,
        uint32_t inverse;  // and 2^24 over that.
    };
    static constexpr std::array<Slope, Lids::Sub + 1> Slopes = [] {
        std::array<Slope, Lids::Sub + 1> slopes{};
        for (int across = 1; across <= Lids::Sub; ++across) {
            const int step = PerStep * across / Lids::Sub > 1 ? PerStep * across / Lids::Sub : 1;
            slopes[across] = {uint16_t((Lids::Sub / 2 * Lids::Sub + across - 1) / across), uint16_t(step),
                              uint32_t((1 << 24) / step)};
        }
        slopes[0] = slopes[1];
        return slopes;
    }();
    // The light at one lid in one column: the rows that have some, and how many of them the edge of the lid runs
    // through, next to the eye; the tone of the first row, and the step to the next one, both in 1/256 of a tone.
    struct Side {
        int16_t from;
        uint8_t rows, soft;
        int16_t tone, step;
    };
    struct Column {
        Side above, below;
    };
    // The columns that have light in a piece of rows, above the eye or below it: those of the one flank of the lid,
    // and those of the other one.
    struct Band {
        struct Run {
            int16_t from, to;
        };
        std::array<Run, 2> above, below;
    };
    std::array<Column, ScreenSize> _columns;
    std::array<Band, ScreenSize / BandRows + 1> _bands;
    // For the four places of a pixel in the pattern of thresholds.
    std::array<std::array<uint16_t, Before + Steps>, 4> _tones;
    int _first = 0;  // The rows with light.
    int _last  = 0;
    int _part  = -1;  // What the tones are made for: so much of the light, of 256 parts, in this colour.
    Rgb _colour{};
    // And beyond a lid with so much of the light of the style. A build whose styles all say the same holds nothing for
    // it.
    struct Same {
        constexpr Same& operator=(float)
        {
            return *this;
        }
        constexpr bool operator==(float) const
        {
            return true;
        }
    };
    [[no_unique_address]] std::conditional_t<styles::Alike<&Style::halo_night>, Same, float> _night{};
    int _lit   = 0;   // So many of the tones are not black.
    // What the columns are made for.
    const Lids* _lids = nullptr;
    uint32_t _made    = 0;
    Eyeball::Pose _look{};
};

}  // namespace eyes
