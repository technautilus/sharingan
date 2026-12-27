/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "fast_memory.h"
#include "lids.h"
#include "skin.h"
#include <algorithm>
#include <array>
#include <cstdint>

namespace eyes {

namespace styles {
// Whether a style has a shade around the line of its lids, and whether it has a fold above the upper one. Both are
// painted on the skin: without a skin there is only the night, and none of them.
constexpr bool has_shade(const Style& style)
{
    return has_skin(style) &&
           (style.upper_shade_in > 0.0f || style.upper_shade > 0.0f || style.upper_shade_out > 0.0f ||
            style.lower_shade_in > 0.0f || style.lower_shade > 0.0f || style.lower_shade_out > 0.0f);
}
constexpr bool has_fold(const Style& style)
{
    return has_skin(style) && style.fold > 0.0f;
}
// Whether any style of the build has one of them. A watch without has nothing of what follows.
inline constexpr bool Painted =
    Live || std::any_of(All.begin(), All.end(), [](const Style& style) { return has_shade(style) || has_fold(style); });
}  // namespace styles

/**
 * @brief What is painted on the skin around the eye, and moves with the lids: the shade, a band along the outside of
 * their line in a colour of its own, and the fold, a thin line in the colour of that line above the upper lid.
 *
 * The shade is as wide as the style says at the two corners and half way between them, for each lid. Beyond a corner
 * it goes on as far as the style says, and is round at its end. The fold keeps its distance from the line of the upper
 * lid, from its first column to its last one, and thins out at both ends: so it lies above an open eye and over a shut
 * one. All of these are measured straight up and down, whatever the slope of the lid is.
 *
 * It is paint and no light: a pixel keeps the part of each colour that the paint has of the skin. So it is there and
 * gone with the skin, and a halo that lies on the skin is seen through it. It cannot be lighter than the skin.
 *
 * It lies over the finished skin, before the blood and the negative. Most of it is an area: the skin says for each
 * piece of the line in which rows there is nothing but skin, and in which there is none (Skin::Near). So it fills the
 * ones, passes over the others, and asks column by column only where an edge runs. Its tables and its code are in the
 * other memories: a picture with it costs time, and none of the fast memory.
 */
class Paint {
    EYES_WEARS_A_STYLE

public:
    // For one picture: the lids as they stand, and the skin around them, which is ready for this picture.
    void set(const Lids& lids, const Skin& skin);
    // Whether any of it lies in these rows.
    bool in(int top, int rows) const;
    // What a strip with some of it is, that would be `night` without the skin. As long as the lids stand still it
    // stays, on a skin in its full tone with nothing else on it, and then it says another number: so it has to be
    // compared with the picture before, and with no older one.
    Ground ground(Ground night, const Skin& skin) const
    {
        constexpr unsigned Turns = 32;
        static_assert(Skin::Numbers + Turns <= 255, "a number for a strip is a byte");
        if (night != Ground::Night || skin.step() < Skin::Steps) return Ground::None;
        return Ground(Skin::Numbers + 1 + _turn % Turns);
    }
    // Paints it on the skin, into the pixels of one half of a strip, from the column `left` on. With a halo in these
    // rows no two pixels of the skin need be alike.
    void draw(const Lids& lids, const Skin& skin, bool halo, int top, int rows, int left, int width,
              uint16_t* pixels) const;

private:
    static constexpr int Piece    = LidLine::Piece;
    static constexpr int BandRows = 8;  // The rows of one call of draw().
    static constexpr int Places   = (ScreenSize + Piece - 1) / Piece + 1;
    // Its upper and its lower edge where the arcs of the lids are asked, in steps from the top of the screen, and how
    // much of a step along the column is a step across each in the piece that begins there. They go straight between.
    struct Place {
        int16_t top, bottom;
        uint8_t up, down;
    };
    using Stroke = std::array<Place, Places>;
    // The rows of the piece that begins there: it has nothing before `from` and from `to` on, and all from `full_from`
    // on and before `full_to`. And half a pixel across each of its edges, in steps along the column.
    struct Rows {
        int16_t from, full_from, full_to, to;
        int16_t high, low;
    };
    using Reach = std::array<Rows, Places>;
    // The columns with something of it in a piece of rows.
    struct Run {
        int16_t from, to;
    };
    // The parts that a paint leaves of each colour, of 256.
    struct Tint {
        int red = 256, green = 256, blue = 256;
    };
    // The columns in which the skin has its full tone, and what that is in the paint, by the pattern of thresholds.
    struct Even {
        int from, to;
        const uint16_t* tones;
    };
    // An edge in one piece: where it begins and how far it goes, in steps, how much of a step along the column is one
    // across it, and half a pixel across it. The paint lies below or above it, and has its pixels as a whole or in
    // parts.
    struct Side {
        int start, rise, across, soft;
        bool below, whole;
    };

    Stroke _shade{}, _fold{};
    Reach _shade_rows{}, _fold_rows{};
    std::array<uint16_t, 4> _tones{};  // The skin in its full tone, in the shade: by the pattern of thresholds.
    std::array<Run, ScreenSize / BandRows + 1> _runs{};
    Tint _shaded, _folded;
    const Lids* _lids = nullptr;  // What they are made from.
    uint32_t _made    = 0;
    unsigned _turn    = 0;  // How often they were made.
    bool _shown       = false;
    bool _shaped      = false;

    static Tint tint(const Rgb& paint, const Rgb& skin);
    void shade(const Lids& lids);
    void fold(const Lids& lids);
    void find(Stroke& stroke, Reach& reach);
    // One stroke in these columns and rows. What the eye and its line have of them is left alone, if these lids are
    // given.
    static void lay(const Stroke& stroke, const Reach& reach, const Tint& tint, const Lids* around, const Skin& skin,
                    const Even& even, int from, int to, int top, int end, int width, uint16_t* pixels);
    static void area(const Tint& tint, const Even& even, int from, int to, int top, int end, int width,
                     uint16_t* pixels);
    static void side(const Side& edge, const Tint& tint, const Even& even, int from, int to, int top, int end,
                     int width, uint16_t* pixels);
    static uint16_t partly(uint16_t pixel, const Tint& tint, int has);
    static void edge(const Place* places, const Rows& rows, const Tint& tint, const Lids* around, int from, int to,
                     int top, int end, int width, uint16_t* pixels);
};

// The paint of the build. A build that has no style with some has an empty thing in its place.
struct NoPaint {
    void set(const Lids&, const NoSkin&)
    {
    }
    void set(const Lids&, const Skin&)
    {
    }
    bool in(int, int) const
    {
        return false;
    }
    template <typename ItsSkin>
    Ground ground(Ground night, const ItsSkin&) const
    {
        return night;
    }
    void draw(const Lids&, const NoSkin&, bool, int, int, int, int, uint16_t*) const
    {
    }
    void draw(const Lids&, const Skin&, bool, int, int, int, int, uint16_t*) const
    {
    }
    NoPaint* operator->()
    {
        return this;
    }
    const NoPaint* operator->() const
    {
        return this;
    }
};
inline auto paint_of_the_build()
{
    if constexpr (styles::Painted)
        return make_slow<Paint>();
    else
        return NoPaint{};
}

}  // namespace eyes
