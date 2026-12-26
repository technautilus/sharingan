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
#include <memory>

namespace eyes {

/**
 * @brief The whole screen: which eye it shows, how it moves and lights up, and its name.
 */
class EyeScreen {
public:
    static constexpr int Halves = EyeRaster::Halves;  // Of the work of a frame: one for each core.

    explicit EyeScreen(int first);

    // Go this many eyes on at once, also in the middle of a change.
    void step(int eyes);
    void toggleName()
    {
        _label.toggle();
    }
    void leave();

    // One frame: first this, with the time since the last picture was shown. Then prepare() for both halves, which
    // may run at the same time, and finish().
    void update(float seconds);
    void prepare(int half);
    void finish();
    // Then every strip from the top: both halves of it, which may be drawn at the same time, and the name over them.
    // The pixels are those of the whole strip from the column border() on; as many columns are left out at the right.
    static int border(int strip)
    {
        return EyeRaster::border(strip);
    }
    void draw(int strip, int half, uint16_t* pixels);
    void drawName(int strip, uint16_t* pixels) const;

    int current() const
    {
        return _index;
    }
    bool inFastMemory() const
    {
        return in_fast_memory(_iris.get()) && _raster.inFastMemory();
    }
    // For the measurement.
    float speed() const
    {
        return _figure->speed();
    }
    int copies() const
    {
        return _raster.copies();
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
    // Only read once for a frame, in order: PSRAM is good enough.
    const std::unique_ptr<EyeFigure> _figure = std::make_unique<EyeFigure>();
    EyeLabel _label;
    bool _started = false;
    bool _leaving = false;
    float _light  = 0.0f;
    float _breath = 0.0f;  // 0..1, once around for each breath.

    void show(int direction);
};

}  // namespace eyes
