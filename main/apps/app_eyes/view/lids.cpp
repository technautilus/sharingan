/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "lids.h"
#include "fast_math.h"
#include "fast_memory.h"
#include <algorithm>
#include <cstring>

namespace eyes {

namespace {

constexpr float IrisRadius = Radius * feel::Size;
constexpr int Over         = 3 * Lids::Sub / 2;  // Closed, the lids lie this far over each other: no light is left between.
constexpr int LowerFollows = 102;                // Of 256: the lower lid goes so much of the way of the upper one.

// The rows of the lids of every pose at the left side of every column, in steps, and how far they go with a look that
// is one radius lower: all of it between the corners and nothing at them.
struct Poses {
    int16_t open_upper, open_lower, glare_upper, glare_lower, shut, follow;
};

constexpr float row(const Lid& lid, float u)
{
    const Outline& o  = UchihaEye;
    const float first = (lid.y1 - o.inner_y) / (lid.x1 - o.inner_x);
    const float flat  = (lid.y2 - lid.y1) / (lid.x2 - lid.x1);
    const float last  = (o.outer_y - lid.y2) / (o.outer_x - lid.x2);
    // The first line goes on until a turn adds the change to the next one.
    const auto turn = [&](float past) {
        if (past <= -lid.round) return 0.0f;
        if (past >= lid.round) return past;
        return (past + lid.round) * (past + lid.round) / (4.0f * lid.round);
    };
    return o.inner_y + first * (u - o.inner_x) + (flat - first) * turn(u - lid.x1) + (last - flat) * turn(u - lid.x2);
}

constexpr auto make_poses()
{
    std::array<Poses, ScreenSize + 1> all{};
    const auto steps = [](float radii) { return int16_t(std::clamp(radii * IrisRadius * Lids::Sub, -30000.0f, 30000.0f)); };
    for (int x = 0; x <= ScreenSize; ++x) {
        const Outline& o    = UchihaEye;
        const float u       = (x - Radius) / IrisRadius;
        const float place   = (u - o.inner_x) / (o.outer_x - o.inner_x);
        const float between = std::max(4.0f * place * (1.0f - place), 0.0f);
        all[x] = {steps(row(o.open_upper, u)),  steps(row(o.open_lower, u)), steps(row(o.glare_upper, u)),
                  steps(row(o.glare_lower, u)), steps(row(o.shut, u)),       steps(between * feel::LidFollow)};
    }
    return all;
}
constexpr std::array<Poses, ScreenSize + 1> AllPoses = make_poses();

// A pixel in the byte order of the panel with 0..32 parts of its light.
inline uint16_t dim(uint16_t pixel, uint32_t part)
{
    const uint32_t apart = (uint32_t(pixel) >> 3 | uint32_t(pixel) << 13) & 0x03E0FC1F;
    const uint32_t sum   = apart * part;
    return uint16_t((sum >> 2 & 0xE0F8) | (sum >> 18 & 0x1F07));
}

}  // namespace

Lids::Edges Lids::at(int column) const
{
    const Poses& pose = AllPoses[column];
    const int moved   = pose.follow * _down >> 8;
    int upper         = pose.open_upper + moved;
    int lower         = pose.open_lower + (moved * LowerFollows >> 8);
    upper += (pose.glare_upper - upper) * _glare >> 8;
    lower += (pose.glare_lower - lower) * _glare >> 8;
    const int over = Over * _closed >> 8;
    upper += ((pose.shut - upper) * _closed >> 8) + over;
    lower += ((pose.shut - lower) * _closed >> 8) - over;
    constexpr int Middle = ScreenSize / 2 * Sub;
    return {Middle + upper, Middle + lower};
}

void Lids::set(float closed, float glare, float down, int from, int to)
{
    _closed = int(256.0f * std::clamp(closed, 0.0f, 1.0f) + 0.5f);
    _glare  = int(256.0f * std::clamp(glare, 0.0f, 1.0f) + 0.5f);
    _down   = int(256.0f * down);
    _from   = std::clamp(from, 0, ScreenSize);
    _to     = std::clamp(to, _from, ScreenSize);
    // How much of a pixel is lit changes across the edge, and so more slowly along a column where the edge is steep.
    const auto across = [](int rise) {
        const float slope = rise * (1.0f / Sub);
        return uint8_t(Sub * inverse_root(1.0f + slope * slope));
    };
    int first = ScreenSize * Sub, last = 0;
    Edges here = at(_from);
    for (int x = _from; x < _to; ++x) {
        const Edges next = at(x + 1);
        Column& column   = _columns[x];
        column.upper     = int16_t((here.upper + next.upper) / 2);
        column.lower     = int16_t((here.lower + next.lower) / 2);
        column.up        = across(next.upper - here.upper);
        column.down      = across(next.lower - here.lower);
        if (column.lower > column.upper) {
            first = std::min(first, std::min(here.upper, next.upper));
            last  = std::max(last, std::max(here.lower, next.lower));
        }
        here = next;
    }
    _first = first / Sub - 1;
    _last  = last / Sub + 2;
}

FAST_CODE void Lids::draw(int top, int rows, int left, int width, uint16_t* pixels) const
{
    const int from = std::max(left, _from), to = std::min(left + width, _to);
    const int first = top * Sub, end = (top + rows) * Sub;
    for (int x = from; x < to; ++x) {
        const Column& edge = _columns[x];
        uint16_t* pixel    = pixels + (x - left);
        const int upper = edge.upper, lower = edge.lower;
        if (upper <= first - Sub && lower >= end + Sub) continue;  // All of it is lit.
        if (lower <= upper || upper >= end + Sub || lower <= first - Sub) {
            for (int row = 0; row < rows; ++row, pixel += width) *pixel = 0;
            continue;
        }
        for (int y = first + Sub / 2; y < end; y += Sub, pixel += width) {
            // Half of a pixel is lit whose middle is at the edge.
            const int above = (y - upper) * edge.up / Sub + Sub / 2;
            const int below = (lower - y) * edge.down / Sub + Sub / 2;
            const int part  = std::clamp(std::min(above, below), 0, Sub) / 2;
            if (part < 32) *pixel = dim(*pixel, part);
        }
    }
}

}  // namespace eyes
