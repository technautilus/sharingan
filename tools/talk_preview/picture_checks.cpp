/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "picture_checks.h"
#include <view/theme.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>

namespace theme = talk::theme;

namespace preview {
namespace {

constexpr int Size       = theme::ScreenSize;
constexpr int Region     = 32;
constexpr int TextTop    = theme::VisualY + theme::VisualRadius;
constexpr int LitLevel   = 24;  // Of 255. Darker than this cannot be seen next to anything else.
constexpr int EdgeMargin = 4;
constexpr int MaxDrift   = 8;

// A region or a screen that is darker than this counts as if it had this much light, so that something faint may
// appear at once: a sixth of a white region, a hundredth of a white screen.
constexpr float FaintRegion = 40.0f * Region * Region;
constexpr float FaintScreen = 0.01f * 255 * Size * Size;

// A region above this is compared again with motion taken into account.
constexpr float WorthSearching = 0.15f;
// The fastest spring of the theme goes 18% of its way in one frame: 11 pixels when the visual grows by all of its 60.
// Text has only a short way to go.
constexpr int VisualMotion = 12;
constexpr int TextMotion   = 4;

struct Pixel {
    uint8_t r, g, b;

    int light() const
    {
        return std::max({r, g, b});
    }
};

Pixel unpack(uint16_t pixel)
{
    const int r = pixel >> 11, g = (pixel >> 5) & 63, b = pixel & 31;
    return {uint8_t(r << 3 | r >> 2), uint8_t(g << 2 | g >> 4), uint8_t(b << 3 | b >> 2)};
}

int difference(uint16_t a, uint16_t b)
{
    if (a == b) return 0;
    const Pixel p = unpack(a), q = unpack(b);
    return std::max({std::abs(p.r - q.r), std::abs(p.g - q.g), std::abs(p.b - q.b)});
}

// Of the region at (x, y) in "a" to the one at (x + dx, y + dy) in "b". Stops at "enough".
int region_difference(const Screen& a, const Screen& b, int x, int y, int dx, int dy, int enough)
{
    int sum = 0;
    for (int row = 0; row < Region && sum < enough; ++row) {
        const uint16_t* p = a.data() + (y + row) * Size + x;
        const uint16_t* q = b.data() + (y + row + dy) * Size + x + dx;
        for (int i = 0; i < Region; ++i) sum += difference(p[i], q[i]);
    }
    return sum;
}

// What is left when the region may have come from, or gone to, a place nearby.
int moved_difference(const Screen& a, const Screen& b, int x, int y, int reach, int still)
{
    int best      = still;
    const auto at = [&](int dx, int dy) {
        if (x + dx < 0 || y + dy < 0 || x + dx + Region > Size || y + dy + Region > Size) return;
        best = std::min(best, region_difference(a, b, x, y, dx, dy, best));
    };
    // From the middle outwards, because most things move little and a good start makes the rest quick.
    for (int ring = 1; ring <= reach; ++ring) {
        for (int i = -ring; i <= ring; ++i) {
            at(i, -ring);
            at(i, ring);
            at(-ring, i);
            at(ring, i);
        }
    }
    return best;
}

float region_light(const Screen& screen, int x, int y)
{
    int sum = 0;
    for (int row = y; row < y + Region; ++row) {
        for (int i = x; i < x + Region; ++i) sum += unpack(screen[row * Size + i]).light();
    }
    return sum;
}

float edge_distance(int x, int y)
{
    return Size / 2.0f - std::hypot(x + 0.5f - Size / 2.0f, y + 0.5f - Size / 2.0f);
}

}  // namespace

Change find_change(const Screen& before, const Screen& after, Part part)
{
    Change change;
    if (before == after) return change;
    float moved = 0, light_before = 0, light_after = 0;

    const auto compare = [&](int x, int y, int reach) {
        const float old  = region_light(before, x, y);
        const float now  = region_light(after, x, y);
        const float full = std::max({old, now, FaintRegion});
        light_before += old;
        light_after += now;
        if (reach == 0) return;

        int left_over = region_difference(before, after, x, y, 0, 0, INT32_MAX);
        if (left_over > WorthSearching * full) {
            // Both ways, or something that vanishes would be explained by the black next to it.
            left_over = std::max(moved_difference(after, before, x, y, reach, left_over),
                                 moved_difference(before, after, x, y, reach, left_over));
        }
        moved += left_over;
        if (left_over / full > change.region) {
            change.region = left_over / full;
            change.x      = x + Region / 2;
            change.y      = y + Region / 2;
        }
    };
    for (int left = 0; left < Size; left += Region) {
        const int x = std::min(left, Size - Region);
        for (int y = 0; y < TextTop; y += Region)
            compare(x, std::min(y, TextTop - Region), part == Part::Text ? 0 : VisualMotion);
        for (int y = TextTop; y < Size; y += Region)
            compare(x, std::min(y, Size - Region), part == Part::Visual ? 0 : TextMotion);
    }
    change.whole = moved / std::max({light_before, light_after, FaintScreen});
    return change;
}

int count_outside(const Screen& screen)
{
    // For each row, how many pixels on either side must be dark.
    static const auto Margins = [] {
        std::array<int, Size> margins{};
        for (int y = 0; y < Size; ++y) {
            while (margins[y] < Size / 2 && edge_distance(margins[y], y) < EdgeMargin) ++margins[y];
        }
        return margins;
    }();
    int count = 0;
    for (int y = 0; y < Size; ++y) {
        const uint16_t* row = screen.data() + y * Size;
        for (int x = 0; x < Margins[y]; ++x) {
            count += (unpack(row[x]).light() > LitLevel) + (unpack(row[Size - 1 - x]).light() > LitLevel);
        }
    }
    return count;
}

int count_different(const Screen& a, const Screen& b)
{
    int count = 0;
    for (std::size_t i = 0; i < a.size(); ++i) count += a[i] != b[i];
    return count;
}

int compare_text(const Screen& a, const Screen& b)
{
    int best = INT32_MAX;
    for (int dy = -MaxDrift; dy <= MaxDrift && best > 0; ++dy) {
        for (int dx = -MaxDrift; dx <= MaxDrift && best > 0; ++dx) {
            int count = 0;
            for (int y = TextTop + MaxDrift; y < Size - MaxDrift && count < best; ++y) {
                for (int x = MaxDrift; x < Size - MaxDrift; ++x) {
                    // One step of RGB565 may come from a spring that stops just before its target.
                    count += difference(a[y * Size + x], b[(y + dy) * Size + x + dx]) > 9;
                }
            }
            best = std::min(best, count);
        }
    }
    return best;
}

float total_light(const Screen& screen)
{
    float sum = 0;
    for (const uint16_t pixel : screen) sum += unpack(pixel).light();
    return sum / (255.0f * Size * Size);
}

BurnIn::BurnIn() : _light(Size * Size * 3), _always_lit(Size * Size, 1)
{
}

void BurnIn::add(const Screen& screen, int brightness, uint32_t ms)
{
    // The panel turns a colour value into light with a gamma of 2.2. Its brightness is taken as proportional.
    static const auto Light = [] {
        std::array<float, 256> light{};
        for (int i = 0; i < 256; ++i) light[i] = std::pow(i / 255.0f, 2.2f);
        return light;
    }();
    const float weight = ms * brightness / 100.0f;
    for (std::size_t i = 0; i < screen.size(); ++i) {
        const Pixel pixel = unpack(screen[i]);
        if (brightness == 0 || pixel.light() <= LitLevel) _always_lit[i] = 0;
        if (screen[i] == 0) continue;
        _light[3 * i] += Light[pixel.r] * weight;
        _light[3 * i + 1] += Light[pixel.g] * weight;
        _light[3 * i + 2] += Light[pixel.b] * weight;
    }
    _ms += ms;
    _brightness = std::min(_brightness, brightness);
}

BurnIn::Report BurnIn::report() const
{
    Report report;
    if (_ms == 0) return report;
    const auto brightest = std::max_element(_light.begin(), _light.end());
    const int index      = (brightest - _light.begin()) / 3;
    report.highest       = *brightest / _ms;
    report.x             = index % Size;
    report.y             = index / Size;
    double sum           = 0;
    for (const float light : _light) sum += light;
    report.average = sum / _ms / _light.size();
    int lit = 0, round = 0;
    for (int i = 0; i < Size * Size; ++i) {
        if (edge_distance(i % Size, i / Size) < 0) continue;
        ++round;
        lit += _always_lit[i];
    }
    report.always_lit = float(lit) / round;
    report.brightness = _brightness;
    return report;
}

}  // namespace preview
