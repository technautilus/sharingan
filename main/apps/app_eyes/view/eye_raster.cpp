/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_raster.h"
#include "fast_math.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <numbers>

namespace eyes {

namespace {

constexpr float Pi     = std::numbers::pi_v<float>;
constexpr int Sub      = 64;  // Steps in a pixel, as in the points of the figure.
constexpr int SubBits  = 6;
constexpr int Places   = 32;  // Steps for the place of an edge inside a pixel.
constexpr int PlaceBit = 2;   // From twice Sub to Places.
constexpr int Full     = Sub * Places;  // The sum of a covered pixel. 16 outlines may lie on top of each other.
constexpr int Middle   = ScreenSize / 2;
constexpr int Within   = int(233 * 233 * feel::Size * feel::Size);  // The iris.

constexpr float SharpArc = 0.010f / feel::Size;  // A shorter blur cannot be seen: 2 pixels at the rim.

// The place of a block: its angle with 1024 for a full turn, so 4 steps from one angle of the table to the next, and
// above that its distance in half rings.
constexpr int PlaceBits   = 8;
constexpr int PlaceTurn   = 1024;
constexpr int FineTurn    = 65536;  // The table is looked up this fine, so that a slow turn is smooth too.
constexpr int FineShift   = 6;      // From the angle of a place to that.
constexpr int FineBits    = 8;      // Steps from one angle of the table to the next.
constexpr uint32_t Black  = 253;  // A blurred cover from here on is all black.
constexpr uint32_t Clear  = 6;    // And below this it cannot be seen. The colour of a block is coarser than the iris.
// A blur that differs by less than one part in this many from that in the table is left as it is.
constexpr uint32_t BlurNear = 16;

static_assert(PointUnit * Sub == 1.0f);
static_assert((2 * Sub) >> PlaceBit == Places);
static_assert(EyeFigure::FullTurn == 256 * Sub);
static_assert(PlaceTurn << FineShift == FineTurn && FineTurn >> FineBits == 256);
static_assert(ScreenSize % 2 == 0);

// The three colours of a pixel in the byte order of the panel, with room above each to multiply by up to 32.
constexpr uint32_t Apart = 0x03E0FC1F;

inline uint32_t spread(uint32_t pixel)
{
    return (pixel >> 3 | pixel << 13) & Apart;
}
// And back, from a sum of 32 parts.
inline uint16_t gather(uint32_t sum)
{
    return uint16_t((sum >> 2 & 0xE0F8) | (sum >> 18 & 0x1F07));
}
// The part is 0..32.
inline uint16_t dim(uint16_t pixel, uint32_t part)
{
    return gather(spread(pixel) * part);
}
inline uint16_t blend(uint16_t first, uint16_t second, uint32_t part)
{
    return gather(spread(first) * part + spread(second) * (32 - part));
}

// Pixels right of the middle in a row whose squared distance is below a limit.
int width_within(int y, int limit)
{
    const int dy     = y - Middle;
    const int height = dy * dy + dy;
    if (height >= limit) return 0;
    // The quick root may be a little too small or too large.
    int width = int(quick_root(float(limit - height))) + 2;
    while ((width - 1) * width + height >= limit) --width;
    return width;
}

// Pixels of the round screen right of the middle in a row.
int half_width(int y)
{
    return std::min(width_within(y, 233 * 233), Middle);
}

// Part of an edge inside one row. It covers what is right of it. Tells the cells it has touched.
template <int Width, typename Touch>
inline void add(int16_t* cover, int from, int to, int height, Touch touch)
{
    constexpr int Right = Width * Sub;
    from                = std::clamp(from, 0, Right);
    to                  = std::clamp(to, 0, Right);
    if (from > to) std::swap(from, to);
    int x          = from >> SubBits;
    const int last = to >> SubBits;
    touch(x, last + 1);
    if (x == last) {
        const int places = ((from & (Sub - 1)) + (to & (Sub - 1))) >> PlaceBit;
        cover[x] += height * (Places - places);
        cover[x + 1] += height * places;
        return;
    }
    const auto cell = [&](int at, int part, int places) {
        places >>= PlaceBit;
        cover[at] += part * (Places - places);
        cover[at + 1] += part * places;
    };
    // The heights of all cells must add up exactly, or a line would run to the end of the row.
    const int per_step = height * 65536 / (to - from);
    int sum            = ((x + 1) * Sub - from) * per_step + (1 << 15);
    int done           = sum >> 16;
    cell(x, done, (from & (Sub - 1)) + Sub);
    for (++x; x < last; ++x) {
        sum += per_step * Sub;
        const int until = sum >> 16;
        cell(x, until - done, Sub);
        done = until;
    }
    cell(last, height - done, to & (Sub - 1));
}

// All rows of an edge from (x0, y0) to (x1, y1) that lie in 0..rows.
template <typename Row>
inline void each_row(int x0, int y0, int x1, int y1, int rows, bool hole, Row use)
{
    if (y0 == y1) return;
    const bool down = y0 < y1;
    if (!down) std::swap(x0, x1), std::swap(y0, y1);
    const int from = std::max(y0, 0);
    const int to   = std::min(y1, rows * Sub);
    if (from >= to) return;
    const int sign = down != hole ? 1 : -1;
    int row        = from >> SubBits;
    if ((to - 1) >> SubBits == row && from == y0 && to == y1) {  // Most are short.
        use(row, x0, x1, (to - from) * sign);
        return;
    }
    const int slope = (x1 - x0) * 4096 / (y1 - y0);
    int place       = x0 * 4096 + slope * (from - y0);
    for (int y = from; y < to; ++row) {
        const int next   = std::min((row + 1) << SubBits, to);
        const int before = place;
        place += slope * (next - y);
        use(row, before >> 12, place >> 12, (next - y) * sign);
        y = next;
    }
}

// Where the blocks of one row of the table of places begin: the row is that of the smaller of the two distances.
constexpr int places_row(int smaller, int centre)
{
    return smaller * (centre + 1) - smaller * (smaller - 1) / 2;
}

// The four pixels of a block, row by row, under a cover that is not all black.
inline std::array<uint16_t, 4> block_of(const uint16_t* shade, uint32_t cover)
{
    const uint32_t light = 256 - cover;
    return {shade[((light + 2) >> 4) * 2], shade[((light + 10) >> 4) * 2 + 1], shade[((light + 14) >> 4) * 2 + 1],
            shade[((light + 6) >> 4) * 2]};
}

}  // namespace

EyeRaster::EyeRaster()
{
    uint16_t* place = _places->data();
    for (int small = 0; small <= Centre; ++small) {
        for (int large = small; large <= Centre; ++large) {
            const int ring  = std::min(int(std::lround(2.0f * std::hypot(float(large), float(small)))), 2 * (Rings - 1));
            const int angle = int(std::lround(std::atan2(float(small), float(large)) * (PlaceTurn / (2.0f * Pi))));
            *place++        = uint16_t(ring << PlaceBits | angle);
        }
    }
    static_assert(PlaceTurn / 8 < 1 << PlaceBits && 2 * Rings <= 1 << (16 - PlaceBits));
    for (int y = 0; y < ScreenSize; ++y) _half_width[y] = uint8_t(std::min(width_within(y, Within), Middle));
}

int EyeRaster::border(int strip)
{
    // The widest row of the strip is the one nearest to the middle.
    const int top    = strip * StripRows;
    const int bottom = std::min(top + StripRows, ScreenSize) - 1;
    if (top < Middle && bottom >= Middle) return 0;
    return (Middle - half_width(top < Middle ? bottom : top)) & ~1;
}

void EyeRaster::look(float x, float y)
{
    constexpr float IrisRadius = Radius * feel::Size;
    _next_gaze                 = {};
    _next_gaze.x               = int(std::lround(x * IrisRadius));
    _next_gaze.y               = int(std::lround(y * IrisRadius));
    if (!_next_gaze.away()) return;
    const float square = x * x + y * y;
    const float narrow = std::max(1.0f - square / (feel::Eyeball * feel::Eyeball), 0.2f);  // Squared.
    const float across = inverse_root(square);
    const float more   = Gaze::Whole * (1.0f / narrow - 1.0f);
    _next_gaze.nx      = x * across;
    _next_gaze.ny      = y * across;
    _next_gaze.less    = 1.0f - quick_root(narrow);
    _next_gaze.xx      = int(more * _next_gaze.nx * _next_gaze.nx);
    _next_gaze.xy      = int(more * _next_gaze.nx * _next_gaze.ny);
    _next_gaze.yy      = int(more * _next_gaze.ny * _next_gaze.ny);
}

void EyeRaster::begin(const EyeFigure& figure, float scale, float arc)
{
    const float length = std::fabs(arc);
    const bool resting = figure.resting() && scale == 1.0f;
    const bool tabled  = _turning;  // The table of the last frame is still there.
    _turning           = length >= TurnArc && !resting;
    // The table is only for the middle. A key or a finger brings the look back in three pictures, and most of the way
    // is done before the eye turns so fast.
    if (_turning) _next_gaze = {};
    _fresh             = _turning || !resting || !_kept || !(_gaze == _next_gaze);
    _gaze              = _next_gaze;
    _kept              = !_turning && resting;
    if (!_fresh) return;

    scale *= feel::Size;
    _count = figure.count();
    if (_turning) {
        Blur blur;
        blur.arc    = uint32_t(std::min(length * (FineTurn / (2.0f * Pi)) + 0.5f, float(FineTurn)));
        blur.window = arc > 0.0f ? 0 : FineTurn - blur.arc;
        blur.share  = (1u << 24) / blur.arc;
        const float turned   = std::remainder(figure.turned(), 2.0f * Pi);
        const uint32_t angle = uint32_t(int32_t(std::lround(turned * (FineTurn / (2.0f * Pi)))));
        const bool forward   = arc > 0.0f;
        if (tabled && !figure.changing() && figure.version() == _version && scale == _scale && forward == _forward) {
            // Only the whole eye has turned. Each half makes new the class whose blur is furthest from the right one.
            _due.fill(false);
            _store = _stored = _joined = false;
            const auto far = [&](int c) {
                const uint32_t has = _blurs[c].arc;
                return has > blur.arc ? has - blur.arc : blur.arc - has;
            };
            for (int half = 0; half < Halves; ++half) {
                const int c = far(half) >= far(half + Halves) ? half : half + Halves;
                _due[c]     = far(c) * BlurNear > _blurs[c].arc;
            }
        } else {
            _due.fill(true);
            _joined  = figure.joining();
            _stored  = tabled && _store && figure.pattern() == _pattern && scale == _scale;
            _store   = _joined || figure.waiting();
            _version = figure.version();
            _pattern = figure.pattern();
            _forward = forward;
        }
        for (int c = 0; c < Classes; ++c) {
            if (_due[c]) _blurs[c] = blur;
        }
        _even   = std::all_of(_blurs.begin(), _blurs.end(), [](const Blur& b) { return b.arc >= uint32_t(FineTurn); });
        _scale  = scale;
        _zero   = (angle + 2) >> 2;  // Rounded as the figure does it.
        _offset = angle & (FineTurn - 1);
        return;
    }
    _scale = scale;
    _back  = resting ? 0.0f : arc;
    _copies = length < SharpArc || resting ? 1 : MaxCopies;
    for (int curve = 0; curve < _copies * _count; ++curve) _hole[curve] = figure.hole(curve % _count);
}

void EyeRaster::build(int half, const EyeFigure& figure, const Iris& iris)
{
    if (!_fresh) return;
    if (_turning) {
        turn(half, figure);
        shade(half, iris);
        return;
    }
    // Each copy stands for one part of the way of the blur.
    PartClock clock;
    std::memset(&_work->outlines.cover[half], 0, sizeof(_work->outlines.cover[half]));
    for (int curve = half; curve < _copies * _count; curve += Halves) {
        const float back = _back * (curve / _count + 0.5f) / _copies;
        EyeFigure::Point* const points = &_work->outlines.points[curve * PointsEach];
        figure.outline(curve % _count, back, _scale, points);
        if (_gaze.away()) turnAway(points);
    }
    clock.to(_times[half].outlines);
}

// Moves an outline to where the eye looks, and presses it together in that direction.
void EyeRaster::turnAway(EyeFigure::Point* points) const
{
    constexpr float Centre = Middle * Sub;
    const float x = Centre + _gaze.x * Sub + 0.5f, y = Centre + _gaze.y * Sub + 0.5f;
    const float px = _gaze.nx * _gaze.less, py = _gaze.ny * _gaze.less;
    for (int k = 0; k < PointsEach; ++k) {
        const float dx = points[k].x - Centre, dy = points[k].y - Centre;
        const float along = dx * _gaze.nx + dy * _gaze.ny;
        points[k]         = {int16_t(x + dx - along * px), int16_t(y + dy - along * py)};
    }
}

void EyeRaster::end()
{
    if (!_fresh) return;
    if (_turning) {
        _busy = {Rings, -1};
        for (const Range& found : _found) _busy = {std::min(_busy.from, found.from), std::max(_busy.to, found.to)};
        // An outline has no angle in the very middle of the screen. The cover there is that of the ring around it.
        constexpr int Around = 2;
        const auto* around   = reinterpret_cast<const uint8_t*>(_work->rings[Around].data());
        int sum              = 0;
        for (int i = 0; i < Angles; ++i) sum += around[i];
        for (int ring = 0; ring < Around; ++ring) std::memset(_work->rings[ring].data(), sum / Angles, Angles + 1);
        if (sum >= Angles) _busy = {0, std::max(_busy.to, Around)};
        if (std::find(_due.begin(), _due.end(), true) == _due.end()) {
            if (_even) flatten();
            return;
        }
        // Half way between two rings the cover is the mean of both. It is kept in the free half of the ring.
        for (int ring = std::max(_busy.from - 1, 0); ring <= std::min(_busy.to, Rings - 2); ++ring) {
            const auto* a = reinterpret_cast<const uint32_t*>(_work->rings[ring].data());
            const auto* b = reinterpret_cast<const uint32_t*>(_work->rings[ring + 1].data());
            auto* mean    = reinterpret_cast<uint32_t*>(_work->rings[ring].data()) + MeanAt / 4;
            for (int i = 0; i < Angles / 4; ++i) mean[i] = (a[i] | b[i]) - ((a[i] ^ b[i]) >> 1 & 0x7F7F7F7F);
            reinterpret_cast<uint8_t*>(mean)[Angles] = uint8_t(mean[0]);
        }
        if (_even) flatten();
        return;
    }
    // An eye with so many edges is drawn once, a little behind: twice would take longer than a refresh.
    PartClock clock;
    if (_copies > 1 && !sort(_copies * _count, MostTwice)) _copies = 1;
    if (_copies == 1) sort(_count, MaxLinks);
    clock.to(_times[0].sort);
}

// One cover for each ring gives the same four pixels for all of its blocks. They take the place of the first shades.
void EyeRaster::flatten()
{
    const auto* table = reinterpret_cast<const uint8_t*>(_work->rings.data());
    const int from    = std::max(2 * _busy.from - 1, 0);
    const int to      = std::min(2 * _busy.to + 1, Distances - 1);
    for (int distance = from; distance <= to; ++distance) {
        const uint32_t cover = table[(distance >> 1) * sizeof(Ring) + (distance & 1) * MeanAt];
        auto& shades         = (*_shades)[distance];
        std::array<uint16_t, 4> pixels{};
        if (cover < Black) pixels = block_of(shades.data(), cover);
        std::copy(pixels.begin(), pixels.end(), shades.begin());
    }
}

// Puts every edge into the bands it crosses. False, and nothing to draw, if there are more than so many.
bool EyeRaster::sort(int curves, int most)
{
    constexpr int Height = Sub * HalfRows;
    static_assert(std::has_single_bit(unsigned(Height)));
    constexpr int Shift = std::countr_zero(unsigned(Height));
    std::array<uint16_t, Bands + 1> count{};
    const auto each = [&](auto use) {
        const EyeFigure::Point* points = _work->outlines.points.data();
        for (int c = 0; c < curves; ++c, points += PointsEach) {
            int before = points[PointsEach - 1].y;
            for (int k = 0; k < PointsEach; ++k) {
                const int y    = points[k].y;
                const int low  = std::min(y, before);
                const int high = std::max(y, before);
                before         = y;
                if (low == high || high <= 0) continue;
                const int first = std::max(low, 0) >> Shift;
                const int last  = std::min((high - 1) >> Shift, Bands - 1);
                for (int b = first; b <= last; ++b) use(b, uint16_t(c * PointsEach + k));
            }
        }
    };
    each([&](int band, uint16_t) { ++count[band]; });
    int sum = 0;
    for (int b = 0; b <= Bands; ++b) {
        _first[b] = uint16_t(std::min(sum, most));
        sum += count[b];
        count[b] = _first[b];
    }
    if (sum > most) {
        _first.fill(0);
        return false;
    }
    each([&](int band, uint16_t edge) { _work->outlines.edges[count[band]++] = edge; });
    return true;
}

// Writes the outlines into the rings of this half that are due, as changes from one angle to the next, and blurs
// them. The table leaves out the angle of the whole eye.
void EyeRaster::turn(int half, const EyeFigure& figure)
{
    std::array<bool, Classes> mine{};
    for (int c = half; c < Classes; c += Halves) mine[c] = _due[c];
    if (!mine[half] && !mine[half + Halves]) return;

    PartClock clock;
    if (_store && !_stored) {
        turnOutlines(half, figure, mine, Which::Staying);
        for (int ring = half; ring < Rings; ring += Halves) keep(ring);
    }
    if (!_store || _joined) turnOutlines(half, figure, mine, _store ? Which::Others : Which::All);
    clock.to(_times[half].table);

    for (int c = half; c < Classes; c += Halves) {
        if (!mine[c]) continue;
        Range found{Rings, -1};
        for (int ring = c; ring < Rings; ring += Classes) {
            if (!(_edged[ring] || (_store && _filled[ring])) || !blur(ring)) continue;
            found.from = std::min(found.from, ring);
            found.to   = ring;
        }
        _found[c] = found;
    }
    clock.to(_times[half].blur);
}

void EyeRaster::turnOutlines(int half, const EyeFigure& figure, const std::array<bool, Classes>& mine, Which which)
{
    constexpr int Turn = Angles * Sub;
    auto& rings        = _work->rings;
    for (int ring = half; ring < Rings; ring += Halves) {
        if (!mine[ring % Classes]) continue;
        rings[ring].fill(0);
        _edged[ring] = 0;
    }
    const int zero = int(_zero);

    const auto edge = [&](int a0, int r0, int a1, int r1, bool hole) {
        // The angle takes the place of x: an edge that goes out covers what follows it.
        // By angle and distance the picture is mirrored, and with it the direction of the outlines.
        each_row(a0, r0, a1, r1, Rings - 1, !hole, [&](int row, int from, int to, int height) {
            if (!mine[row % Classes]) return;
            _edged[row] = 1;
            add<Angles>(rings[row].data(), from, to, height, [](int, int) {});
        });
    };
    // Where an outline crosses the end of the table, and which way: 1 if the angle grows.
    struct Crossing {
        int ring, way;
    };
    constexpr int MaxCrossings = 16;
    std::array<Crossing, MaxCrossings> crossings;
    std::array<EyeFigure::Polar, EyeFigure::MaxPolar> points;
    for (int i = 0; i < _count; ++i) {
        if (which != Which::All && figure.stays(i) != (which == Which::Staying)) continue;
        const bool hole = figure.hole(i);
        const int count = figure.polar(i, _scale, points.data());
        for (int k = 0; k < count; ++k) points[k].angle = int16_t((points[k].angle - zero) & (Turn - 1));
        // A ring has the middle of its two pixels at an even distance. In the middle of the screen there is no
        // angle: take that of a neighbour.
        const auto ring_of = [&](int k) { return (points[k].distance + Sub) >> 1; };
        for (int pass = 0; pass < 2; ++pass) {
            for (int k = 0; k < count; ++k) {
                if (points[k].distance < Sub / 2) points[k].angle = points[(k + count - 1) % count].angle;
            }
        }
        int crossed = 0;
        for (int k = 0; k < count; ++k) {
            const int next = k + 1 < count ? k + 1 : 0;
            const int a = points[k].angle, ra = ring_of(k), rb = ring_of(next);
            int way = points[next].angle - a;
            if (way > Turn / 2) way -= Turn;
            if (way < -Turn / 2) way += Turn;
            const int b = a + way;
            // A point just at the end of the table is the first one of the table for the edge after it. So this edge
            // has crossed: without that, all rings inside of it would be black for one picture.
            if (b >= 0 && b < Turn) {
                edge(a, ra, b, rb, hole);
                continue;
            }
            const int seam  = b < 0 ? 0 : Turn;
            const int cross = ra + (rb - ra) * (seam - a) / way;
            edge(a, ra, seam, cross, hole);
            edge(Turn - seam, cross, b < 0 ? b + Turn : b - Turn, rb, hole);
            // Sorted by the ring, for what follows.
            if (crossed == MaxCrossings) {
                b < 0 ? edge(0, cross, 0, 0, hole) : edge(0, 0, 0, cross, hole);
                continue;
            }
            int at = crossed++;
            for (; at > 0 && crossings[at - 1].ring > cross; --at) crossings[at] = crossings[at - 1];
            crossings[at] = {cross, b < 0 ? -1 : 1};
        }
        // Across the end of the table: what is inside of a crossing is covered from the beginning of the ring on.
        // Two crossings of a shape take that back for the rings inside of both, which then need no work at all.
        int ways = 0;
        for (int c = 0; c < crossed; ++c) ways += crossings[c].way;
        for (int c = 0, inner = 0; c < crossed; ++c) {
            const int outer = crossings[c].ring;
            for (int n = ways; n > 0; --n) edge(0, inner, 0, outer, hole);
            for (int n = ways; n < 0; ++n) edge(0, outer, 0, inner, hole);
            ways -= crossings[c].way;
            inner = outer;
        }
    }
}

// Writes one of the two shades of every step, from the colours that this half of the iris has just made.
void EyeRaster::shade(int half, const Iris& iris)
{
    constexpr int Near = Iris::NearRadius * Iris::NearRadius;
    // A step is two parts of 32. One shade is rounded down more often and the other one up.
    constexpr uint32_t Quarter = 8 | 8 << 10 | 8 << 21;
    PartClock clock;
    const uint16_t* const base = iris.base(half, 1);
    const uint32_t rounding    = half == 0 ? Quarter : 3 * Quarter;
    for (int distance = 0; distance < Distances; ++distance) {
        const int square   = distance * distance;
        const int index    = square < Near ? square >> Iris::NearShift : (square >> Iris::FarShift) + Iris::FarOffset;
        const uint32_t two = 2 * spread(base[index]);
        uint16_t* shades   = (*_shades)[distance].data() + half;
        uint32_t sum       = rounding;
        for (int step = 0; step <= ShadeSteps; ++step) {
            shades[step * Halves] = gather(sum);
            sum += two;
        }
    }
    clock.to(_times[half].dim);
}

// Turns the changes of one ring into its cover and keeps that.
void EyeRaster::keep(int ring)
{
    const int16_t* const changes = _work->rings[ring].data();
    auto& cells                  = (*_cells)[ring];
    _filled[ring]                = _edged[ring];
    if (!_edged[ring]) return;
    int cover = 0;
    for (int i = 0; i < Angles; ++i) {
        cover += changes[i];
        cells[i] = uint8_t(std::clamp(cover >> 3, 0, 255));
    }
}

// Turns the changes of one ring into its cover, together with what is kept of it, blurred over the arc. False if nothing
// is covered.
FAST_CODE bool EyeRaster::blur(int ring)
{
    static_assert(Angles == 256 && Full == 8 * Angles);
    int16_t* const changes = _work->rings[ring].data();
    // The cells once around, and then again as far as the longest arc reaches over the end.
    std::array<uint8_t, 2 * Angles + Angles / 2 + 2> cells;
    int cover      = 0;
    uint32_t total = 0;
    const uint8_t* const kept = _store && _filled[ring] ? (*_cells)[ring].data() : nullptr;
    if (kept && !(_joined && _edged[ring])) {
        std::memcpy(cells.data(), kept, Angles);
        for (int i = 0; i < Angles; ++i) total += cells[i];
    } else if (kept) {
        for (int i = 0; i < Angles; ++i) {
            cover += changes[i];
            const int cell = std::clamp((cover >> 3) + kept[i], 0, 255);
            cells[i]       = uint8_t(cell);
            total += cell;
        }
    } else {
        for (int i = 0; i < Angles; ++i) {
            cover += changes[i];
            const int cell = std::clamp(cover >> 3, 0, 255);
            cells[i]       = uint8_t(cell);
            total += cell;
        }
    }
    auto* const blurred = reinterpret_cast<uint8_t*>(changes);
    const Blur& arc     = _blurs[ring % Classes];
    if (total == 0 || arc.arc >= uint32_t(FineTurn)) {
        const bool any = total >= Angles;
        // All of the ring: nobody writes the mean behind an empty one, and the changes must not stay there.
        std::memset(blurred, int(total / Angles), any ? Angles + 1 : sizeof(Ring));
        return any;
    }
    std::memcpy(&cells[Angles], &cells[0], Angles);
    std::memcpy(&cells[2 * Angles], &cells[0], cells.size() - 2 * Angles);

    // The arc begins and ends inside a cell: 256 steps in each.
    const uint32_t first = arc.window >> 8, first_part = arc.window & 255;
    const uint32_t last = (arc.window + arc.arc) >> 8, last_part = (arc.window + arc.arc) & 255;
    const uint32_t share = arc.share;
    uint32_t whole       = 0;
    for (uint32_t cell = first; cell < last; ++cell) whole += cells[cell];
    const uint8_t* leaves = &cells[first];
    const uint8_t* comes  = &cells[last];
    for (int i = 0; i < Angles; ++i) {
        const uint32_t out = leaves[i], in = comes[i];
        const uint32_t sum = (whole << 8) + in * last_part - out * first_part;
        blurred[i]         = uint8_t(std::min<uint32_t>((sum * share + (1u << 23)) >> 24, 255));
        whole += in - out;
    }
    blurred[Angles] = blurred[0];
    return true;
}

void EyeRaster::draw(int strip, int half, const Iris& iris, uint16_t* pixels)
{
    const int top  = strip * StripRows + half * HalfRows;
    const int rows = std::min(HalfRows, ScreenSize - top);
    if (rows <= 0) return;
    const int left  = border(strip);
    const int width = ScreenSize - 2 * left;
    pixels += half * HalfRows * width;

    PartClock clock;
    if (_gaze.away()) {
        fillAway(top, rows, left, width, iris, pixels);
    } else {
        fill(top, rows, left, width, iris, pixels);
    }
    clock.to(_times[half].fill);
    if (_turning && _even) {
        drawEven(top, rows, half, left, width, iris, pixels);
    } else if (_turning) {
        drawTurned(top, rows, half, left, width, iris, pixels);
    } else {
        drawOutlines(top, rows, half, left, width, iris, pixels);
    }
}

// The iris alone. Left and right of the middle are the same, so that half the work is enough.
FAST_CODE void EyeRaster::fill(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const
{
    constexpr int Near         = Iris::NearRadius * Iris::NearRadius;
    const uint8_t* const widths = _half_width.data();
    for (int row = 0; row < rows; ++row) {
        const int y           = top + row;
        const int dy          = y - Middle;
        const uint16_t* base0 = iris.base(y, 0);
        const uint16_t* base1 = iris.base(y, 1);
        uint16_t* const line  = pixels + row * width - left;  // By the column on the screen.
        const int part        = widths[y] | 1;                // Then the pixels beside the middle come in pairs.
        const int near        = std::min(width_within(y, Near) | 1, part);

        std::memset(line + left, 0, (Middle - part - left) * sizeof(uint16_t));
        std::memset(line + Middle + part, 0, (Middle - part - left) * sizeof(uint16_t));
        // One at a time near the middle, where the table is finer, and always the pixel in the middle itself.
        int square = dy * dy + dy;
        int next   = 2;
        for (int x = 0; x < near; ++x) {
            const int index       = square < Near ? square >> Iris::NearShift
                                                  : (square >> Iris::FarShift) + Iris::FarOffset;
            const uint16_t colour = (x & 1 ? base1 : base0)[index];
            square += next;
            next += 2;
            line[Middle + x]     = colour;
            line[Middle - 1 - x] = colour;
        }
        // Then two pixels at a time, on both sides.
        auto* right      = reinterpret_cast<uint32_t*>(line + Middle + near);
        auto* mirror     = reinterpret_cast<uint32_t*>(line + Middle - near - 2);
        const auto* far0 = base0 + Iris::FarOffset;
        const auto* far1 = base1 + Iris::FarOffset;
        for (int count = (part - near) / 2; count > 0; --count) {
            const uint32_t a = far1[square >> Iris::FarShift];
            square += next;
            const uint32_t b = far0[square >> Iris::FarShift];
            square += next + 2;
            next += 4;
            *right++  = a | b << 16;
            *mirror-- = b | a << 16;
        }
    }
}

// The iris where the eye looks: it is an ellipse, and nothing of it is the same twice.
FAST_CODE void EyeRaster::fillAway(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const
{
    constexpr int Near  = Iris::NearRadius * Iris::NearRadius;
    constexpr int Shift = std::countr_zero(unsigned(Gaze::Whole));
    // Pixels have their middle half a pixel further on: twice the distances are odd whole numbers.
    const int xx = Gaze::Whole + _gaze.xx, xy = _gaze.xy, yy = Gaze::Whole + _gaze.yy;
    const float inverse = 1.0f / float(xx);
    std::memset(pixels, 0, sizeof(uint16_t) * rows * width);
    for (int row = 0; row < rows; ++row) {
        const int y  = top + row;
        const int dy = 2 * (y - Middle - _gaze.y) + 1;
        // The part of the row inside the ellipse.
        const float centre = -float(xy) * dy * inverse;
        const float room   = 4.0f * Within * Gaze::Whole * inverse - float(yy) * dy * dy * inverse + centre * centre;
        if (room <= 1.0f) continue;
        const float half = quick_root(room);
        const int middle = Middle + _gaze.x;
        const int from   = std::max(middle + int(std::ceil((centre - half - 1.0f) * 0.5f)), left);
        const int to     = std::min(middle + int(std::floor((centre + half - 1.0f) * 0.5f)) + 1, left + width);
        if (from >= to) continue;
        const int dx = 2 * (from - middle) + 1;
        // Four times the squared distance, and what it grows by from one pixel to the next.
        int square = (xx * dx + 2 * xy * dy) * dx + yy * dy * dy;
        int next   = 4 * (xx * (dx + 1) + xy * dy);
        uint16_t* pixel = pixels + row * width + (from - left);
        const uint16_t* const base0 = iris.base(y, 0);
        const uint16_t* const base1 = iris.base(y, 1);
        for (int x = from; x < to; ++x) {
            const int distance    = square >> (Shift + 2);
            const uint16_t* table = x & 1 ? base1 : base0;
            *pixel++              = table[distance < Near ? distance >> Iris::NearShift : (distance >> Iris::FarShift) + Iris::FarOffset];
            square += next;
            next += 8 * xx;
        }
    }
}

void EyeRaster::drawOutlines(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    PartClock clock;
    Outlines& work = _work->outlines;
    auto& touched  = _touched[half];
    const int band = top / HalfRows;
    for (int i = _first[band]; i < _first[band + 1]; ++i) {
        const int k    = work.edges[i];
        const int j    = k % PointsEach == 0 ? k + PointsEach - 1 : k - 1;
        const auto a   = work.points[j];
        const auto b   = work.points[k];
        const int from = top * Sub;
        each_row(a.x, a.y - from, b.x, b.y - from, rows, _hole[k / PointsEach],
                 [&](int row, int x0, int x1, int height) {
                     uint32_t* bits = touched[row].data();
                     add<ScreenSize>(work.cover[half][row].data(), x0, x1, height, [bits](int first, int last) {
                         for (int x = first; x <= last; ++x) bits[x >> 5] |= 1u << (x & 31);
                     });
                 });
    }

    clock.to(_times[half].edges);

    // From a sum to 0..32.
    const int shift = std::countr_zero(unsigned(Full / 32)) + (_copies == 2 ? 1 : 0);
    const int round = 1 << (shift - 1);
    static_assert(MaxCopies == 2);
    const int core_radius = iris.coreRadius();
    const bool away       = _gaze.away();
    const int middle      = Middle + _gaze.x;
    for (int row = 0; row < rows; ++row) {
        const int y           = top + row;
        const int dy          = y - Middle - _gaze.y;
        const int height      = dy * dy + dy;
        const int part        = _half_width[y];
        const int first       = away ? left : Middle - part;
        const int end         = away ? left + width : Middle + part;
        const int inner       = std::abs(2 * dy + 1) < 2 * core_radius ? width_within(y - _gaze.y, core_radius * core_radius) : 0;
        const uint16_t* core0 = iris.core(y, 0);
        const uint16_t* core1 = iris.core(y, 1);
        uint16_t* const line  = pixels + row * width - left;
        int16_t* sums         = work.cover[half][row].data();

        const auto black = [&](int x, int to, int cover) {
            if (x >= to) return;
            if (cover >= 32) {
                std::memset(line + x, 0, (to - x) * sizeof(uint16_t));
                return;
            }
            for (; x < to; ++x) line[x] = dim(line[x], 32 - cover);
        };
        const auto lay = [&](int x, int to, int cover) {
            x  = std::max(x, first);
            to = std::min(to, end);
            if (inner == 0 || to <= middle - inner || x >= middle + inner) {
                black(x, to, cover);
                return;
            }
            // Near the middle the shapes are not black.
            black(x, std::min(to, middle - inner), cover);
            for (int at = std::max(x, middle - inner); at < std::min(to, middle + inner); ++at) {
                const int side = at < middle ? middle - 1 - at : at - middle;
                int square     = side * side + side + height;
                if (away) {
                    const int dx = at - middle;
                    square += (_gaze.xx * (dx * dx + dx) + _gaze.xy * ((2 * dx + 1) * dy + dx) + _gaze.yy * height) / Gaze::Whole;
                }
                const uint16_t under = square < Iris::CoreCount << Iris::CoreShift ? (side & 1 ? core1 : core0)[square >> Iris::CoreShift] : 0;
                line[at]             = cover >= 32 ? under : blend(line[at], under, 32 - cover);
            }
            black(std::max(x, middle + inner), to, cover);
        };

        int x = 0, sum = 0, cover = 0;
        for (int word = 0; word < Words; ++word) {
            uint32_t bits = touched[row][word];
            if (bits == 0) continue;
            touched[row][word] = 0;
            for (; bits != 0; bits &= bits - 1) {
                const int at = word * 32 + std::countr_zero(bits);
                if (cover > 0 && at > x) lay(x, at, cover);
                x = at;
                sum += sums[at];
                sums[at] = 0;
                cover    = std::min((sum + round) >> shift, 32);
            }
        }
        if (cover > 0) lay(x, ScreenSize, cover);
    }
    clock.to(_times[half].lay);
}

// Even is for a blur that goes once around: then the angle of a block does not matter.
template <bool Even>
[[gnu::always_inline]] inline void EyeRaster::drawBlocks(int top, int rows, int half, int left, int width,
                                                         const Iris& iris, uint16_t* pixels)
{
    PartClock clock;
    static constexpr int Stride = sizeof(Ring);
    const auto* table           = reinterpret_cast<const uint8_t*>(_work->rings.data());
    const uint16_t* shades      = _shades->data()->data();
    if (_busy.from > _busy.to) return;
    // The blocks of every ring with something in it lie between two circles.
    const float inside    = _busy.from - 0.75f;
    const float outside   = _busy.to + 0.75f;
    const int core_radius = iris.coreRadius();
    const int offset      = int(_offset);

    // Two rows of pixels at a time: one row of blocks.
    for (int pair = 0; pair < rows; pair += 2) {
        const int y      = top + pair;
        const int down   = y / 2 - Centre;  // Blocks below the middle.
        const int height = std::abs(down);
        if (height >= outside) continue;
        const int across = std::min(std::max(_half_width[y], _half_width[y + 1]) / 2, Centre);
        // One block more on each side, as the quick root is not exact.
        const float square = float(height * height);
        const int from     = inside > height + 1 ? std::max(int(quick_root(inside * inside - square)) - 1, 0) : 0;
        const int to       = std::min(int(quick_root(outside * outside - square)) + 2, across);
        if (from > to) continue;

        uint16_t* const line = pixels + pair * width - left;  // By the column on the screen.
        // Near the middle the shapes are not black: there each pixel is mixed with the colour below the shape.
        const int reach = core_radius * core_radius;
        const int inner = std::max(width_within(y, reach), width_within(y + 1, reach));
        const int red_from = inner > 0 ? (Middle - inner) / 2 : Blocks;
        const int red_to   = inner > 0 ? (Middle + inner + 1) / 2 : 0;
        const auto red     = [&](int block, uint32_t cover) {
            for (int row = 0; row < 2; ++row) {
                const int dy          = y + row - Middle;
                const uint16_t* core0 = iris.core(y + row, 0);
                const uint16_t* core1 = iris.core(y + row, 1);
                for (int at = 2 * block; at < 2 * block + 2; ++at) {
                    const int side       = at < Middle ? Middle - 1 - at : at - Middle;
                    const int index      = (side * side + side + dy * dy + dy) >> Iris::CoreShift;
                    const uint16_t under = index < Iris::CoreCount ? (side & 1 ? core1 : core0)[index] : 0;
                    const uint32_t step  = row ? (at & 1 ? 3 : 7) : (at & 1 ? 5 : 1);
                    const uint32_t part  = cover >= Black ? 0 : (256 - cover + step) >> 3;
                    uint16_t& pixel      = line[row * width + at];
                    pixel                = blend(pixel, under, part);
                }
            }
        };
        // The four pixels of a block under a cover. The steps of the cover are hidden like those of the colours:
        // each pixel rounds in its own way, and takes one of the two shades, like the fields of a chessboard.
        const auto put = [&](int block, uint32_t cover, const uint16_t* shade) {
            if (cover < Clear) return;
            if (block >= red_from && block < red_to) {
                red(block, cover);
                return;
            }
            uint16_t* const upper = line + 2 * block;
            uint16_t* const lower = upper + width;
            if (cover >= Black) {
                upper[0] = upper[1] = lower[0] = lower[1] = 0;
                return;
            }
            const uint32_t light = 256 - cover;
            upper[0]             = shade[((light + 2) >> 4) * 2];
            upper[1]             = shade[((light + 10) >> 4) * 2 + 1];
            lower[0]             = shade[((light + 14) >> 4) * 2 + 1];
            lower[1]             = shade[((light + 6) >> 4) * 2];
        };
        // The cover of a block comes from the table, for the right half of the row and for the left one.
        const auto look = [&](uint32_t place, bool swapped, int x) {
            const uint32_t distance = place >> PlaceBits;
            const uint8_t* ring     = table + (distance >> 1) * Stride + (distance & 1) * MeanAt;
            if constexpr (Even) {
                const uint32_t cover = ring[0];
                if (cover < Clear) return;
                // Two pixels at a time: both are at an even place.
                const auto* four = reinterpret_cast<const uint32_t*>(shades + distance * ShadeRow);
                for (const int block : {Centre + x, Centre - x}) {
                    if (block >= red_from && block < red_to) {
                        red(block, cover);
                    } else {
                        *reinterpret_cast<uint32_t*>(line + 2 * block)         = four[0];
                        *reinterpret_cast<uint32_t*>(line + 2 * block + width) = four[1];
                    }
                    if (x == 0) break;
                }
                return;
            }
            int angle               = place & ((1 << PlaceBits) - 1);
            if (swapped) angle = PlaceTurn / 4 - angle;
            if (down < 0) angle = -angle;
            angle <<= FineShift;
            const auto at = [ring](uint32_t turned) {
                const uint8_t* cell = ring + (turned >> FineBits);
                const int low       = cell[0];
                return uint32_t(low + ((cell[1] - low) * int(turned & ((1 << FineBits) - 1)) >> FineBits));
            };
            const uint16_t* shade = shades + distance * ShadeRow;
            put(Centre + x, at(uint32_t(angle - offset) & (FineTurn - 1)), shade);
            if (x > 0) put(Centre - x, at(uint32_t(FineTurn / 2 - angle - offset) & (FineTurn - 1)), shade);
        };
        // Left of the diagonal the block is the mirror image of one in another row of the table of places.
        const uint16_t* places = _places->data();
        int x                  = from;
        for (int index = places_row(x, Centre) + height - x; x <= to && x < height; ++x) {
            look(places[index], true, x);
            index += Centre - x;
        }
        for (const uint16_t* place = places + places_row(height, Centre) + x - height; x <= to; ++x) {
            look(*place++, false, x);
        }
    }
    clock.to(_times[half].lookup);
}

FAST_CODE void EyeRaster::drawTurned(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    drawBlocks<false>(top, rows, half, left, width, iris, pixels);
}

void EyeRaster::drawEven(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    drawBlocks<true>(top, rows, half, left, width, iris, pixels);
}

}  // namespace eyes
