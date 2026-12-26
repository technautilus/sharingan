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
#include <memory>

namespace eyes {

/**
 * @brief Draws the eye in strips, from the top to the bottom. Two cores share the work.
 *
 * There is no picture in memory to turn: that would be too slow. Two methods draw the same outlines:
 *
 * - Slow or at rest, each row adds up how much of every pixel at an edge the outlines cover, exactly.
 * - In a fast spin, everything moves along circles. The outlines go into a table by distance and angle, which is then
 *   blurred along the angle. A long blur costs as little as a short one, and a pixel only looks up its place.
 *   While only the whole eye turns, the table stays, and the pixels look it up at another angle.
 *
 * The blur covers the way from where the eye was a frame ago to where it is now, in both methods.
 */
class EyeRaster {
public:
    static constexpr int StripRows = 16;
    static constexpr int Strips    = (ScreenSize + StripRows - 1) / StripRows;
    static constexpr int Halves    = 2;  // Of the work: one for each core.
    static constexpr int HalfRows  = StripRows / Halves;  // Of a strip, one half above the other.
    // From this angle of the blur on the table of the fast spin is used, in radians.
    static constexpr float TurnArc = 0.050f / feel::Size;

    EyeRaster();

    // Before a frame: where the eye looks, in radii of the iris from the middle. The iris is there, and narrower in
    // that direction, as on a ball that turns. In a fast spin it is always in the middle.
    void look(float x, float y);
    // The columns in which the iris is seen then.
    int irisFrom() const
    {
        return Radius + _gaze.x - IrisWidth;
    }
    int irisTo() const
    {
        return Radius + _gaze.x + IrisWidth;
    }

    // A frame begins with this. The arc is the angle that the eye has turned in the time that is blurred.
    void begin(const EyeFigure& figure, float scale, float arc);
    // Then this for both halves, which may run at the same time. Each needs its half of the iris of this frame.
    void build(int half, const EyeFigure& figure, const Iris& iris);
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
        return in_fast_memory(_work.get()) && in_fast_memory(_places.get()) && in_fast_memory(_shades.get());
    }

private:
    static constexpr int IrisWidth = int(Radius * feel::Size) + 1;  // To each side of its middle.
    // Where the iris is. All of it is 0 while the eye looks at you.
    struct Gaze {
        int x = 0, y = 0;  // Pixels from the middle of the screen.
        // From a pixel to the place in the whole round iris: the squared distance from its middle is
        // (Whole + xx) dx dx + 2 xy dx dy + (Whole + yy) dy dy, in parts of Whole.
        static constexpr int Whole = 4096;
        int xx = 0, xy = 0, yy = 0;
        float nx = 0.0f, ny = 0.0f;  // The direction of the look,
        float less = 0.0f;           // and how much narrower the iris is in it.
        bool operator==(const Gaze&) const = default;
        bool away() const
        {
            return x != 0 || y != 0;
        }
    };

    static constexpr int Bands     = Strips * Halves;
    static constexpr int MaxCopies = 2;
    static constexpr int MaxCurves = EyeFigure::MaxShapes * MaxCopies;
    static constexpr int MaxLinks  = 12000;  // Of edges to the bands that they cross.
    static constexpr int MostTwice = 3200;   // With two copies of each shape.
    static constexpr int Words     = (ScreenSize + 2 + 31) / 32;

    // The table of the fast spin has one cell for 2 by 2 pixels, as the picture is not sharp then.
    static constexpr int Blocks = ScreenSize / 2;  // In a row, and rows of them.
    static constexpr int Centre = Blocks / 2;      // The block in the middle of the screen.
    static constexpr int Rings  = Centre + 1;      // Two pixels wide. Nothing can be seen in the last one.
    static constexpr int Angles = 256;
    static constexpr int MeanAt = Angles + 4;  // Bytes from the beginning of a ring.
    // A turn that goes on does not make the whole table new in one frame: each half of the work has two classes of
    // rings, and makes at most one of them new.
    static constexpr int Classes = 2 * Halves;
    // The colours under a blurred shape: for every distance in pixels, in 17 steps from black to the colour of the
    // iris, and each step twice, for a pattern that hides the steps of the panel's colours.
    static constexpr int ShadeSteps = 16;
    static constexpr int ShadeRow   = (ShadeSteps + 1) * Halves;
    static constexpr int Distances  = 2 * Rings - 1;

    struct Outlines {
        std::array<EyeFigure::Point, MaxCurves * PointsEach> points;
        std::array<uint16_t, MaxLinks> edges;  // Number of the point where an edge ends, band by band.
        std::array<std::array<std::array<int16_t, ScreenSize + 2>, HalfRows>, Halves> cover;
    };
    // First the changes of the cover from one angle to the next. Then, in the same place, one byte for each angle:
    // the blurred cover, 255 for all, and the first one once more at the end.
    // Behind it is the mean of this ring and the next one, for the places half way between them.
    using Ring = std::array<int16_t, Angles + 4>;
    union Work {
        Outlines outlines;
        std::array<Ring, Rings> rings;
        Work() {}
    };
    // Distance and angle of every block in an eighth of the screen; the rest are mirror images.
    using Places = std::array<uint16_t, (Centre + 1) * (Centre + 2) / 2>;
    static_assert(ShadeRow % 2 == 0);  // Two pixels are written at once.
    using Shades = std::array<std::array<uint16_t, ShadeRow>, Distances>;
    struct Range {
        int from, to;
    };
    struct Blur {
        uint32_t arc    = 0;  // The angle of the blur without its direction, 65536 for a full turn.
        uint32_t window = 0;  // Where the blur of an angle begins, in the same unit.
        uint32_t share  = 0;  // Turns the sum over the arc into a mean.
    };

    const Fast<Work> _work     = make_fast<Work>();
    const Fast<Places> _places = make_fast<Places>();
    const Fast<Shades> _shades = make_fast<Shades>();
    // The rings of the shapes that stay, before the blur: all of them while the outlines wait for their change, and the
    // person's own ones while a brother's part joins them. Then only the others and the blur are made anew.
    using Cells = std::array<std::array<uint8_t, Angles>, Rings>;
    const std::unique_ptr<Cells> _cells = std::make_unique<Cells>();
    std::array<uint8_t, ScreenSize> _half_width;  // Pixels of the iris right of the middle in each row.
    std::array<bool, MaxCurves> _hole{};
    std::array<uint16_t, Bands + 1> _first{};  // Of the edges of each band.
    std::array<std::array<std::array<uint32_t, Words>, HalfRows>, Halves> _touched{};
    std::array<Range, Classes> _found{};  // Rings with something in them, in each class.
    std::array<Blur, Classes> _blurs{};   // The blur that the rings of each class have now.
    std::array<bool, Classes> _due{};     // The classes that are made new in this frame.
    std::array<uint8_t, Rings> _edged{};  // Rings that an edge has been written to.
    std::array<uint8_t, Rings> _filled{};  // Kept rings with something in them.
    std::array<PartTimes, Halves> _times{};
    Range _busy{};
    Gaze _gaze, _next_gaze;
    int _count        = 0;  // Shapes of the figure.
    int _copies       = 1;
    bool _turning     = false;
    bool _fresh       = true;   // The outlines must be made again for this frame.
    bool _kept        = false;  // Those of the resting figure are ready.
    float _scale      = 1.0f;
    float _back       = 0.0f;  // The angle of the blur, in radians.
    bool _store       = false;  // The rings of the shapes that stay are kept,
    bool _stored      = false;  // and they are ready.
    bool _joined      = false;  // Other shapes come on top of them.
    bool _even        = false;  // The blur goes once around: each ring has one cover.
    bool _forward     = true;  // The direction of the blur in the table.
    uint32_t _version = 0;     // Of the figure that is in the table.
    uint32_t _pattern = 0;     // Of the shapes that stay.
    uint32_t _zero    = 0;     // The angle of the whole eye now, in the unit of the outlines: the table leaves it out.
    uint32_t _offset  = 0;     // The same with 65536 for a full turn: the pixels look the table up that much back.

    void flatten();
    void turn(int half, const EyeFigure& figure);
    void shade(int half, const Iris& iris);
    void keep(int ring);
    bool blur(int ring);
    enum class Which : uint8_t { All, Staying, Others };
    void turnOutlines(int half, const EyeFigure& figure, const std::array<bool, Classes>& mine, Which which);
    bool sort(int curves, int most);
    void fill(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const;
    void fillAway(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const;
    void turnAway(EyeFigure::Point* points) const;
    void drawOutlines(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    template <bool Even>
    void drawBlocks(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    void drawEven(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    void drawTurned(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
};

}  // namespace eyes
