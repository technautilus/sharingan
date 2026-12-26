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

float Iris::distance(int index)
{
    return index < NearCount ? std::sqrt((index + 0.5f) * (1 << NearShift))
                             : std::sqrt((index - FarOffset + 0.5f) * (1 << FarShift));
}

void Iris::show(const EyeDesign& design)
{
    // What is on the screen now.
    const auto freeze = [&](auto& from, const auto& to, int count) {
        for (int i = 0; i < count; ++i) {
            const float part = smooth((_progress * (1.0f + Spread) - distance(i) / Radius) / Spread);
            from[i]          = round(mix(from[i], to[i], part), 1.0f);
        }
    };
    freeze(_from->base, _to->base, Count);
    freeze(_from->core, _to->core, NearCount);
    _progress = 0.0f;

    for (int i = 0; i < Count; ++i) {
        const float d     = distance(i);
        const float place = d / Radius;
        const Light light = place < MiddleAt ? mix(design.inner, design.middle, smooth(place / MiddleAt))
                                             : mix(design.middle, design.outer, (place - MiddleAt) / (1.0f - MiddleAt));
        float part        = 1.0f - smooth((d - RimFrom) / (RimTo - RimFrom));
        for (const Ring& ring : design.rings) {
            const float cover = inside(d, ring.radius + ring.width / 2) - inside(d, ring.radius - ring.width / 2);
            part *= 1.0f - cover * ring.strength;
        }
        if (design.pupil > 0.0f) part *= 1.0f - inside(d, design.pupil);
        _to->base[i] = round(light, part);

        if (i >= NearCount) continue;
        const float core  = inside(d, design.core_out) - inside(d, design.core_in);
        const Light plain = mix(design.outer, design.middle, 0.5f);
        _to->core[i]       = design.core_out > 0.0f ? round(plain, core) : Rgb{0, 0, 0};
    }
}

void Iris::update(float progress, float light, float phase)
{
    _progress = progress;
    int last_place = -1;
    uint32_t gain  = 0;
    for (int i = 0; i < Count; ++i) {
        const float d = i < NearCount && (i & 3) ? -1.0f : distance(i);
        // The light changes so slowly from the middle to the rim that a few steps are enough.
        static_assert(NearCount % 4 == 0);
        if (d >= 0.0f) {
            const int place = int(d) >> 2;
            if (place != last_place) {
                last_place       = place;
                const float turn = (phase - WaveLag * place * 4 / Radius) * 2.0f * std::numbers::pi_v<float>;
                gain = uint32_t(256.0f * light * (1.0f - WaveDepth * (0.5f - 0.5f * std::sin(turn))));
            }
        }
        const auto store = [&](auto& tables, const Rgb& from, const Rgb& to) {
            uint32_t r, g, b;
            if (progress >= 1.0f) {
                r = to.r * gain, g = to.g * gain, b = to.b * gain;
            } else {
                const float where = distance(i) / Radius;
                const int part    = int(256.0f * smooth((progress * (1.0f + Spread) - where) / Spread));
                r                 = (from.r + ((to.r - from.r) * part >> 8)) * gain;
                g                 = (from.g + ((to.g - from.g) * part >> 8)) * gain;
                b                 = (from.b + ((to.b - from.b) * part >> 8)) * gain;
            }
            r = std::min<uint32_t>(r, 65535), g = std::min<uint32_t>(g, 65535), b = std::min<uint32_t>(b, 65535);
            for (int t = 0; t < 4; ++t) tables[t][i] = (r | g | b) ? pack(r, g, b, Thresholds[t]) : 0;
        };
        store(_base, _from->base[i], _to->base[i]);
        if (i < NearCount) store(_core, _from->core[i], _to->core[i]);
    }
}

}  // namespace eyes
