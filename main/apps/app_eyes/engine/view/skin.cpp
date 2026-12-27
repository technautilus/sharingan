/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "skin.h"
#include "fast_math.h"
#include "fast_memory.h"
#include "panel.h"
#include <cmath>

namespace eyes {

namespace {

constexpr int Half  = ScreenSize / 2;
constexpr int Sub   = Lids::Sub;
constexpr int Piece = LidLine::Piece;

// A place on the screen from its middle, in halves of a pixel: so the middle of each pixel is a whole number.
constexpr int doubled(int place)
{
    return 2 * place + 1 - ScreenSize;
}
// Which row or column it is, counted from the middle of the screen to both sides.
constexpr int from_middle(int place)
{
    return place < Half ? Half - 1 - place : place - Half;
}

}  // namespace

void Skin::set(const Lids& lids, float white)
{
    const bool another = wear(lids);
    if (another || !_shaped) shape();
    const bool goes  = white < _white;
    const int wanted = !styles::has_skin(*_style) || goes ? 0 : int(Steps * std::clamp(white, 0.0f, 1.0f) + 0.5f);
    _white           = white;
    // The tones of two styles have the same numbers: between them there is the night, for a picture at least. Where the
    // last picture had no skin, that was it.
    const int next = another && _step > 0 ? 0 : _changed ? _step : wanted;
    _changed       = next != _step;
    _step          = next;
    if (_changed && _step > 0) mix();
}

void Skin::shape()
{
    _shaped = true;
    // The lengths of the style count in radii of the iris: of the eye's own, if it has a size of its own.
    const float radius = styles::iris_radius(*_style);
    const float rim = Radius, end = std::min(_style->skin_end * radius, rim);
    const float full = std::min(_style->skin_full * radius, end);
    const auto fill  = [](std::array<uint8_t, ScreenSize / 2>& columns, float radius) {
        for (int row = 0; row < Half; ++row) {
            const float down = row + 0.5f, room = radius * radius - down * down;
            columns[row] = uint8_t(room > 0.0f ? std::min(int(std::sqrt(room) + 0.5f), Half) : 0);
        }
    };
    fill(_full, full), fill(_end, end);
    int high = 0;
    while (high < Half && _end[high] > 0) ++high;
    _first = Half - high, _last = Half + high;
    // In halves of a pixel, as doubled() counts.
    _from           = int(4.0f * full * full);
    const float way = 4.0f * _style->skin_end * _style->skin_end * radius * radius - _from;
    _scale          = uint32_t(float(Fades << 20) / std::max(way, 1.0f * Fades));
}

void Skin::mix()
{
    // It falls off slowly at both ends, so that neither is seen as an edge. The tones go evenly over the square of the
    // distance, and the light over the distance itself.
    const float full = std::sqrt(float(_from)), last = std::sqrt(_from + float(Fades << 20) / _scale);
    const Rgb& skin = _style->skin;
    for (int i = 0; i <= Fades; ++i) {
        const float way   = std::sqrt(_from + float(i << 20) / _scale);
        const float part  = i == 0 ? 0.0f : (way - full) / std::max(last - full, 1.0f);
        const float light = i == Fades ? 0.0f : (1.0f - part * part * (3.0f - 2.0f * part)) * _step * (256.0f / Steps);
        const auto tone   = [&](int colour) { return uint32_t(colour * light); };
        for (int place = 0; place < 4; ++place)
            _tones[place][i] = pack(tone(skin.r), tone(skin.g), tone(skin.b), Thresholds[place]);
    }
}

FAST_CODE void Skin::draw(const Lids& lids, bool halo, int top, int rows, int left, int width, uint16_t* pixels) const
{
    if (!in(top, rows)) return;
    const int end = top + rows;
    // The tone of a pixel in the part that fades, or nearer.
    const auto index = [&](int square) {
        return square <= _from ? 0 : std::min(int(uint32_t(square - _from) * _scale >> 20), Fades);
    };
    // All of these columns, in every row, as far as the patch goes.
    const auto fill = [&](int from, int to) {
        for (int y = top; y < end; ++y) {
            const int row   = from_middle(y);
            const int first = std::max(from, Half - _end[row]), last = std::min(to, Half + _end[row]);
            if (first >= last) continue;
            const int even_from            = std::clamp(Half - _full[row], first, last),
                      even_to              = std::clamp(Half + _full[row], even_from, last);
            const uint16_t* const tones[2] = {_tones[2 * (y & 1)].data(), _tones[2 * (y & 1) + 1].data()};
            uint16_t* const line           = pixels + (y - top) * width - left;
            const auto fade                = [&](int x, int to) {
                int across = doubled(x), square = across * across + doubled(y) * doubled(y);
                for (; x < to; ++x) {
                    const uint16_t tone = tones[x & 1][index(square)];
                    line[x]             = halo ? sum(line[x], tone) : tone;
                    square += 4 * across + 4, across += 2;
                }
            };
            fade(first, even_from);
            int x = even_from;
            if (halo) {
                for (; x < even_to; ++x) line[x] = sum(line[x], tones[x & 1][0]);
            } else {
                if (x < even_to && (reinterpret_cast<uintptr_t>(line + x) & 2)) line[x] = tones[x & 1][0], ++x;
                // Two pixels at a time, with the compiler's own copy: std::memcpy is a call of a function on the watch.
                const uint32_t both = tones[x & 1][0] | uint32_t(tones[~x & 1][0]) << 16;
                for (; x + 2 <= even_to; x += 2)
                    __builtin_memcpy(__builtin_assume_aligned(line + x, 4), &both, sizeof(both));
                if (x < even_to) line[x] = tones[x & 1][0], ++x;
            }
            fade(even_to, last);
        }
    };
    // The columns of a piece in which an edge of the lids or of their line is near: pixel by pixel.
    const auto mixed = [&](int from, int to) {
        for (int x = from; x < to; ++x) {
            const LidLine::Edges rim  = lids.rim(x);
            const Lids::Edges eye     = lids.at(x);
            const Lids::Across across = lids.across(x);
            const auto part = [](int off, int across) { return std::clamp(off * across / Sub + Sub / 2, 0, Sub); };
            for (int y = top; y < end; ++y) {
                const int row = from_middle(y);
                if (x < Half - _end[row] || x >= Half + _end[row]) continue;
                // What the eye and its line have of the pixel, the skin has not.
                const int middle = y * Sub + Sub / 2;
                int taken        = 0;
                if (rim.lower > rim.upper)
                    taken = part(middle - rim.upper, rim.up) + part(rim.lower - middle, rim.down) - Sub;
                if (eye.lower > eye.upper)
                    taken = std::max(taken, std::min(part(middle - eye.upper, across.upper),
                                                     part(eye.lower - middle, across.lower)));
                if (taken >= Sub) continue;
                uint16_t* const pixel = pixels + (y - top) * width + (x - left);
                const uint16_t tone =
                    _tones[2 * (y & 1) + (x & 1)][index(doubled(x) * doubled(x) + doubled(y) * doubled(y))];
                *pixel = sum(*pixel, taken > 0 ? dimmed(tone, uint32_t(Sub - taken) >> 1) : tone);
            }
        }
    };
    int wide = 0;
    for (int y = top; y < end; ++y) wide = std::max<int>(wide, _end[from_middle(y)]);
    const int from = std::max(left, Half - wide), to = std::min(left + width, Half + wide);
    int begun = -1;  // The first column of a run in which there is nothing but skin.
    for (int x = from; x < to;) {
        const int next = std::min((x / Piece + 1) * Piece, to);
        // The edges go straight through a piece: what holds at both of its ends holds between them.
        const LidLine::Edges one = lids.rim(x), other = lids.rim(next - 1);
        const bool shut = one.lower <= one.upper && other.lower <= other.upper;
        const int up = SoftRows[std::min(one.up, other.up)], down = SoftRows[std::min(one.down, other.down)];
        const bool open = one.lower > one.upper && other.lower > other.upper;
        if (shut || end <= (std::min(one.upper, other.upper) >> 6) - up ||
            top > (std::max(one.lower, other.lower) >> 6) + down) {
            if (begun < 0) begun = x;
        } else {
            if (begun >= 0) fill(begun, x), begun = -1;
            const bool inside = open && top > (std::max(one.upper, other.upper) >> 6) + up &&
                                end <= (std::min(one.lower, other.lower) >> 6) - down;
            if (!inside) mixed(x, next);
        }
        x = next;
    }
    if (begun >= 0) fill(begun, to);
}

}  // namespace eyes
