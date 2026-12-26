/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "iris.h"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace eyes {

namespace {

constexpr float RimFrom   = 212.0f;  // The iris gets darker from here,
constexpr float RimTo     = 229.0f;  // and is black here.
constexpr float MiddleAt  = 0.55f;   // Of the radius: the brightest place.
constexpr float WaveDepth = 0.16f;
constexpr float WaveLag   = 0.30f;  // The rim is this much of a breath behind the middle.
constexpr float Spread    = 0.45f;  // Width of the front of new colours, in radii.

float smooth(float part)
{
    part = std::clamp(part, 0.0f, 1.0f);
    return part * part * (3.0f - 2.0f * part);
}

// How much of a pixel lies inside this radius.
float inside(float distance, float radius)
{
    return std::clamp(radius - distance + 0.5f, 0.0f, 1.0f);
}

struct Light {
    float r, g, b;
};

Light mix(const Rgb& a, const Rgb& b, float part)
{
    return {a.r + (b.r - a.r) * part, a.g + (b.g - a.g) * part, a.b + (b.b - a.b) * part};
}

Rgb round(const Light& light, float part)
{
    return {uint8_t(light.r * part + 0.5f), uint8_t(light.g * part + 0.5f), uint8_t(light.b * part + 0.5f)};
}

// The threshold is 0..3. Values are 0..65535.
inline uint16_t pack(uint32_t r, uint32_t g, uint32_t b, uint32_t threshold)
{
    r = std::min<uint32_t>((r + threshold * 512 + 256) >> 11, 31);
    g = std::min<uint32_t>((g + threshold * 256 + 128) >> 10, 63);
    b = std::min<uint32_t>((b + threshold * 512 + 256) >> 11, 31);
    return __builtin_bswap16(uint16_t(r << 11 | g << 5 | b));
}

constexpr uint32_t Thresholds[4] = {0, 2, 3, 1};

}  // namespace

float Iris::arrived(int step) const
{
    // Without a division: it would be a slow one for every step.
    return smooth((_progress * (1.0f + Spread) - distance(step) * (1.0f / Radius)) * (1.0f / Spread));
}

void Iris::show(const EyeDesign& design)
{
    // What is on the screen now.
    for (int s = 0; s < Steps; ++s) {
        const float part = arrived(s);
        _from.base[s]    = round(mix(_from.base[s], _to.base[s], part), 1.0f);
        if (s < CoreSteps) _from.core[s] = round(mix(_from.core[s], _to.core[s], part), 1.0f);
    }
    _progress = 0.0f;

    for (int s = 0; s < Steps; ++s) {
        const float d     = distance(s);
        const float place = d / Radius;
        const Light light = place < MiddleAt ? mix(design.inner, design.middle, smooth(place / MiddleAt))
                                             : mix(design.middle, design.outer, (place - MiddleAt) / (1.0f - MiddleAt));
        float part        = 1.0f - smooth((d - RimFrom) / (RimTo - RimFrom));
        for (const Ring& ring : design.rings) {
            const float cover = inside(d, ring.radius + ring.width / 2) - inside(d, ring.radius - ring.width / 2);
            part *= 1.0f - cover * ring.strength;
        }
        if (design.pupil > 0.0f) part *= 1.0f - inside(d, design.pupil);
        _to.base[s] = round(light, part);

        if (s >= CoreSteps) continue;
        const float core  = inside(d, design.core_out) - inside(d, design.core_in);
        const Light plain = mix(design.outer, design.middle, 0.5f);
        _to.core[s]       = design.core_out > 0.0f ? round(plain, core) : Rgb{0, 0, 0};
    }
}

void Iris::set(float progress, float light, float phase, bool hurry)
{
    _progress = progress;
    _light    = light;
    _phase    = phase;
    _hurry    = hurry;
}

// One half writes the two tables of the even rows, the other half those of the odd rows.
void Iris::update(int half)
{
    constexpr int LightEach = 4 * StepsEach;  // The light changes so slowly from the middle to the rim.
    constexpr int FarCount  = Count - FarOffset;
    const int first         = half * 2;
    const bool changing     = _progress < 1.0f;
    const uint32_t low = Thresholds[first], high = Thresholds[first + 1];

    // Each table is written from the middle outwards, up to the place where a step ends.
    struct Pair {
        uint16_t* even;
        uint16_t* odd;
        int at;
        void fill(int end, uint16_t a, uint16_t b)
        {
            for (; at < end; ++at) even[at] = a, odd[at] = b;
        }
    };
    Pair near{_base[first].data(), _base[first + 1].data(), 0};
    Pair far{near.even + FarOffset, near.odd + FarOffset, (NearRadius * NearRadius) >> FarShift};
    Pair core{_core[first].data(), _core[first + 1].data(), 0};

    // The inner part is all that the finer tables near the middle hold, and the outer part is the rest.
    const bool inner = !_hurry || _inner[half];
    const bool outer = !_hurry || !_inner[half];
    _inner[half]     = !_inner[half];
    if (!inner) near.at = NearCount, core.at = CoreCount;
    uint32_t gain    = 0;
    int part         = 256;
    int reach        = inner ? 0 : _core_reach[half];
    const auto write = [&](Pair& pair, int end, const Rgb& from, const Rgb& to) {
        if (end <= pair.at) return false;  // Near the middle the steps are finer than the tables.
        uint32_t r = to.r, g = to.g, b = to.b;
        if (changing) {
            r = from.r + ((int(to.r) - from.r) * part >> 8);
            g = from.g + ((int(to.g) - from.g) * part >> 8);
            b = from.b + ((int(to.b) - from.b) * part >> 8);
        }
        if ((r | g | b) == 0 || gain == 0) {
            pair.fill(end, 0, 0);
            return false;
        }
        r = std::min<uint32_t>(r * gain, 65535), g = std::min<uint32_t>(g * gain, 65535);
        b = std::min<uint32_t>(b * gain, 65535);
        pair.fill(end, pack(r, g, b, low), pack(r, g, b, high));
        return true;
    };
    static_assert(CoreSteps % LightEach == 0);
    for (int s = inner ? 0 : CoreSteps; s < (outer ? Steps : CoreSteps); ++s) {
        if (s % LightEach == 0) {
            const float turn = (_phase - (s / StepsEach) * (WaveLag / Radius)) * 2.0f * std::numbers::pi_v<float>;
            gain = uint32_t(256.0f * _light * (1.0f - WaveDepth * (0.5f - 0.5f * std::sin(turn))));
        }
        if (changing) part = int(256.0f * arrived(s));
        // 16 times the squared distance at which this step ends. A place belongs to the step that holds its middle.
        const int square = (s + 1) * (s + 1);
        const auto end   = [square](int shift, int count) {
            const int middle = 8 << shift;  // Of a place, in the same unit.
            return square > middle ? std::min(((square - middle - 1) >> (shift + 4)) + 1, count) : 0;
        };
        write(near, end(NearShift, NearCount), _from.base[s], _to.base[s]);
        write(far, end(FarShift, FarCount), _from.base[s], _to.base[s]);
        if (s < CoreSteps && write(core, end(CoreShift, CoreCount), _from.core[s], _to.core[s])) {
            reach = std::min(s / StepsEach + 2, NearRadius);
        }
    }
    if (outer) far.fill(FarCount, 0, 0);
    _core_reach[half] = reach;
}

}  // namespace eyes
