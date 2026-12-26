/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "halo.h"
#include "fast_memory.h"
#include "panel.h"
#include <algorithm>
#include <array>

namespace eyes {

namespace {

constexpr int Sub = Lids::Sub;

// The row that holds a place, which is given in steps from the top of the screen and may lie above it.
constexpr int row_of(int steps)
{
    return (steps >= 0 ? steps : steps - (Sub - 1)) / Sub;
}

// Of two colours of the panel, the lighter one in each of red, green and blue.
inline uint16_t lighter(uint16_t one, uint16_t other)
{
    const uint32_t a = __builtin_bswap16(one), b = __builtin_bswap16(other);
    return __builtin_bswap16(uint16_t(std::max(a & 0xF800, b & 0xF800) | std::max(a & 0x07E0, b & 0x07E0) |
                                      std::max(a & 0x001F, b & 0x001F)));
}

}  // namespace

void Halo::set(const Lids& lids, float light, Rgb colour)
{
    const int part = int(256.0f * std::clamp(light, 0.0f, 1.0f));
    if (part == 0) {
        _first = _last = 0;
        _lids          = nullptr;
        return;
    }
    if (part != _part || colour.r != _colour.r || colour.g != _colour.g || colour.b != _colour.b) {
        _part   = part;
        _colour = colour;
        // The light falls off fast at first and runs out softly. The pixels that an edge runs through get the first
        // tone, and are no lighter for it than the lid leaves them.
        int lit = 0;
        for (int i = 0; i < int(_tones[0].size()); ++i) {
            const int left     = std::min(Steps - (i - Before), Steps);
            const uint32_t now = uint32_t(feel::HaloLight * part * left * left) * 256u / (Steps * Steps);  // Of 65536.
            const uint32_t r = colour.r * now >> 8, g = colour.g * now >> 8, b = colour.b * now >> 8;
            for (int place = 0; place < 4; ++place) {
                _tones[place][i] = pack(r, g, b, Thresholds[place]);
                if (_tones[place][i] != 0) lit = i + 1 - Before;
            }
        }
        // The last tones are black on the panel: the light ends before them.
        if (lit != _lit) _lids = nullptr;
        _lit = lit;
    }
    // Where it lies follows from the lids, and from where its light ends.
    if (&lids == _lids && lids.made() == _made) return;
    _lids = &lids;
    _made = lids.made();

    const int from = lids.left(), to = lids.right();
    for (Band& band : _bands) band = {};
    constexpr int Full   = Steps * Tone;
    const int end_tone   = std::max(_lit, 0) * Tone;
    constexpr int Open   = int(feel::HaloOpen * Sub);
    constexpr int Beside = int(feel::HaloBeside);
    // How much light the eye has to give in each column: all of it where it is open far enough, 0..255.
    std::array<uint8_t, ScreenSize> gives;
    for (int x = from; x < to; ++x) {
        const Lids::Edges edges = lids.at(x);
        gives[x] = uint8_t(std::clamp(edges.lower - edges.upper, 0, Open) * 255 / Open);
    }
    const auto given = [&](int x) { return x >= from && x < to ? int(gives[x]) : 0; };
    // A lid rises and falls: the columns with light in a piece of rows are those of one flank, or of both. From a
    // column to the next one only a piece or two get their light or lose it, and only those are told: a flank begins
    // in this column, or it has ended before it. The second flank goes on over what lies between it and the last
    // column with light.
    struct Pieces {
        unsigned from = 0, to = 0;  // The pieces in which a column has light at a lid: from one, before another.
    };
    // Each of the pieces that are among the first and not among the others.
    const auto apart = [](Pieces all, Pieces other, const auto& each) {
        for (unsigned band = all.from; band < std::min(all.to, other.from); ++band) each(band);
        for (unsigned band = std::max(all.from, other.to); band < all.to; ++band) each(band);
    };
    const auto flanks = [&](std::array<Band::Run, 2> Band::* runs, Pieces& had, Pieces has, int x) {
        if (has.from == had.from && has.to == had.to) return;  // As in most columns.
        apart(had, has, [&](unsigned band) {
            std::array<Band::Run, 2>& in      = _bands[band].*runs;
            (in[1].to > 0 ? in[1] : in[0]).to = int16_t(x);
        });
        apart(has, had, [&](unsigned band) {
            std::array<Band::Run, 2>& in = _bands[band].*runs;
            Band::Run& run               = in[0].to > 0 ? in[1] : in[0];
            if (run.to == 0) run.from = int16_t(x);
            run.to = int16_t(x + 1);
        });
        had = has;
    };
    Pieces above, below;  // Of the column before this one.
    int first = ScreenSize, last = 0;
    int sum = 0;  // Of what the columns beside this one give, on both sides.
    for (int x = from - Beside; x < from + Beside; ++x) sum += given(x);
    for (int x = from; x < to; ++x) {
        sum += given(x + Beside);
        const int light = sum / (2 * Beside + 1);
        sum -= given(x - Beside);
        Column& column = _columns[x] = {};
        if (light == 0) {
            flanks(&Band::above, above, {}, x);
            flanks(&Band::below, below, {}, x);
            continue;
        }
        // With less light the halo begins further down its tones: it is darker, and ends sooner.
        const int narrow = Full - Full * light / 255;
        const auto side  = [&](Side& side, int edge, int cosine, bool below) {
            // The middle of a row lies half a pixel below its top. The row next to the eye is the last one that
            // the lid does not light in full, and the lid leaves some light in the rows from there to the first one
            // that it does not light at all.
            const Slope& slope = Slopes[cosine];
            const int soft = slope.soft, step = slope.step;
            const int near  = below ? row_of(edge - soft - Sub / 2) + 1 : row_of(edge + soft - Sub / 2 - 1);
            const int clear = below ? row_of(edge + soft - Sub / 2 - 1) + 1 : row_of(edge - soft - Sub / 2);
            // Its tone, from how far its middle lies outside the edge, across it. Then row by row, as long as the
            // tones are not black.
            const int away = (below ? near * Sub + Sub / 2 - edge : edge - near * Sub - Sub / 2) * cosine / Sub;
            const int tone = std::max(narrow + away * PerStep / Sub, -Before * Tone);
            if (tone >= end_tone) return Pieces{};
            int rows = int(uint64_t(end_tone - tone) * slope.inverse >> 24);
            while (tone + rows * step < end_tone) ++rows;
            rows = std::min(rows, 255);
            int begin = below ? near : near - rows + 1, first_tone = below ? tone : tone + (rows - 1) * step;
            const int end = std::min(begin + rows, ScreenSize), each = below ? step : -step;
            if (begin < 0) first_tone -= begin * each, begin = 0;
            if (begin >= end) return Pieces{};
            const int mixed = std::clamp(below ? clear - begin : end - 1 - clear, 0, end - begin);
            side  = {int16_t(begin), uint8_t(end - begin), uint8_t(mixed), int16_t(first_tone), int16_t(each)};
            first = std::min(first, begin), last = std::max(last, end);
            return Pieces{unsigned(begin / BandRows), unsigned((end - 1) / BandRows + 1)};
        };
        const Lids::Edges edges = lids.at(x);
        if (edges.lower > edges.upper) {
            const Lids::Across across = lids.across(x);
            flanks(&Band::above, above, side(column.above, edges.upper, across.upper, false), x);
            flanks(&Band::below, below, side(column.below, edges.lower, across.lower, true), x);
        } else {
            // Beyond a corner the lids have met: the light goes on around the point where they did.
            const int point = (edges.upper + edges.lower) / 2;
            flanks(&Band::above, above, side(column.above, point, Sub, false), x);
            flanks(&Band::below, below, side(column.below, point, Sub, true), x);
        }
    }
    flanks(&Band::above, above, {}, to);
    flanks(&Band::below, below, {}, to);
    _first = std::min(first, last);
    _last  = last;
}

FAST_CODE void Halo::draw(int top, int rows, int left, int width, uint16_t* pixels) const
{
    if (!in(top, rows)) return;
    const Band& band = _bands[top / BandRows];
    const int end    = top + rows;
    for (int below = 0; below < 2; ++below) {
        for (const Band::Run& run : below ? band.below : band.above) {
            const int from = std::max<int>(run.from, left), to = std::min<int>(run.to, left + width);
            for (int x = from; x < to; ++x) {
                const Side& side = below ? _columns[x].below : _columns[x].above;
                int y            = std::max<int>(side.from, top);
                const int until  = std::min<int>(side.from + side.rows, end);
                if (y >= until) continue;
                // A column is one place in the pattern of thresholds in its even rows, and another in its odd ones.
                const uint16_t* const tones[2] = {_tones[x & 1].data() + Before, _tones[2 + (x & 1)].data() + Before};
                const int step                 = side.step;
                int tone                       = side.tone + (y - side.from) * step;
                uint16_t* pixel                = pixels + (y - top) * width + (x - left);
                // All its pixels are black, but for those next to the eye, in which the lid has left some light:
                // there the lighter of the two stays.
                const int mixed_from = below ? side.from : side.from + side.rows - side.soft;
                const int mixed_to   = below ? side.from + side.soft : side.from + side.rows;
                const auto plain     = [&](int to) {
                    for (; y < to; ++y, pixel += width, tone += step) *pixel = tones[y & 1][tone >> 8];
                };
                plain(std::min(mixed_from, until));
                for (const int to = std::min(mixed_to, until); y < to; ++y, pixel += width, tone += step) {
                    *pixel = lighter(*pixel, tones[y & 1][tone >> 8]);
                }
                plain(until);
            }
        }
    }
}

}  // namespace eyes
