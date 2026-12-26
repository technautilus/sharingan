/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "eye_figure.h"
#include "fast_memory.h"
#include "iris.h"
#include "part_times.h"
#include <array>
#include <cstdint>

namespace eyes {

/**
 * @brief Draws the eye in strips, from the top to the bottom. Two cores share the work.
 *
 * There is no picture in memory to turn: that would be too slow. Two methods draw the same outlines:
 *
 * - Slow or at rest, each row adds up how much of every pixel at an edge the outlines cover, exactly.
 * - In a fast spin, everything moves along circles. The outlines go into a table by distance and angle, which is then
 *   blurred along the angle. A long blur costs as little as a short one, and a pixel only looks up its place.
 *
 * The blur covers the way from where the eye was a frame ago to where it is now, in both methods.
 */
class EyeRaster {
public:
    static constexpr int StripRows = 16;
    static constexpr int Strips    = (ScreenSize + StripRows - 1) / StripRows;
    static constexpr int Halves    = 2;  // Of the work: one for each core.
    // From this angle of the blur on the table of the fast spin is used, in radians.
    static constexpr float TurnArc = 0.050f;

    EyeRaster();

    // A frame begins with this. The arc is the angle that the eye has turned in the time that is blurred.
    void begin(const EyeFigure& figure, float scale, float arc);
    // Then this for both halves, which may run at the same time,
    void build(int half, const EyeFigure& figure);
    // and this.
    void end();

    // The first column of a strip that is drawn, an even number. As many are left out at the right.
    static int border(int strip);
    // Draws the upper or the lower half of a strip. The pixels are those of the whole strip, without the border, in the
    // byte order of the panel. Both halves may be drawn at the same time.
    void draw(int strip, int half, const Iris& iris, uint16_t* pixels);

    // For the measurement: outlines drawn for each shape, 0 with the table of the fast spin.
    int copies() const
    {
        return _turning ? 0 : _copies;
    }
    // And where the time went since the last call. Not while a half is at work.
    PartTimes takeTimes()
    {
        PartTimes times = _times[0];
        times += _times[1];
        _times = {};
        return times;
    }
    bool inFastMemory() const
    {
        return in_fast_memory(_work.get()) && in_fast_memory(_places.get());
    }

private:
    static constexpr int HalfRows  = StripRows / Halves;
    static constexpr int Bands     = Strips * Halves;
    static constexpr int MaxCopies = 2;
    static constexpr int MaxCurves = EyeFigure::MaxShapes * MaxCopies;
    static constexpr int MaxLinks  = 12000;
    static constexpr int Words     = (ScreenSize + 2 + 31) / 32;

    // The table of the fast spin has one cell for 2 by 2 pixels, as the picture is not sharp then.
    static constexpr int Blocks = ScreenSize / 2;  // In a row, and rows of them.
    static constexpr int Centre = Blocks / 2;      // The block in the middle of the screen.
    static constexpr int Rings  = Centre + 1;      // Two pixels wide. Nothing can be seen in the last one.
    static constexpr int Angles = 256;

    struct Outlines {
        std::array<EyeFigure::Point, MaxCurves * PointsEach> points;
        std::array<uint16_t, MaxLinks> edges;  // Number of the point where an edge ends, band by band.
        std::array<std::array<std::array<int16_t, ScreenSize + 2>, HalfRows>, Halves> cover;
    };
    // First the changes of the cover from one angle to the next. Then, in the same place, one byte for each angle:
    // the blurred cover, 255 for all, and the first one once more at the end.
    using Ring = std::array<int16_t, Angles + 2>;
    union Work {
        Outlines outlines;
        std::array<Ring, Rings> rings;
        Work() {}
    };
    // Distance and angle of every block in an eighth of the screen; the rest are mirror images.
    using Places = std::array<uint16_t, (Centre + 1) * (Centre + 2) / 2>;
    struct Range {
        int from, to;
    };

    const Fast<Work> _work     = make_fast<Work>();
    const Fast<Places> _places = make_fast<Places>();
    std::array<uint8_t, ScreenSize> _half_width;  // Pixels right of the middle in each row.
    std::array<bool, MaxCurves> _hole{};
    std::array<uint16_t, Bands + 1> _first{};  // Of the edges of each band.
    std::array<std::array<std::array<uint32_t, Words>, HalfRows>, Halves> _touched{};
    std::array<Range, Halves> _found{};  // Rings with something in them, as each half found them.
    std::array<uint8_t, Rings> _edged{};  // Rings that an edge has been written to.
    std::array<PartTimes, Halves> _times{};
    Range _busy{};
    int _count        = 0;  // Shapes of the figure.
    int _copies       = 1;
    bool _turning     = false;
    bool _fresh       = true;   // The outlines must be made again for this frame.
    bool _kept        = false;  // Those of the resting figure are ready.
    float _scale      = 1.0f;
    float _back       = 0.0f;  // The angle of the blur, in radians.
    uint32_t _arc     = 0;     // The same without its direction, 65536 for a full turn.
    uint32_t _window  = 0;     // Where the blur of an angle begins, in the same unit.
    uint32_t _share   = 0;     // Turns the sum over the arc into a mean.

    void turn(int half, const EyeFigure& figure);
    bool blur(int ring);
    bool sort(int curves);
    void fill(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const;
    void drawOutlines(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    void drawTurned(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
};

}  // namespace eyes
