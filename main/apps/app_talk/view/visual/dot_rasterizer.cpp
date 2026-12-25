/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "dot_rasterizer.h"

using namespace mcui::render;

namespace talk {
namespace {

constexpr uint32_t div255(uint32_t value)
{
    value += 128;
    return (value + (value >> 8)) >> 8;
}

constexpr uint16_t swap(uint16_t value)
{
    return uint16_t(value << 8 | value >> 8);
}

constexpr uint16_t pack(uint32_t red, uint32_t green, uint32_t blue)
{
    return uint16_t((red & 0xF8) << 8 | (green & 0xFC) << 3 | blue >> 3);
}

template <bool Swapped>
uint16_t blend(uint16_t below, Color color, uint32_t alpha)
{
    uint32_t red   = color.r * alpha;
    uint32_t green = color.g * alpha;
    uint32_t blue  = color.b * alpha;
    if (below != 0) {
        const uint32_t pixel = Swapped ? swap(below) : below;
        const uint32_t rest  = 255 - alpha;
        const uint32_t r = pixel >> 11, g = pixel >> 5 & 0x3F, b = pixel & 0x1F;
        red += (r << 3 | r >> 2) * rest;
        green += (g << 2 | g >> 4) * rest;
        blue += (b << 3 | b >> 2) * rest;
    }
    const uint16_t mixed = pack(div255(red), div255(green), div255(blue));
    return Swapped ? swap(mixed) : mixed;
}

template <bool Swapped>
void draw_dot(const Surface& target, Point origin, const Rect& clip, const DrawCmd& cmd)
{
    const auto& dot      = cmd.payload.alpha_mask;
    const uint16_t solid = pack(cmd.color.r, cmd.color.g, cmd.color.b);
    const uint16_t full  = Swapped ? swap(solid) : solid;
    for (int y = clip.y; y < clip.Bottom(); ++y) {
        const uint8_t* alpha = dot.mask_data + (y - dot.dst.y) * dot.src_stride_bytes + (clip.x - dot.dst.x);
        auto* pixel          = reinterpret_cast<uint16_t*>(target.RowBytes(y - origin.y)) + (clip.x - origin.x);
        for (int left = clip.width; left > 0; --left, ++alpha, ++pixel) {
            if (*alpha == 0) continue;
            *pixel = *alpha == 255 ? full : blend<Swapped>(*pixel, cmd.color, *alpha);
        }
    }
}

}  // namespace

void DotRasterizer::Draw(const Surface& target, const Point& target_origin, const Rect& clip_screen, const DrawCmd& cmd,
                         const IMaskSpanProvider* mask)
{
    const bool swapped = target.format == PixelFormat::kRgb565Swapped;
    if (cmd.type != CmdType::kAlphaMask || cmd.payload.alpha_mask.bpp != 8 || cmd.color.a != 255 || mask != nullptr ||
        cmd.alpha_mask != nullptr || cmd.blend_mode != BlendMode::kSrcOver || cmd.dither ||
        !(swapped || target.format == PixelFormat::kRgb565)) {
        _normal.Draw(target, target_origin, clip_screen, cmd, mask);
        return;
    }

    const auto& dot = cmd.payload.alpha_mask;
    const Rect clip = clip_screen.Intersect({target_origin.x, target_origin.y, target.width, target.height})
                          .Intersect(cmd.clip)
                          .Intersect({dot.dst.x, dot.dst.y, dot.src_w, dot.src_h});
    if (clip.Empty()) return;
    if (swapped) {
        draw_dot<true>(target, target_origin, clip, cmd);
    } else {
        draw_dot<false>(target, target_origin, clip, cmd);
    }
}

}  // namespace talk
