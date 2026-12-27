/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../model/eye_design.h"
#include "../model/pose.h"
#include <cstdint>

namespace eyes {

/**
 * @brief The inversion: a ring of the finished picture as its negative. The night is lit there, the white of the eye
 * is dark, and red is green and blue.
 *
 * A negative of the night would be a white screen. So it has half the light: the brightest of it is a grey, well
 * below the white of the eye. It is the last thing that is done to a picture, and it costs a few operations for
 * every pixel of the ring: all of the screen, for the moment in which the whole picture is turned over.
 */
class Inversion {
public:
    // Once for a picture: the ring, around the middle of the screen. An empty one is no inversion.
    void set(Zone zone);
    // Turns the pixels of the ring over, in the rows of one half of a strip: the pixels of these rows, from the
    // column `left` on.
    void draw(int top, int rows, int left, int width, uint16_t* pixels) const;
    // Nothing of these rows lies in the ring: they are as they would be without it.
    bool misses(int top, int rows) const
    {
        return _to == 0.0f || nearest(top, rows) >= _to;
    }
    // All of these rows lies in the ring, as far as the round screen goes: rows of the night are one grey there,
    // and the same in every picture.
    bool fills(int top, int rows) const
    {
        return _to >= Rim && nearest(top, rows) >= _from;
    }

private:
    static constexpr float Middle = ScreenSize * 0.5f;
    static constexpr float Rim    = Middle * Middle;
    // The squares of the two distances, in pixels.
    float _from = 0.0f;
    float _to   = 0.0f;

    // The square of the distance from the middle of the screen to the nearest of these rows.
    static float nearest(int top, int rows)
    {
        const float above = top + 0.5f - Middle, below = top + rows - 0.5f - Middle;
        const float down  = above > 0.0f ? above : below < 0.0f ? below : 0.0f;
        return down * down;
    }
};

}  // namespace eyes
