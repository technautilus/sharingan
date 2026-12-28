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
 * streaks of it run down into the night, as far as the rim of the screen: first the one furthest to the right, and last
 * the one furthest to the left. The style says how many they are, one to four, where they stand, and in which colour.
 *
 * It is painted like a cel: one flat colour with a clean edge. A line of the night stays between the lid and the
 * blood, so that the edge of the lid is as clean a line as without it. It hangs from the lid and goes with it; the
 * streaks stand where they are, each in its own columns. So a strip of the night below the eye that a streak runs
 * through is the same in every picture: through() says so, and such a strip is drawn and sent once. Only the strips
 * with the blood at the lid, and those in which a streak ends, are work for a picture.
 *
 * The blood of a column is one piece, from a row to a row: so it is put column by column, on the finished strip.
 */
class Tears {
public:
    // So many has a style of the build at most.
    static constexpr int Streaks =
        styles::Live ? 4 : std::max_element(styles::All.begin(), styles::All.end(), [](const Style& a, const Style& b) {
                               return a.blood_streaks < b.blood_streaks;
                           })->blood_streaks;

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
    // The one furthest to the left breaks loose last. Those between are between the two in everything.
    static constexpr auto runs_of = [](const Style& style) {
        std::array<Streak, Streaks> runs{};
        for (int i = 0; i < style.blood_streaks; ++i) {
            const float part   = style.blood_streaks > 1 ? float(i) / float(style.blood_streaks - 1) : 1.0f;
            const auto between = [part](float left, float right) { return left * (1.0f - part) + right * part; };
            runs[i]            = {between(style.blood_left, style.blood_right),
                                  0.5f * between(style.blood_left_wide, style.blood_right_wide), between(0.30f, 0.14f),
                                  between(1.00f, 0.80f)};
        }
        return runs;
    };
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

    // The columns of each streak, from one and before another, and those of all the blood.
    struct Span {
        int from, to;
    };
    struct Streams {
        std::array<Streak, Streaks> runs;
        std::array<Span, Streaks> spans;
        int count;
    };
    static constexpr auto streams_of = [](const Style& style, float radius) {
        const auto column = [radius](float radii) {
            return std::clamp(int(Radius + radii * radius + 0.5f), 0, ScreenSize);
        };
        Streams all{runs_of(style), {}, style.blood_streaks};
        for (int i = 0; i < all.count; ++i)
            all.spans[i] = {column(all.runs[i].middle - all.runs[i].half),
                            column(all.runs[i].middle + all.runs[i].half)};
        return all;
    };
    // The streaks of each style of the build. An eye with a size of its own bleeds in radii of its own iris, as its
    // lids are.
    static constexpr auto StreamsOf = [] {
        std::array<Streams, std::tuple_size_v<decltype(styles::All)>> all{};
        for (std::size_t i = 0; i < all.size(); ++i)
            all[i] = streams_of(styles::All[i], IrisRadius * (1.0f + styles::larger(styles::All[i], styles::All[0])));
        return all;
    }();
    static constexpr const Streams& First = StreamsOf[0];
    static constexpr bool OneForAll = !styles::Live && !styles::Sized && styles::Alike<&Style::blood_streaks> &&
                                      styles::Alike<&Style::blood_left> && styles::Alike<&Style::blood_left_wide> &&
                                      styles::Alike<&Style::blood_right> && styles::Alike<&Style::blood_right_wide>;
    float irisRadius() const
    {
        if constexpr (styles::Sized) return styles::iris_radius(_lids->style());
        return IrisRadius;
    }
    // Those of the eye that bleeds now: it is the eye of the lids that set() was given. A style that comes while the
    // eye runs is none of those of the build: its streaks are counted when they are asked for.
    decltype(auto) streams() const
    {
        if constexpr (styles::Live)
            return streams_of(_lids->style(), irisRadius());
        else if constexpr (OneForAll)
            return (First);
        else
            return (StreamsOf[&_lids->style() - styles::All.data()]);
    }
    static constexpr int Beside =
        int(std::max(Inner.along, Outer.along) * IrisRadius) + 1;  // Columns of a bow at most.
    // The columns that any style of the build has blood in.
    static constexpr int From = [] {
        int from = styles::Live ? 0 : ScreenSize;
        for (const Streams& all : StreamsOf) from = std::min(from, std::max(all.spans[0].from - Beside, 0));
        return from;
    }();
    static constexpr int To = [] {
        int to = styles::Live ? ScreenSize : 0;
        for (const Streams& all : StreamsOf)
            to = std::max(to, std::min(all.spans[all.count - 1].to + Beside, ScreenSize));
        return to;
    }();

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
    using Tones                    = std::array<uint16_t, Lids::Sub + 1>;
    static constexpr auto tones_of = [](Rgb colour) {
        Tones tones{};
        for (int part = 0; part <= Lids::Sub; ++part) {
            const int r = colour.r * part / Lids::Sub >> 3, g = colour.g * part / Lids::Sub >> 2,
                      b = colour.b * part / Lids::Sub >> 3;
            const int c = r << 11 | g << 5 | b;
            tones[part] = uint16_t((c & 0xFF) << 8 | c >> 8);
        }
        return tones;
    };
    // All styles of the build have one colour of it: then its tones are a constant.
    static constexpr bool OneColour =
        !styles::Live && std::all_of(styles::All.begin(), styles::All.end(), [](const Style& one) {
            const Rgb a = one.blood_colour, b = styles::All[0].blood_colour;
            return a.r == b.r && a.g == b.g && a.b == b.b;
        });
    struct OneTone {
        static constexpr Tones all = tones_of(styles::All[0].blood_colour);
        static void set(Rgb)
        {
        }
    };
    struct OwnTones {
        Tones all{};
        void set(Rgb colour)
        {
            all = tones_of(colour);
        }
    };
    [[no_unique_address]] std::conditional_t<OneColour, OneTone, OwnTones> _tones;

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
