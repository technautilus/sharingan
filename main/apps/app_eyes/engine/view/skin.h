/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/feel.h"
#include "../model/night.h"
#include "fast_memory.h"
#include "lids.h"
#include "tears.h"
#include <algorithm>
#include <array>
#include <cstdint>

namespace eyes {

namespace styles {
// Whether a style has a colour around its eye. Beside an iris without a white there is the night.
constexpr bool has_skin(const Style& style)
{
    return style.whole_eye && style.skin_end > 0.0f && (style.skin.r > 0 || style.skin.g > 0 || style.skin.b > 0);
}
// Whether any style of the build has one. A watch without one has nothing of what follows.
inline constexpr bool Skinned = Live || std::any_of(All.begin(), All.end(), has_skin);
}  // namespace styles

// 0..32 parts of the light of a pixel.
inline uint16_t dimmed(uint16_t pixel, uint32_t part)
{
    const uint32_t c = __builtin_bswap16(pixel);
    const uint32_t a = ((c & 0xF81F) * part >> 5 & 0xF81F) | ((c & 0x07E0) * part >> 5 & 0x07E0);
    return __builtin_bswap16(uint16_t(a));
}
// The light of two pixels together.
inline uint16_t sum(uint16_t one, uint16_t other)
{
    const uint32_t a = __builtin_bswap16(one), b = __builtin_bswap16(other);
    return __builtin_bswap16(uint16_t(std::min<uint32_t>((a & 0xF800) + (b & 0xF800), 0xF800) |
                                      std::min<uint32_t>((a & 0x07E0) + (b & 0x07E0), 0x07E0) |
                                      std::min<uint32_t>((a & 0x001F) + (b & 0x001F), 0x001F)));
}

/**
 * @brief What lies around the eye, beyond its lids and their line, instead of the night: a round patch about the middle
 * of the screen, in one colour. It has its full tone as far as the style says, and from there on it fades into the
 * night. It never moves: the lids and the line move over it. So a strip of the panel in which there is nothing else is
 * the same in every picture, and need not be sent again.
 *
 * It comes and goes with the white of the eye, but in steps: with each of them the panel gets every strip of the patch.
 * So it takes no more than Steps of them to come, never two in pictures that follow each other, and a single one to go.
 */
class Skin {
    EYES_WEARS_A_STYLE

public:
    static constexpr int Steps = 8;  // From the night to the full tone.

    // For one picture: how much of the white is there, 0..1, in the style of these lids.
    void set(const Lids& lids, float white);
    // Which tone it has in this picture: 0 is the night.
    int step() const
    {
        return _step;
    }
    // Whether any of the patch lies in these rows.
    bool in(int top, int rows) const
    {
        return _step > 0 && top < _last && top + rows > _first;
    }
    // What a strip is that would be `ground` before the night. The tone is a part of the number: a strip that says the
    // same of itself in two pictures has the same pixels in both.
    Ground ground(Ground ground, int top, int rows) const
    {
        if (ground == Ground::None || !in(top, rows)) return ground;
        return Ground(unsigned(ground) + _step * Kinds);
    }
    // Puts it around the opening of the lids and their line, into the pixels of one half of a strip, from the column
    // `left` on. They are black there, but for a halo: with one in these rows its light is added.
    void draw(const Lids& lids, bool halo, int top, int rows, int left, int width, uint16_t* pixels) const;

private:
    // So many numbers there are for a strip before the night: that and its negative, and each choice of the streaks.
    static constexpr unsigned Kinds = unsigned(bled((1u << Tears::Streaks) - 1));
    static_assert(Kinds * (Steps + 1) <= 255, "a number for a strip is a byte");
    static constexpr int Fades = 128;  // Tones on the way into the night, evenly over the square of the distance.

    // Columns from the middle of the screen, in the rows as far above it as below: to where the full tone ends, and to
    // where the patch does.
    std::array<uint8_t, ScreenSize / 2> _full{}, _end{};
    // The tones, by the pattern of thresholds: the even columns of the even rows, their odd ones, and those of the odd
    // rows. The first one is the full tone.
    std::array<std::array<uint16_t, Fades + 1>, 4> _tones{};
    float _white    = 0.0f;
    int _step       = 0;
    bool _changed   = false;  // In the picture before.
    bool _shaped    = false;
    int _first      = 0;  // The rows of the patch.
    int _last       = 0;
    int _from       = 0;  // The square of the distance where it begins to fade,
    uint32_t _scale = 0;  // and its tones for each step of it, in 1/2^20.

    void shape();
    void mix();
};

// The skin of the build, in the fast memory. A build that has no style with one has an empty thing in its place: what
// it can do is only there to be named, and is never called.
struct NoSkin {
    void set(const Lids&, float)
    {
    }
    int step() const
    {
        return 0;
    }
    Ground ground(Ground ground, int, int) const
    {
        return ground;
    }
    void draw(const Lids&, bool, int, int, int, int, uint16_t*) const
    {
    }
    const NoSkin* get() const
    {
        return this;
    }
    NoSkin* operator->()
    {
        return this;
    }
    const NoSkin* operator->() const
    {
        return this;
    }
};
inline auto skin_of_the_build()
{
    if constexpr (styles::Skinned)
        return make_fast<Skin>();
    else
        return NoSkin{};
}

}  // namespace eyes
