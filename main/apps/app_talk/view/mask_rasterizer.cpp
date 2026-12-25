/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "mask_rasterizer.h"
#include <mooncake_ui/render/font.h>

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

// A mask at its own size.
class PlainMask {
public:
    explicit PlainMask(const DrawCmd& cmd) : _mask(cmd.payload.alpha_mask)
    {
    }
    Rect bounds() const
    {
        return {_mask.dst.x, _mask.dst.y, _mask.src_w, _mask.src_h};
    }
    void startRow(int x, int y)
    {
        _next = _mask.mask_data + (y - _mask.dst.y) * _mask.src_stride_bytes + (x - _mask.dst.x);
    }
    uint32_t next()
    {
        return *_next++;
    }

private:
    const decltype(DrawCmd{}.payload.alpha_mask)& _mask;
    const uint8_t* _next = nullptr;
};

// One character of a font with 4 bits per pixel.
class GlyphMask {
public:
    GlyphMask(const BitmapFont& font, const Glyph& glyph, Point pen)
        : _bitmap(font.bitmap_data + glyph.bitmap_offset),
          _row_bytes((glyph.width + 1) / 2),
          _bounds{int16_t(pen.x + glyph.x_offset), int16_t(pen.y + font.baseline + glyph.y_offset), glyph.width,
                  glyph.height}
    {
    }
    Rect bounds() const
    {
        return _bounds;
    }
    void startRow(int x, int y)
    {
        _row    = _bitmap + (y - _bounds.y) * _row_bytes;
        _column = x - _bounds.x;
    }
    uint32_t next()
    {
        const uint32_t pair  = _row[_column / 2];
        const uint32_t alpha = _column % 2 == 0 ? pair >> 4 : pair & 0x0F;
        ++_column;
        return alpha * 17;
    }

private:
    const uint8_t* _bitmap;
    int _row_bytes;
    Rect _bounds;
    const uint8_t* _row = nullptr;
    unsigned _column    = 0;
};

// A larger or smaller mask, smoothed between its pixels. Positions are in 1/65536 of a pixel of the mask.
class ScaledMask {
public:
    explicit ScaledMask(const DrawCmd& cmd)
        : _mask(cmd.payload.blit_surface.src), _place(cmd.payload.blit_surface.transform), _step_x(One / _place.a)
    {
    }
    static bool fits(const DrawCmd& cmd)
    {
        const auto& blit  = cmd.payload.blit_surface;
        const auto& place = blit.transform;
        return blit.src.format == PixelFormat::kAlpha8 && blit.src.Valid() && blit.opacity == 255 &&
               blit.sample_mode == SampleMode::kBilinear && blit.edge_mode == EdgeMode::kTransparent &&
               place.b == 0.0f && place.c == 0.0f && place.a > 0.1f && place.d > 0.1f;
    }
    void startRow(int x, int y)
    {
        const int across = int(((x + 0.5f - _place.tx) / _place.a - 0.5f) * One);
        const int down   = int(((y + 0.5f - _place.ty) / _place.d - 0.5f) * One);
        const int row    = down >> 16;
        _across          = across;
        _lower_part      = (down & 0xFFFF) >> 8;
        _upper           = row >= 0 && row < _mask.height ? bytes(row) : nullptr;
        _lower           = row >= -1 && row < _mask.height - 1 ? bytes(row + 1) : nullptr;
    }
    uint32_t next()
    {
        const int column          = _across >> 16;
        const uint32_t right_part = (_across & 0xFFFF) >> 8;
        _across += _step_x;
        if (!_upper || !_lower || unsigned(column) >= unsigned(_mask.width - 1)) return edge(column, right_part);
        const uint32_t a = _upper[column], b = _upper[column + 1], c = _lower[column], d = _lower[column + 1];
        // Most of a mask is empty or solid.
        if ((a | b | c | d) == 0) return 0;
        if ((a & b & c & d) == 255) return 255;
        return between(a * (256 - right_part) + b * right_part, c * (256 - right_part) + d * right_part);
    }

private:
    static constexpr float One = 65536.0f;

    const SurfaceView& _mask;
    const Matrix2D& _place;
    const int _step_x;
    int _across           = 0;
    uint32_t _lower_part  = 0;
    const uint8_t* _upper = nullptr;
    const uint8_t* _lower = nullptr;

    const uint8_t* bytes(int row) const
    {
        return static_cast<const uint8_t*>(_mask.data) + row * _mask.stride_bytes;
    }
    uint32_t between(uint32_t upper, uint32_t lower) const
    {
        return (upper * (256 - _lower_part) + lower * _lower_part + 0x8000) >> 16;
    }
    [[gnu::noinline]] uint32_t edge(int column, uint32_t right_part) const
    {
        return between(mix(_upper, column, right_part), mix(_lower, column, right_part));
    }
    // Outside the mask, everything is transparent.
    uint32_t mix(const uint8_t* row, int column, uint32_t right_part) const
    {
        if (!row) return 0;
        const uint32_t left  = column >= 0 && column < _mask.width ? row[column] : 0;
        const uint32_t right = column >= -1 && column < _mask.width - 1 ? row[column + 1] : 0;
        return left * (256 - right_part) + right * right_part;
    }
};

template <bool Swapped, typename Mask>
void draw_mask(const Surface& target, Point origin, const Rect& clip, Color color, Mask mask)
{
    const uint16_t solid = pack(color.r, color.g, color.b);
    const uint16_t full  = Swapped ? swap(solid) : solid;
    for (int y = clip.y; y < clip.Bottom(); ++y) {
        auto* pixel = reinterpret_cast<uint16_t*>(target.RowBytes(y - origin.y)) + (clip.x - origin.x);
        mask.startRow(clip.x, y);
        for (int left = clip.width; left > 0; --left, ++pixel) {
            const uint32_t alpha = mask.next();
            if (alpha == 0) continue;
            *pixel = alpha == 255 ? full : blend<Swapped>(*pixel, color, alpha);
        }
    }
}

template <typename Mask>
void draw_mask(const Surface& target, Point origin, const Rect& clip, Color color, const Mask& mask)
{
    if (clip.Empty()) return;
    if (target.format == PixelFormat::kRgb565Swapped) {
        draw_mask<true>(target, origin, clip, color, mask);
    } else {
        draw_mask<false>(target, origin, clip, color, mask);
    }
}

void draw_text(const Surface& target, Point origin, const Rect& clip, const DrawCmd& cmd)
{
    const auto& text = cmd.payload.text;
    Point pen        = text.origin;
    for (std::size_t cursor = 0; cursor < text.text_len;) {
        const Glyph* glyph = text.font->FindGlyph(DecodeUtf8Next(text.text, text.text_len, cursor));
        if (!glyph) continue;
        const GlyphMask mask(*text.font, *glyph, pen);
        draw_mask(target, origin, clip.Intersect(mask.bounds()), cmd.color, mask);
        pen.x += glyph->x_advance;
    }
}

}  // namespace

void MaskRasterizer::Draw(const Surface& target, const Point& target_origin, const Rect& clip_screen,
                          const DrawCmd& cmd, const IMaskSpanProvider* mask)
{
    const bool simple = cmd.color.a == 255 && mask == nullptr && cmd.alpha_mask == nullptr &&
                        cmd.blend_mode == BlendMode::kSrcOver && !cmd.dither &&
                        (target.format == PixelFormat::kRgb565Swapped || target.format == PixelFormat::kRgb565);
    const Rect clip = clip_screen.Intersect({target_origin.x, target_origin.y, target.width, target.height})
                          .Intersect(cmd.clip)
                          .Intersect(cmd.bounds);
    if (simple && cmd.type == CmdType::kAlphaMask && cmd.payload.alpha_mask.bpp == 8) {
        const PlainMask plain(cmd);
        draw_mask(target, target_origin, clip.Intersect(plain.bounds()), cmd.color, plain);
    } else if (simple && cmd.type == CmdType::kBlitSurface && ScaledMask::fits(cmd)) {
        draw_mask(target, target_origin, clip, cmd.color, ScaledMask(cmd));
    } else if (simple && cmd.type == CmdType::kText && cmd.payload.text.font && !cmd.payload.text.is_external &&
               cmd.payload.text.font->bpp == FontBpp::k4Bit) {
        draw_text(target, target_origin, clip, cmd);
    } else {
        _normal.Draw(target, target_origin, clip_screen, cmd, mask);
    }
}

}  // namespace talk
