/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "eye_figure.h"
#include "eye_label.h"
#include "eye_raster.h"
#include "fast_memory.h"
#include "iris.h"
#include <cstdint>

namespace eyes {

/**
 * @brief The whole screen: which eye it shows, how it moves and lights up, and its name.
 */
class EyeScreen {
public:
    explicit EyeScreen(int first);

    // Go this many eyes on at once, also in the middle of a change.
    void step(int eyes);
    void showName(uint32_t now)
    {
        _label.show(now);
    }
    void leave();

    // One frame: first this, then every strip from the top.
    void update(uint32_t now);
    // Returns the first column that was drawn; as many are left out at the right.
    int draw(int strip, uint16_t* pixels);

    int current() const
    {
        return _index;
    }
    bool inFastMemory() const
    {
        return in_fast_memory(_iris.get()) && in_fast_memory(_figure.get()) && _raster.inFastMemory();
    }
    bool closed() const
    {
        return _leaving && _light <= 0.0f;
    }

private:
    int _index;
    // The most used first, in case the fast memory runs out.
    const Fast<Iris> _iris = make_fast<Iris>();
    EyeRaster _raster;
    const Fast<EyeFigure> _figure = make_fast<EyeFigure>();
    EyeLabel _label;
    bool _started  = false;
    bool _leaving  = false;
    uint32_t _now  = 0;
    float _light   = 0.0f;
    float _breath  = 0.0f;  // 0..1, once around for each breath.
    float _spread  = 1.0f;  // Of the new colours.
};

}  // namespace eyes
