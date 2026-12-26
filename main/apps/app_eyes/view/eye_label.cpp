/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_label.h"
#include <EyeDetailFont.h>
#include <EyeNameFont.h>
#include <algorithm>
#include <cstring>

using namespace mcui::render;

namespace eyes {

namespace {

constexpr float ComeTime   = 0.16f;
constexpr float GoTime     = 0.60f;
constexpr float ChangeTime = 0.09f;

inline uint16_t lay(uint16_t under, uint32_t colour, uint32_t part)
{
    uint32_t a = __builtin_bswap16(under);
    a          = (a | a << 16) & 0x07E0F81F;
    a          = ((colour * part + a * (32 - part)) >> 5) & 0x07E0F81F;
    return __builtin_bswap16(uint16_t(a | a >> 16));
}

constexpr uint32_t spread(Rgb colour)
{
    const uint32_t c = (colour.r >> 3) << 11 | (colour.g >> 2) << 5 | colour.b >> 3;
    return (c | c << 16) & 0x07E0F81F;
}

}  // namespace

void EyeLabel::update(const EyeDesign& design, uint32_t now, float seconds)
{
    if (_wanted && int32_t(now - _until) >= 0) _wanted = false;
    const float step = seconds / (_wanted ? ComeTime : -GoTime);
    _presence        = std::clamp(_presence + step, 0.0f, 1.0f);

    if (_presence == 0.0f || _words == 0.0f) _design = &design;
    const bool same = _design == &design;
    _words          = std::clamp(_words + (same ? seconds : -seconds) / ChangeTime, 0.0f, 1.0f);
}

void EyeLabel::draw(int top, int rows, int left, int width, uint16_t* pixels) const
{
    const float opacity = _presence * _words;
    if (opacity <= 0.0f || !_design) return;
    drawLine(_design->name, {&EyeNameFont, 214, spread({0xFF, 0xF6, 0xEE})}, opacity, top, rows, left, width, pixels);
    drawLine(_design->detail, {&EyeDetailFont, 266, spread({0xE8, 0xD2, 0xCA})}, opacity, top, rows, left, width,
             pixels);
}

void EyeLabel::drawLine(const char* text, const Line& line, float opacity, int top, int rows, int left, int width,
                        uint16_t* pixels)
{
    const BitmapFont& font = *line.font;
    const int first        = line.middle - font.line_height / 2;
    if (first >= top + rows || first + font.line_height <= top) return;
    const std::size_t size = std::strlen(text);
    const uint32_t part    = uint32_t(opacity * 256.0f);

    int length = 0;
    for (std::size_t at = 0; at < size;)
        if (const Glyph* glyph = font.FindGlyph(DecodeUtf8Next(text, size, at))) length += glyph->x_advance;
    int pen = ScreenSize / 2 - length / 2;
    for (std::size_t at = 0; at < size;) {
        const Glyph* glyph = font.FindGlyph(DecodeUtf8Next(text, size, at));
        if (!glyph) continue;
        const int x         = pen + glyph->x_offset - left;
        const int y         = first + font.baseline + glyph->y_offset;
        const int row_bytes = (glyph->width + 1) / 2;
        for (int row = std::max(y, top); row < std::min(y + glyph->height, top + rows); ++row) {
            const uint8_t* bits = font.bitmap_data + glyph->bitmap_offset + (row - y) * row_bytes;
            uint16_t* target    = pixels + (row - top) * width;
            for (int k = std::max(0, -x); k < glyph->width && x + k < width; ++k) {
                const uint32_t value = k & 1 ? bits[k / 2] & 15 : bits[k / 2] >> 4;
                if (value) target[x + k] = lay(target[x + k], line.colour, (value * part * 32 / 15 + 128) >> 8);
            }
        }
        pen += glyph->x_advance;
    }
}

}  // namespace eyes
