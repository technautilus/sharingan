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
constexpr int Within   = 233 * 233;

constexpr float SharpArc = 0.010f;  // A shorter blur cannot be seen: 2 pixels at the rim.

// The place of a block: its angle with 1024 for a full turn, so 4 steps from one angle of the table to the next, and
// above that its distance in half rings.
constexpr int PlaceBits   = 8;
constexpr int PlaceTurn   = 1024;
constexpr int PlaceShift  = 2;
constexpr uint32_t Black  = 253;  // A blurred cover from here on is all black.

static_assert(PointUnit * Sub == 1.0f);
static_assert((2 * Sub) >> PlaceBit == Places);
static_assert(EyeFigure::FullTurn == 256 * Sub);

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

// Pixels right of the middle in a row.
int half_width(int y)
{
    return std::min(width_within(y, Within), Middle);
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
    for (int y = 0; y < ScreenSize; ++y) _half_width[y] = uint8_t(half_width(y));
}

int EyeRaster::border(int strip)
{
    // The widest row of the strip is the one nearest to the middle.
    const int top    = strip * StripRows;
    const int bottom = std::min(top + StripRows, ScreenSize) - 1;
    if (top < Middle && bottom >= Middle) return 0;
    return (Middle - half_width(top < Middle ? bottom : top)) & ~1;
}

void EyeRaster::begin(const EyeFigure& figure, float scale, float arc)
{
    const float length = std::fabs(arc);
    const bool resting = figure.resting() && scale == 1.0f;
    _turning           = length >= TurnArc && !resting;
    _fresh             = _turning || !resting || !_kept;
    _kept              = !_turning && resting;
    if (!_fresh) return;

    _count = figure.count();
    _scale = scale;
    _back  = resting ? 0.0f : arc;
    if (_turning) {
        _arc    = uint32_t(std::min(length, Pi) * (65536.0f / (2.0f * Pi)));
        _window = arc > 0.0f ? 0 : 65536 - _arc;
        _share  = (1u << 24) / _arc;
        return;
    }
    _copies = length < SharpArc || resting ? 1 : MaxCopies;
    for (int curve = 0; curve < _copies * _count; ++curve) _hole[curve] = figure.hole(curve % _count);
}

void EyeRaster::build(int half, const EyeFigure& figure)
{
    if (!_fresh) return;
    if (_turning) {
        turn(half, figure);
        return;
    }
    // Each copy stands for one part of the way of the blur.
    PartClock clock;
    std::memset(&_work->outlines.cover[half], 0, sizeof(_work->outlines.cover[half]));
    for (int curve = half; curve < _copies * _count; curve += Halves) {
        const float back = _back * (curve / _count + 0.5f) / _copies;
        figure.outline(curve % _count, back, _scale, &_work->outlines.points[curve * PointsEach]);
    }
    clock.to(_times[half].outlines);
}

void EyeRaster::end()
{
    if (!_fresh) return;
    if (_turning) {
        _busy = {std::min(_found[0].from, _found[1].from), std::max(_found[0].to, _found[1].to)};
        // An outline has no angle in the very middle of the screen. The cover there is that of the ring around it.
        constexpr int Around = 2;
        const auto* around   = reinterpret_cast<const uint8_t*>(_work->rings[Around].data());
        int sum              = 0;
        for (int i = 0; i < Angles; ++i) sum += around[i];
        for (int ring = 0; ring < Around; ++ring) std::memset(_work->rings[ring].data(), sum / Angles, Angles + 1);
        if (sum >= Angles) _busy = {0, std::max(_busy.to, Around)};
        return;
    }
    // Too many edges for two copies are rare. Then one is drawn, a little behind.
    PartClock clock;
    if (!sort(_copies * _count) && _copies > 1) {
        _copies = 1;
        sort(_count);
    }
    clock.to(_times[0].sort);
}

// Puts every edge into the bands it crosses.
bool EyeRaster::sort(int curves)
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
        _first[b] = uint16_t(std::min(sum, MaxLinks));
        sum += count[b];
        count[b] = _first[b];
    }
    if (sum > MaxLinks) {
        _first.fill(0);
        return false;
    }
    each([&](int band, uint16_t edge) { _work->outlines.edges[count[band]++] = edge; });
    return true;
}

// Writes the outlines into every second ring of the table, as changes from one angle to the next, and blurs them.
void EyeRaster::turn(int half, const EyeFigure& figure)
{
    constexpr int Turn = Angles * Sub;
    PartClock clock;
    auto& rings = _work->rings;
    for (int ring = half; ring < Rings; ring += Halves) {
        rings[ring].fill(0);
        _edged[ring] = 0;
    }

    const auto edge = [&](int a0, int r0, int a1, int r1, bool hole) {
        // The angle takes the place of x: an edge that goes out covers what follows it.
        // By angle and distance the picture is mirrored, and with it the direction of the outlines.
        each_row(a0, r0, a1, r1, Rings - 1, !hole, [&](int row, int from, int to, int height) {
            if ((row & 1) != half) return;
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
        const bool hole = figure.hole(i);
        const int count = figure.polar(i, _scale, points.data());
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
            if (b >= 0 && b <= Turn) {
                edge(a, ra, b, rb, hole);
                continue;
            }
            const int seam  = b < 0 ? 0 : Turn;
            const int cross = ra + (rb - ra) * (seam - a) / way;
            edge(a, ra, seam, cross, hole);
            edge(Turn - seam, cross, b < 0 ? b + Turn : b - Turn, rb, hole);
            // Sorted by the ring, for what follows.
            if (crossed == MaxCrossings) continue;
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
    clock.to(_times[half].table);

    Range found{Rings, -1};
    for (int ring = half; ring < Rings; ring += Halves) {
        if (!_edged[ring] || !blur(ring)) continue;
        found.from = std::min(found.from, ring);
        found.to   = ring;
    }
    _found[half] = found;
    clock.to(_times[half].blur);
}

// Turns the changes of one ring into its cover, blurred over the arc. False if nothing is covered.
bool EyeRaster::blur(int ring)
{
    static_assert(Angles == 256 && Full == 8 * Angles);
    int16_t* const changes = _work->rings[ring].data();
    // The cells once around, and then again as far as the longest arc reaches over the end.
    std::array<uint8_t, 2 * Angles + Angles / 2 + 2> cells;
    int cover      = 0;
    uint32_t total = 0;
    for (int i = 0; i < Angles; ++i) {
        cover += changes[i];
        const int cell = std::clamp(cover >> 3, 0, 255);
        cells[i]       = uint8_t(cell);
        total += cell;
    }
    auto* const blurred = reinterpret_cast<uint8_t*>(changes);
    if (total == 0) {
        std::memset(blurred, 0, Angles + 1);
        return false;
    }
    std::memcpy(&cells[Angles], &cells[0], Angles);
    std::memcpy(&cells[2 * Angles], &cells[0], cells.size() - 2 * Angles);

    // The arc begins and ends inside a cell: 256 steps in each.
    const uint32_t first = _window >> 8, first_part = _window & 255;
    const uint32_t last = (_window + _arc) >> 8, last_part = (_window + _arc) & 255;
    const uint32_t share = _share;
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
    fill(top, rows, left, width, iris, pixels);
    clock.to(_times[half].fill);
    if (_turning) {
        drawTurned(top, rows, half, left, width, iris, pixels);
    } else {
        drawOutlines(top, rows, half, left, width, iris, pixels);
    }
}

// The iris alone. Left and right of the middle are the same, so that half the work is enough.
void EyeRaster::fill(int top, int rows, int left, int width, const Iris& iris, uint16_t* pixels) const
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
    for (int row = 0; row < rows; ++row) {
        const int y           = top + row;
        const int dy          = y - Middle;
        const int height      = dy * dy + dy;
        const int part        = _half_width[y];
        const int first       = Middle - part;
        const int end         = Middle + part;
        const int inner       = width_within(y, core_radius * core_radius);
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
            if (inner == 0 || to <= Middle - inner || x >= Middle + inner) {
                black(x, to, cover);
                return;
            }
            // Near the middle the shapes are not black.
            black(x, std::min(to, Middle - inner), cover);
            for (int at = std::max(x, Middle - inner); at < std::min(to, Middle + inner); ++at) {
                const int side       = at < Middle ? Middle - 1 - at : at - Middle;
                const uint16_t under = (side & 1 ? core1 : core0)[(side * side + side + height) >> Iris::CoreShift];
                line[at]             = cover >= 32 ? under : blend(line[at], under, 32 - cover);
            }
            black(std::max(x, Middle + inner), to, cover);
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

void EyeRaster::drawTurned(int top, int rows, int half, int left, int width, const Iris& iris, uint16_t* pixels)
{
    PartClock clock;
    static constexpr int Stride = sizeof(Ring);
    const auto* table    = reinterpret_cast<const uint8_t*>(_work->rings.data());
    if (_busy.from > _busy.to) return;
    // The blocks of every ring with something in it lie between two circles.
    const float inside    = _busy.from - 0.75f;
    const float outside   = _busy.to + 0.75f;
    const int core_radius = iris.coreRadius();
    // First the cover of all blocks of this half of the strip, then the pixels under them.
    std::array<std::array<uint8_t, Blocks>, HalfRows / 2> all_covers;
    std::array<Range, HalfRows / 2> ranges;

    for (int pair = 0; pair < rows; pair += 2) {
        auto& covers     = all_covers[pair / 2];
        ranges[pair / 2] = {1, 0};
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

        // The cover of each block of the row, from the table: once for the right half and once for the left.
        const auto look = [&](uint32_t place, bool swapped, int x) {
            const uint8_t* ring = table + (place >> (PlaceBits + 1)) * Stride;
            const bool between  = place >> PlaceBits & 1;
            int angle           = place & ((1 << PlaceBits) - 1);
            if (swapped) angle = PlaceTurn / 4 - angle;
            if (down < 0) angle = -angle;
            const auto at = [ring, between](uint32_t turned) {
                const auto in = [turned](const uint8_t* cell) {
                    cell += turned >> PlaceShift;
                    const int low = cell[0];
                    return low + ((cell[1] - low) * int(turned & ((1 << PlaceShift) - 1)) >> PlaceShift);
                };
                return uint8_t(between ? (in(ring) + in(ring + Stride) + 1) >> 1 : in(ring));
            };
            covers[Centre + x] = at(uint32_t(angle) & (PlaceTurn - 1));
            covers[Centre - x] = at(uint32_t(PlaceTurn / 2 - angle) & (PlaceTurn - 1));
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
        ranges[pair / 2] = {from, to};
    }
    clock.to(_times[half].lookup);

    for (int pair = 0; pair < rows; pair += 2) {
        const auto& covers = all_covers[pair / 2];
        const int from = ranges[pair / 2].from, to = ranges[pair / 2].to;
        if (from > to) continue;
        for (int row = pair; row < std::min(pair + 2, rows); ++row) {
            uint16_t* const line = pixels + row * width - left;
            // The steps of the cover are hidden like those of the colours.
            const uint32_t even = row & 1 ? 7 : 1, odd = row & 1 ? 3 : 5;
            const auto black = [&](int block, int end) {
                for (; block < end; ++block) {
                    const uint32_t cover = covers[block];
                    if (cover == 0) continue;
                    uint16_t* const two = line + 2 * block;
                    if (cover >= Black) {
                        two[0] = two[1] = 0;
                        continue;
                    }
                    two[0] = dim(two[0], (256 - cover + even) >> 3);
                    two[1] = dim(two[1], (256 - cover + odd) >> 3);
                }
            };
            // Near the middle the shapes are not black.
            const int dy          = top + row - Middle;
            const int inner       = width_within(top + row, core_radius * core_radius);
            const uint16_t* core0 = iris.core(top + row, 0);
            const uint16_t* core1 = iris.core(top + row, 1);
            const auto red = [&](int block, int end) {
                for (int at = 2 * block; at < 2 * end; ++at) {
                    const uint32_t cover = covers[at / 2];
                    if (cover == 0) continue;
                    const int side       = at < Middle ? Middle - 1 - at : at - Middle;
                    const int index      = (side * side + side + dy * dy + dy) >> Iris::CoreShift;
                    const uint16_t under = index < Iris::CoreCount ? (side & 1 ? core1 : core0)[index] : 0;
                    const uint32_t part  = cover >= Black ? 0 : (256 - cover + (at & 1 ? odd : even)) >> 3;
                    line[at]             = blend(line[at], under, part);
                }
            };
            const auto both = [&](int block, int end) {
                if (inner == 0) {
                    black(block, end);
                    return;
                }
                const int red_from = std::clamp((Middle - inner) / 2, block, end);
                const int red_to   = std::clamp((Middle + inner + 1) / 2, block, end);
                black(block, red_from);
                red(red_from, red_to);
                black(red_to, end);
            };
            if (from == 0) {
                both(Centre - to, Centre + to + 1);
            } else {
                both(Centre - to, Centre - from + 1);
                both(Centre + from, Centre + to + 1);
            }
        }
    }
    clock.to(_times[half].dim);
}

}  // namespace eyes
