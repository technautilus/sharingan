/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "eye_figure.h"
#include "eyeball.h"
#include "fast_memory.h"
#include "iris.h"
#include "lids.h"
#include "part_times.h"
#include <array>
#include <cstddef>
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
 *
 * The eye can be more than the flat round pattern in the middle: a ball that looks somewhere (eyeball.h), with light
 * in the whole opening between its lids. Then only the first method draws it, at any speed: the outlines go to where
 * the ball shows them, and every pixel of the opening gets the colour of its place on the ball.
 */
class EyeRaster {
public:
    static constexpr int StripRows = 16;
    static constexpr int Strips    = (ScreenSize + StripRows - 1) / StripRows;
    static constexpr int Halves    = 2;  // Of the work: one for each core.
    static constexpr int HalfRows  = StripRows / Halves;  // Of a strip, one half above the other.
    // From this angle of the blur on the table of the fast spin is used, in radians.
    static float turnArc()
    {
        return 0.050f / pattern_size();
    }

    EyeRaster();

    // Before a frame: how the ball stands, and the lids before it, if there are any, as they are set for this frame.
    // Whole, there is light in all of the opening between them, and else only in the iris.
    void look(const Eyeball::Pose& pose, const Lids* lids = nullptr, bool whole = false)
    {
        _next_pose    = pose;
        _next_opening = lids;
        _next_whole   = lids && whole;
    }
    // The columns in which the light of the iris is, as long as it is the flat round pattern in the middle.
    static int irisFrom()
    {
        return ScreenSize / 2 - int(Radius * pattern_size()) - 1;
    }
    static int irisTo()
    {
        return ScreenSize / 2 + int(Radius * pattern_size()) + 1;
    }

    // Whether these rows are nothing but night in this frame, for the flat round pattern alone: it does not reach
    // them. Where the eye has lids, they know it.
    bool dark(int top, int rows) const
    {
        return _plain && (top + rows <= irisFrom() || top >= irisTo());
    }

    // A frame begins with this. The arc is the angle that the eye has turned in the time that is blurred. Split, the
    // shapes are seen twice, each half as dark and so many radians apart, about where they are: an afterimage. That
    // takes the second outline of the blur, so it is only seen while the eye hardly turns.
    void begin(const EyeFigure& figure, float scale, float arc, float split = 0.0f);
    // The light of the inks of the figure in this frame, 0..1. An ink takes no part in the breath and the glow of the
    // iris, but gets dark with it: all of it by `dim`, and from the pupil on by `dark`, as Iris::darken(). So far each
    // ink of an eye is lit, 0..1, as Pose::ink1 says of the first. What is lit does not get dark with the iris.
    using Lit = std::array<float, MostInks>;
    void light(const EyeFigure& figure, float light, float dim = 0.0f, float dark = 0.0f, const Lit& lit = {});
    // Then this for both halves, which may run at the same time. Each needs its half of the iris of this frame.
    void build(int half, const EyeFigure& figure, const Iris& iris);
    // and this.
    void end();

    // The first column of a strip that is drawn, an even number. As many are left out at the right.
    static int border(int strip);
    // Draws the upper or the lower half of a strip. The pixels are those of the whole strip, without the border, in the
    // byte order of the panel. Both halves may be drawn at the same time.
    void draw(int strip, int half, const Iris& iris, uint16_t* pixels);

    // For the tests: the squared distance in the round pattern, in squared pixels, that a pixel of the ball is drawn
    // with. After build(), with a ball that is not the flat pattern. Under a shape a row counts on from the pixel in
    // which the last edge was: that may be another place by a hair than the one that is asked for at the pixel itself.
    float seenAt(int x, int y, int from) const;
    float seenAt(int x, int y) const
    {
        return seenAt(x, y, x);
    }
    // For the measurement: outlines drawn for each shape, 0 with the table of the fast spin.
    int copies() const
    {
        return _turning ? 0 : _copies;
    }
    // Outlines that this frame should have and has not, as the bands have no room for their edges: those of the second
    // image of a split pattern, or all.
    int lacking() const
    {
        return _alone || (_full && !_turning) ? _count : 0;
    }
    // And where the time went since the last call. Not while a half is at work.
    PartTimes takeTimes()
    {
        PartTimes times = _times[0];
        times += _times[1];
        _times = {};
        return times;
    }
    // Its parts that should lie in the fast memory, each with its name.
    template <typename Each>
    void parts(Each&& each) const
    {
        each("outlines", _work.get());
        each("places", _places.get());
        each("shades", _shades.get());
    }
    // Edges in the bands that they cross: so many have room, and so many are there in this frame. A pattern that
    // fills the screen needs most. The tests see that every eye leaves room.
    static constexpr auto links_at = [](float size) { return int(12000 * size); };
    static constexpr int MaxLinks  = links_at(LargestSize);
    int links() const
    {
        return _turning ? 0 : _first[_layers - 1][Bands];
    }

private:
    // What the ball shows of the iris: for every pixel the squared distance, in the round pattern, of what is seen
    // there. Beyond the rim it is the square form of the turned flat disc. Inside the rim the bowl adds to that: there
    // each row has a curve of the fourth degree. The pixels of a row follow both by adding, with whole numbers.
    struct Seen {
        static constexpr int Bits     = 10;  // Steps in a squared pixel: the form of a far corner still fits.
        // The squared distance is asked at every fourth pixel of a row, and goes straight between: that is right to a
        // sixteenth of a place in the tables, and leaves little to do for a pixel.
        static constexpr int Block    = 4;
        static constexpr int StepBits = 16;  // Steps in what the squared distance grows by from one block to the next,
        static constexpr int GrowBits = 22;  // in what that grows by,
        static constexpr int BendBits = 26;  // and in the two numbers after it, which are small.
        Eyeball ball;
        float xx = 1.0f, xy = 0.0f, yy = 1.0f;  // The square form, from the middle of the rim in pixels,
        float unxx = 1.0f;                      // and one over its first number.
        float middle_x = 0.0f, middle_y = 0.0f;
        // The squared distance at a pixel, and what is added for each block on the way along the row.
        struct Run {
            int32_t square, step, grow, bend, more;

            // One block further on.
            void on()
            {
                square += step >> (StepBits - Bits);
                step += grow >> (GrowBits - StepBits);
                grow += bend >> (BendBits - GrowBits);
                bend += more;
            }
            // What each pixel adds inside the block that begins here.
            int32_t each() const
            {
                return step >> (StepBits - Bits + 2);
            }
            Run after(int blocks) const;
            // The squared distance so many pixels further on.
            int32_t at(int pixels) const
            {
                const Run run = after(pixels / Block);
                return run.square + pixels % Block * run.each();
            }
        };
        // The pixels of a row whose middle is inside the rim, and the run from the first of them on. None in a row
        // that the iris does not reach.
        struct Row {
            int16_t from, to;
            Run run;
        };
        std::array<Row, ScreenSize> rows;
        int top = 0, bottom = 0;  // The rows of the iris,
        int left = 0, right = 0;  // and all its columns.
        bool far = false;         // Some of the opening between the lids lies beyond the tables of colours.
        // Where the part of the shapes that stays red may be.
        int core_left = 0, core_right = 0, core_top = 0, core_bottom = 0;

        Run flat(int x, int y) const;
        // Whether an effect can make the iris so small that the numbers of a row have no room. A build that is given
        // its pack must expect it. Of those that are compiled, one with a small iris.
        static constexpr bool Eased = styles::Live || feel::Size < 0.3f;
        struct Bulge;
        template <typename Any>  // So a build without need has nothing of it.
        static float part_with_room(const Any& row, float disc, float length, float before, int pixels);
        void within(int y, float square, int& from, int& to) const;
    };

    static constexpr int Bands     = Strips * Halves;
    static constexpr int MaxCopies = 2;
    static constexpr int MaxCurves = EyeFigure::MaxShapes * MaxCopies;
    static constexpr int MostTwice = 3200;  // Edges in bands, with two copies of each shape for a blur.
    static_assert(MostTwice <= links_at(SmallestSize));
    static constexpr int Words     = (ScreenSize + 2 + 31) / 32;

    // The table of the fast spin has one cell for 2 by 2 pixels, as the picture is not sharp then.
    static constexpr int Blocks = ScreenSize / 2;  // In a row, and rows of them.
    static constexpr int Centre = Blocks / 2;      // The block in the middle of the screen.
    // The round pattern of a size reaches so many blocks from the middle, and a little room: the tables hold no more
    // than that. The rings are two pixels wide. Nothing can be seen in the last one.
    static constexpr auto reach_at     = [](float size) { return std::min(int(Centre * size) + 3, Centre); };
    static constexpr auto rings_at     = [](float size) { return reach_at(size) + 1; };
    static constexpr auto distances_at = [](float size) { return 2 * rings_at(size) - 1; };
    static constexpr int MostReach     = reach_at(LargestSize);
    static constexpr int MostRings     = rings_at(LargestSize);
    static constexpr int Angles = 256;
    static constexpr int MeanAt = Angles + 4;  // Bytes from the beginning of a ring.
    // A turn that goes on does not make the whole table new in one frame: each half of the work has two classes of
    // rings, and makes at most one of them new.
    static constexpr int Classes = 2 * Halves;
    // The colours under a blurred shape: for every distance in pixels, in 17 steps from black to the colour of the
    // iris, and each step twice, for a pattern that hides the steps of the panel's colours.
    static constexpr int ShadeSteps = 16;
    static constexpr int ShadeRow   = (ShadeSteps + 1) * Halves;
    static constexpr int MostDistances = distances_at(LargestSize);

    struct Outlines {
        std::array<EyeFigure::Point, MaxCurves * PointsEach> points;
        // Number of the point where an edge ends, band by band. Where the size is only known at the start they come
        // last, as so many are there as the size asks for.
        using Edges = std::array<uint16_t, MaxLinks>;
#ifndef EYES_STYLES_LIVE
        Edges edges;
#endif
        std::array<std::array<std::array<int16_t, ScreenSize + 2>, HalfRows>, Halves> cover;
#ifdef EYES_STYLES_LIVE
        Edges edges;
#endif
    };
    // First the changes of the cover from one angle to the next. Then, in the same place, one byte for each angle:
    // the blurred cover, 255 for all, and the first one once more at the end.
    // Behind it is the mean of this ring and the next one, for the places half way between them.
    using Ring = std::array<int16_t, Angles + 4>;
    union Work {
        Outlines outlines;
        std::array<Ring, MostRings> rings;
        Work() {}
    };
    // Distance and angle of every block in an eighth of what the pattern reaches; the rest are mirror images.
    using Places = std::array<uint16_t, (MostReach + 1) * (MostReach + 2) / 2>;
    static_assert(ShadeRow % 2 == 0);  // Two pixels are written at once.
    using Shades = std::array<std::array<uint16_t, ShadeRow>, MostDistances>;
    struct Range {
        int from, to;
    };
    struct Blur {
        uint32_t arc    = 0;  // The angle of the blur without its direction, 65536 for a full turn.
        uint32_t window = 0;  // Where the blur of an angle begins, in the same unit.
        uint32_t share  = 0;  // Turns the sum over the arc into a mean.
    };

public:
    // Its tables in the fast memory, in the order of parts(), for a pattern of this size.
#ifdef EYES_STYLES_LIVE
    static constexpr auto tables_at = [](float size) {
        return std::array<std::size_t, 3>{
            offsetof(Outlines, edges) + links_at(size) * sizeof(Outlines::Edges::value_type),
            (reach_at(size) + 1) * (reach_at(size) + 2) / 2 * sizeof(Places::value_type),
            distances_at(size) * sizeof(Shades::value_type)};
    };
#else
    static constexpr auto tables_at = [](float) {
        return std::array<std::size_t, 3>{sizeof(Work), sizeof(Places), sizeof(Shades)};
    };
#endif

private:
#ifdef EYES_STYLES_LIVE
    // The outlines need more than the rings at both ends, and both grow evenly with the size: so at every size between.
    static_assert(tables_at(SmallestSize)[0] >= rings_at(SmallestSize) * sizeof(Ring) &&
                  tables_at(LargestSize)[0] >= rings_at(LargestSize) * sizeof(Ring));
    const Fast<Work> _work     = make_fast_beginning<Work>(tables_at(pattern_size())[0]);
    const Fast<Places> _places = make_fast_beginning<Places>(tables_at(pattern_size())[1]);
    const Fast<Shades> _shades = make_fast_beginning<Shades>(tables_at(pattern_size())[2]);
#else
    const Fast<Work> _work     = make_fast<Work>();
    const Fast<Places> _places = make_fast<Places>();
    const Fast<Shades> _shades = make_fast<Shades>();
#endif
    // The rings of the shapes that stay, before the blur: all of them while the outlines wait for their change, and those
    // that the eye had before while others join them. Then only the others and the blur are made anew.
    using Cells              = std::array<std::array<uint8_t, Angles>, MostRings>;
    const Fast<Cells> _cells = make_slow<Cells>();
    std::array<uint8_t, ScreenSize> _half_width;  // Pixels of the iris right of the middle in each row.
    std::array<bool, MaxCurves> _hole{};
    std::array<uint8_t, MaxCurves> _layer{};  // 0 for a black outline, or the place of its ink, counted from 1.
    // Of the edges of each band: first those of all black shapes, then those of each ink.
    std::array<std::array<uint16_t, Bands + 1>, 1 + EyeFigure::MaxInks> _first{};
    struct Tint {
        uint16_t pixel;  // In the byte order of the panel.
        uint8_t part;    // Of 32: so much of what lies below is covered.
    };
    std::array<Tint, EyeFigure::MaxInks> _tints{};
    // What an ink needs whose shapes light up one after the other (Ink::wave). It is read once or twice for a band, so
    // it may lie in the slow memory.
    struct Waves {
        std::array<bool, EyeFigure::MaxInks> on;          // Some of its shapes are further on than others,
        std::array<Tint, EyeFigure::MaxInks> rest, lit;   // between these two.
        std::array<uint8_t, EyeFigure::MaxShapes> step;   // How far a shape is, in 32 steps.
        std::array<uint8_t, EyeFigure::MaxShapes> order;  // EyeFigure::order().
        std::array<uint8_t, MaxCurves> curves;  // The outlines in this order: so those with one step lie together.
    };
    const Fast<Waves> _waves = make_slow<Waves>();
    std::array<std::array<std::array<uint32_t, Words>, HalfRows>, Halves> _touched{};
    std::array<Range, Classes> _found{};  // Rings with something in them, in each class.
    std::array<Blur, Classes> _blurs{};   // The blur that the rings of each class have now.
    std::array<bool, Classes> _due{};     // The classes that are made new in this frame.
    std::array<uint8_t, MostRings> _edged{};   // Rings that an edge has been written to.
    std::array<uint8_t, MostRings> _filled{};  // Kept rings with something in them.
    std::array<PartTimes, Halves> _times{};
    Range _busy{};
    Seen _seen;
    Eyeball::Pose _pose, _next_pose;
    const Lids* _opening      = nullptr;  // Light is put between these lids only:
    const Lids* _next_opening = nullptr;
    bool _whole       = false;  // in all of the opening, not only in the iris.
    bool _next_whole  = false;
    bool _plain       = true;   // The flat round pattern in the middle, and night around it.
    bool _curved      = false;  // The curves of the rows are those of this position of the ball,
    bool _measure     = false;  // or they are made in this frame.

    int _count        = 0;  // Shapes of the figure.
    int _copies       = 1;
    int _layers       = 1;  // The black one, and one for each ink.
    bool _waving      = false;  // The figure has an ink with a wave.
    bool _turning     = false;
    bool _fresh       = true;   // The outlines must be made again for this frame.
    bool _kept        = false;  // Those of the resting figure are ready.
    float _scale      = 1.0f;
    float _back       = 0.0f;  // The angle of the blur, in radians.
    float _split      = 0.0f;  // The shapes are seen twice, this far apart.
    uint32_t _drawn   = 0;     // The version of the figure in this frame,
    uint32_t _single  = ~0u;   // and the one that has too many edges to be seen twice.
    bool _alone       = false;  // It should be, and is not.
    bool _full        = false;  // There are too many edges to draw it at all.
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
    void thin();
    void fill(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const;
    void fillSeen(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const;
    static void fillBlocks(uint16_t* pixel, int blocks, Seen::Run& along, const uint16_t* base0, const uint16_t* base1);
    void stand();
    void curve(int half);
    void boundCore(const Iris& iris);
    void project(EyeFigure::Point* points) const;
    struct Laid;
    void crossRows(int top, int rows, int half, const uint16_t* edge, const uint16_t* last);
    void layAny(uint16_t* line, int x, int to, int cover, Laid& laid, const Iris& iris) const;
    void layRow(uint16_t* line, int word, uint32_t* touched, int16_t* sums, int shift, Laid& laid,
                const Iris& iris) const;
    std::pair<int, int> seenIn(int y, int left, int width) const;
    void layBlack(int top, int rows, int half, int left, int width, int shift, const Iris& iris, uint16_t* pixels);
    void layInk(uint16_t* line, uint32_t* touched, int16_t* sums, int shift, int first, int end, Tint tint) const;
    Tint waving(int ink, int shape) const;
    void drawOutlines(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    template <bool Even>
    void drawBlocks(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    void drawEven(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
    void drawTurned(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels);
};

}  // namespace eyes
