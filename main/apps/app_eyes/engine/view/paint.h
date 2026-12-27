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
 * It lies over the finished skin, before the blood and the negative. Its tables are read a few times for a column, so
 * they are in the other memory, and so is its code: a picture with it costs time, and none of the fast memory.
 */
class Paint {
    EYES_WEARS_A_STYLE

public:
    // For one picture: the lids as they stand, and the tone that the skin around them has, Skin::step().
    void set(const Lids& lids, int tone);
    // Whether any of it lies in these rows.
    bool in(int top, int rows) const;
    // Paints it on the skin, into the pixels of one half of a strip, from the column `left` on.
    void draw(const Lids& lids, int top, int rows, int left, int width, uint16_t* pixels) const;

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
    // The columns with something of it in a piece of rows.
    struct Run {
        int16_t from, to;
    };
    // The parts that a paint leaves of each colour, of 256.
    struct Tint {
        int red = 256, green = 256, blue = 256;
    };

    Stroke _shade{}, _fold{};
    std::array<Run, ScreenSize / BandRows + 1> _runs{};
    Tint _shaded, _folded;
    const Lids* _lids = nullptr;  // What they are made from.
    uint32_t _made    = 0;
    bool _shown       = false;
    bool _shaped      = false;

    static Tint tint(const Rgb& paint, const Rgb& skin);
    void shade(const Lids& lids);
    void fold(const Lids& lids);
    void find(Stroke& stroke);
    static void lay(const Stroke& stroke, const Tint& tint, const Lids* around, int from, int to, int top, int end,
                    int width, uint16_t* pixels);
};

// The paint of the build. A build that has no style with some has an empty thing in its place.
struct NoPaint {
    void set(const Lids&, int)
    {
    }
    bool in(int, int) const
    {
        return false;
    }
    void draw(const Lids&, int, int, int, int, uint16_t*) const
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
