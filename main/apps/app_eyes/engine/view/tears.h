/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include "../model/pose.h"
#include "lids.h"
#include <algorithm>
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief Tears of blood: what an eye sheds that has paid for its power. The blood wells up along the lower lid, and
 * two streaks of it run down into the night, as far as the rim of the screen: first the one nearer to the outer
 * corner, then the one nearer to the inner corner.
 *
 * It is painted like a cel: one flat dark red with a clean edge. A line of the night stays between the lid and the
 * blood, so that the edge of the lid is as clean a line as without it. It hangs from the lid and goes with it; the
 * streaks stand where they are, each in its own columns. So a strip of the night below the eye that a streak runs
 * through is the same in every picture: through() says so, and such a strip is drawn and sent once. Only the strips
 * with the blood at the lid, and those in which a streak ends, are work for a picture.
 *
 * The blood of a column is one piece, from a row to a row: so it is put column by column, on the finished strip.
 */
class Tears {
public:
    static constexpr int Streaks = 2;

    // Once for a picture, when the lids have their pose over the whole screen: how far the blood has come. None of
    // it is no blood.
    void set(const Lids& lids, Flow blood);
    // Whether any of it lies in these rows.
    bool in(int top, int rows) const
    {
        return top < _last && top + rows > _first;
    }
    // The streaks that run through all of these rows, each a bit, if nothing else of the blood lies in them: then
    // these rows are the same in every picture that has these streaks. Below zero if something of it begins, ends or
    // hangs from the lid in them.
    int through(int top, int rows) const;
    // Puts it into the rows of one half of a strip, when all the light is in them: the pixels of these rows, from the
    // column `left` on.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const
    {
        if (in(top, rows)) paint(top, rows, left, width, pixels);
    }

private:
    // The radius of the iris in pixels: of the pattern of the pack. No eye of the pack is larger.
    static constexpr float IrisRadius = Radius * LargestSize;
    // Where a streak runs: its middle, in radii of the iris from the middle of the eye, and half of its width. And
    // the part of the way of the blood in which it runs from the lid to the rim.
    struct Streak {
        float middle, half;
        float from, to;
    };
    // The streak nearer to the inner corner is the thinner one, and breaks loose later.
    static constexpr std::array<Streak, Streaks> Runs = {{{-1.12f, 0.13f, 0.30f, 1.00f}, {1.42f, 0.17f, 0.14f, 0.80f}}};
    static constexpr float Welled  = 0.14f;  // In this first part of its way the blood wells up along the lid.
    static constexpr float Slow    = 0.35f;  // A streak breaks loose at this part of the speed that it has in the end.
    static constexpr float LidLine = 3.0f;   // Pixels of the night between the lid and the blood.
    static constexpr float Thin    = 0.06f;  // Radii: the blood along the lid, between the streaks, is so thick.
    // A streak leaves the lid in a soft bow at each side, as wide as a drop that hangs there: so far along the lid,
    // and so far down the streak. The first bow looks to the other streak, and the second one away from it.
    struct Bow {
        float along, deep;
    };
    static constexpr Bow Inner = {0.30f, 0.26f};
    static constexpr Bow Outer = {0.16f, 0.22f};
    // Dark, and more brown than the red of the iris: it must not glow.
    static constexpr Rgb Colour = {126, 10, 14};

    // The columns of each streak, from one and before another, and those of all the blood.
    struct Span {
        int from, to;
    };
    static constexpr auto Around = [](float radius) {
        const auto column = [radius](float radii) {
            return std::clamp(int(Radius + radii * radius + 0.5f), 0, ScreenSize);
        };
        std::array<Span, Streaks> spans{};
        for (int i = 0; i < Streaks; ++i)
            spans[i] = {column(Runs[i].middle - Runs[i].half), column(Runs[i].middle + Runs[i].half)};
        return spans;
    };
    static constexpr std::array<Span, Streaks> Spans = Around(IrisRadius);
    // An eye with a size of its own bleeds in radii of its own iris, as its lids are: nearer to the middle, in
    // columns that are among those of the pack. The streaks of each style of the build, and what the eye that
    // bleeds now has: it is the eye of the lids that set() was given.
    static constexpr auto SpansOf = [] {
        std::array<std::array<Span, Streaks>, std::tuple_size_v<decltype(styles::All)>> all{};
        for (std::size_t i = 0; i < all.size(); ++i) {
            all[i] = Around(IrisRadius * (1.0f + styles::larger(styles::All[i], styles::All[0])));
        }
        return all;
    }();
    float irisRadius() const
    {
        if constexpr (styles::Sized) return styles::iris_radius(_lids->style());
        return IrisRadius;
    }
    // A style that comes while the eye runs is none of those of the build: its streaks are counted when they are asked for.
    decltype(auto) streaks() const
    {
        if constexpr (styles::Live) return Around(irisRadius());
        else return (SpansOf[&_lids->style() - styles::All.data()]);
    }
    static constexpr int Beside =
        int(std::max(Inner.along, Outer.along) * IrisRadius) + 1;  // Columns of a bow at most.
    static constexpr int From = std::max(Spans[0].from - Beside, 0);
    static constexpr int To   = std::min(Spans[Streaks - 1].to + Beside, ScreenSize);

    // The blood of a column: from a row to a row, in steps of Lids::Sub from the top of the screen.
    struct Column {
        int16_t top, bottom;
    };
    // What a streak is in the rows of a picture.
    struct Run {
        int16_t first, last;  // The rows in which something of it is,
        int16_t whole_from;   // and those in which it is nothing but its full width: from here on,
        int16_t whole_to;     // and before this row.
    };
    // The colour with 0..Lids::Sub parts of its light, as the panel gets it: for the pixels that an edge runs through.
    static constexpr std::array<uint16_t, Lids::Sub + 1> Tones = [] {
        std::array<uint16_t, Lids::Sub + 1> tones{};
        for (int part = 0; part <= Lids::Sub; ++part) {
            const int r = Colour.r * part / Lids::Sub >> 3, g = Colour.g * part / Lids::Sub >> 2,
                      b = Colour.b * part / Lids::Sub >> 3;
            const int c = r << 11 | g << 5 | b;
            tones[part] = uint16_t((c & 0xFF) << 8 | c >> 8);
        }
        return tones;
    }();

    std::array<Column, To - From> _columns{};
    std::array<Run, Streaks> _runs{};
    int _first = 0;  // The rows with blood.
    int _last  = 0;
    int _hung  = 0;  // Before this row the blood between the streaks ends: below it there are only streaks.
    // What all of this is made for.
    Flow _blood{0.0f, 0.0f};
    const Lids* _lids = nullptr;
    uint32_t _made    = 0;

    void paint(int top, int rows, int left, int width, uint16_t* pixels) const;
};

}  // namespace eyes
